// ghmetallica - the launcher's Mods > Gameplay: how the game takes the player's input (docs/mods.md). Off by default, as
// on the console. GH Warriors of Rock's (its src/gameplay.cpp, local_docs/82), every site found again here
// (local_docs/56-wor-parity-plan.md): its per-frame chain sub_82180BA0 -> sub_82190058 -> sub_8218F988 -> sub_8218ED00
// is this game's sub_82137F18 -> sub_8214AC00 -> sub_8214A748 -> sub_82148DA8, the same code with this game's offsets.
//
// - Sustain drop leniency (ghmetallica_sustain_leniency_ms, 0-200 ms; Clone Hero's setting of that name): a sustained
//   note's fret let go is still held for that long, so a sustain let go a moment early to reach the next note, or a fret
//   lifted for an instant, is not dropped; pressed again within it, the sustain goes on. sub_82148DA8 is a player's
//   sustain in each frame: it reads the frets held (sub_82148980 into [r1 + 80]), takes off the broken strings (Battle's
//   attack, broken_string_mask) and keeps them in r11 -> r25 at 0x82148F58; from there it ends alone each sustaining
//   fret (+0xC1F4) not held (sub_82147698, the loop over the frets), then ends the whole sustain when what is held is
//   not the note. The hook at 0x82148F58 adds the sustaining frets let go less than the leniency ago, so both checks see
//   them held; a sustain that reaches its end inside it ends as completed. A broken string is never put back. While a
//   fret is lenient the sustain goes on as if held: its points and the whammy's Star Power go on too, at most the
//   leniency's length each time.
// - Infinite front-end (ghmetallica_infinite_front_end; YARG's "HOPOs and Taps can be fretted before they enter the hit
//   window, and will be scored as they enter it", Clone Hero's too, a miss clearing it). sub_82137F18, a player's input
//   in each frame, makes a hammer candidate only in a frame whose held frets ([r1 + 88]) differ from the last frame's
//   (player + 0xC0E8, written back at 0x8213882C); the notes then take it only inside the hammer window and with their
//   own pattern. Here, once the frets have changed since the player's last hit or miss ("armed"), every frame without a
//   strum ([r1 + 124]) is made one with a change at 0x8213878C (the last frame's frets set to anything else), so the
//   game's own checks build the candidate from what is held and a HOPO or tap fretted early is hit as it enters the
//   window. A hit (0x82138DC4, where every hit goes), a missed note (0x821381E8) and an overstrum (its two copies,
//   0x82139068 and 0x821390B0) disarm it, so frets carried over from the last note never count again without a new
//   change, and after a miss an early fret needs fretting again. Strummed notes do not read the candidate.

#include <rex/cvar.h>
#include <rex/logging.h>
#include <rex/ppc/context.h>
#include <rex/system/kernel_state.h>
#include <rex/system/xmemory.h>

#include <algorithm>
#include <array>
#include <atomic>
#include <chrono>
#include <cstdint>
#include <cstring>
#include <mutex>

REXCVAR_DEFINE_BOOL(ghmetallica_infinite_front_end, false, "GHMetallica",
                    "HOPOs and taps fretted before they reach the hit window count as they enter it, as in Clone Hero "
                    "and YARG (a miss clears it); false = as on the console");
REXCVAR_DEFINE_INT32(ghmetallica_sustain_leniency_ms, 0, "GHMetallica",
                     "Sustain drop leniency in milliseconds (0-200 by 5 in the launcher): a sustained note's fret let "
                     "go is still held for that long, so letting go a moment early or lifting a fret for an instant "
                     "does not drop the sustain; 0 = as on the console");

namespace {

constexpr uint32_t kSustaining = 0xC1F4;  // the player's frets sustaining
constexpr uint32_t kLastFrets = 0xC0E8;   // the player's frets held in the last frame
constexpr uint32_t kHeldFrets = 88;       // sub_82137F18's frame: the frets held this frame
constexpr uint32_t kStrum = 124;          // sub_82137F18's frame: this frame's strum
constexpr uint32_t kFrets[5] = {0x1, 0x10, 0x100, 0x1000, 0x10000};

int32_t LeniencyMs() {
  static const int32_t ms = std::clamp(REXCVAR_GET(ghmetallica_sustain_leniency_ms), 0, 500);
  return ms;
}

bool FrontEnd() {
  static const bool on = REXCVAR_GET(ghmetallica_infinite_front_end);
  return on;
}

uint8_t* Base() {
  auto* kernel = rex::system::kernel_state();
  return kernel && kernel->memory() ? kernel->memory()->virtual_membase() : nullptr;
}

uint32_t Load32(const uint8_t* base, uint32_t address) {
  uint32_t v;
  std::memcpy(&v, base + address, 4);
  return __builtin_bswap32(v);
}

void Store32(uint8_t* base, uint32_t address, uint32_t value) {
  value = __builtin_bswap32(value);
  std::memcpy(base + address, &value, 4);
}

double NowMs() {
  using namespace std::chrono;
  return duration<double, std::milli>(steady_clock::now().time_since_epoch()).count();
}

// Each player's object and when each fret was last held.
struct Player {
  uint32_t object = 0;
  std::array<double, 5> held_at{-1e12, -1e12, -1e12, -1e12, -1e12};
};
std::mutex g_mutex;
std::array<Player, 8> g_players;

Player& PlayerFor(uint32_t object) {
  for (Player& p : g_players) {
    if (p.object == object) return p;
  }
  for (Player& p : g_players) {
    if (!p.object) {
      p.object = object;
      return p;
    }
  }
  g_players[0] = Player{};
  g_players[0].object = object;
  return g_players[0];
}

std::atomic<int> g_logged{0};

// Each player's "the frets changed since the last hit or miss".
struct Armed {
  uint32_t object = 0;
  bool armed = false;
};
std::array<Armed, 8> g_armed;

Armed& ArmedFor(uint32_t object) {
  for (Armed& a : g_armed) {
    if (a.object == object) return a;
  }
  for (Armed& a : g_armed) {
    if (!a.object) {
      a.object = object;
      return a;
    }
  }
  g_armed[0] = Armed{object, false};
  return g_armed[0];
}

void Disarm(uint32_t object) {
  if (!FrontEnd() || !object) return;
  ArmedFor(object).armed = false;
}

std::atomic<int> g_front_end_logged{0};

}  // namespace

// [[midasm_hook]] 0x8213878C (sub_82137F18: before the hammer candidate is made; both ways there, 0x821386D8 and
// 0x821386E4, read +0xC0E8 after it), r1 (the frets held at +88, the strum at +124), r26 = the player. Only this
// function (and the reset sub_82144068) reads +0xC0E8, and the real frets are written back at 0x8213882C in the same
// frame.
void GHMetallicaFrontEndHook(PPCRegister& r1, PPCRegister& r26) {
  if (!FrontEnd() || !r26.u32) return;
  uint8_t* base = Base();
  if (!base) return;
  const uint32_t held = Load32(base, r1.u32 + kHeldFrets);
  const uint32_t last = Load32(base, r26.u32 + kLastFrets);
  Armed& player = ArmedFor(r26.u32);
  if (held != last) {
    player.armed = true;
    return;
  }
  if (!player.armed || Load32(base, r1.u32 + kStrum) != 0) return;
  Store32(base, r26.u32 + kLastFrets, ~held);
  if (g_front_end_logged.fetch_add(1) == 0) {
    REXLOG_INFO("[gameplay] infinite front-end: frets held since before the note are taken as it enters the window "
                "(ghmetallica_infinite_front_end)");
  }
}

// [[midasm_hook]] 0x82138DC4 (sub_82137F18, right after 0x82138DC0 where every hit goes), r26 = the player.
void GHMetallicaFrontEndHitHook(PPCRegister& r26) { Disarm(r26.u32); }

// [[midasm_hook]] 0x821381E8 (sub_82137F18, a note missed: the last hit set to 0 after it), r26 = the player.
void GHMetallicaFrontEndMissHook(PPCRegister& r26) { Disarm(r26.u32); }

// [[midasm_hook]] 0x82139068 and 0x821390B0 (sub_82137F18, an overstrum's two copies: the last hit set to 0 after
// each), r26 = the player.
void GHMetallicaFrontEndOverstrumHook(PPCRegister& r26) { Disarm(r26.u32); }

// [[midasm_hook]] 0x82148F58 (sub_82148DA8, a player's sustain in a frame: mr r25,r11): r11 = the frets held (the
// broken strings already off), r3 = broken_string_mask, r31 = the player.
void GHMetallicaSustainHeldHook(PPCRegister& r11, PPCRegister& r3, PPCRegister& r31) {
  const int32_t leniency = LeniencyMs();
  if (leniency <= 0) return;
  const uint8_t* base = Base();
  if (!base || !r31.u32) return;
  const uint32_t held = r11.u32;
  const uint32_t sustaining = Load32(base, r31.u32 + kSustaining);
  const double now = NowMs();
  uint32_t kept = 0;
  double oldest = 0.0;
  {
    std::lock_guard lock(g_mutex);
    Player& player = PlayerFor(r31.u32);
    for (int i = 0; i < 5; ++i) {
      if (held & kFrets[i]) {
        player.held_at[i] = now;
      } else if ((sustaining & kFrets[i]) && now - player.held_at[i] <= leniency) {
        kept |= kFrets[i];
        oldest = std::max(oldest, now - player.held_at[i]);
      }
    }
  }
  kept &= ~r3.u32;  // a string Battle broke stays broken
  if (!kept) return;
  r11.u64 = held | kept;
  if (g_logged.fetch_add(1) < 6) {
    REXLOG_INFO("[gameplay] a sustain's fret {:05X} let go {:.0f} ms ago still held (ghmetallica_sustain_leniency_ms {})",
                kept, oldest, leniency);
  }
}
