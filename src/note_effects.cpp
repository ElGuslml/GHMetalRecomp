// ghmetallica - the launcher's Mods > Highway > Note effects: the flames and sparks the game draws on the strike line,
// each hidden by a switch of its own (docs/mods.md; GH Warriors of Rock's src/note_effects.cpp, every site found again
// here, local_docs/56-wor-parity-plan.md). All on as on the console.
//
// - The burst on a hit (ghmetallica_fx_hit_burst) and Star Power's blue one (ghmetallica_fx_star_power_burst):
//   GuitarEvent_HitNote_Spawned calls the C function NoteFX (sub_8219A640) with the note's place, `star` (the player's
//   star power) and the fret's name. Unlike GH Warriors of Rock's, this NoteFX makes everything at each hit: an element
//   named fx_id, a 2D particle system's burst (sub_821B2060 at 0x8219A8C0, its id fx_id + 2048, or + 1024 with Star
//   Power) and a flash sprite (sys_note_hit01, or sys_note_hit_blue_01 with Star Power), then writes particle_id, fx_id
//   and container_id back to the script (0x8219AA68), which later destroys them. Hidden: from 0x8219A8C0 to 0x8219AA68,
//   the game's own way when the container is missing, so the ids are still written back (a system of that id does not
//   exist, and Destroy2DParticleSystem finds none). r28 holds the flash's material there: 0x07D634F2 with Star Power.
// - A sustain's sparks (ghmetallica_fx_sustain): GuitarEvent_WhammyOn calls WhammyFXOn (sub_8219AAD0) with the player
//   and the held pattern; for each fret of the pattern it starts the strike line's effect (sub_8213CB98, sub_8213C948:
//   sys_whammy_hold01's particles and the whammy_fx sprite). Hidden: the pattern read as 0 by that loop ([r1 + 104],
//   0x8219ABD0), so nothing starts; WhammyFXOff stops what is not running. Not covered: sub_8213C948's other caller
//   (sub_82129B08, from a per-frame function of a player object that reads cheat_freedrum; not identified).
// - The open note's and the kick's wave (ghmetallica_fx_open_note): GuitarEvent_Kick_Drum_Hit_Note (from a kick, an
//   open note and an easy rhythm note) makes two 2D particle systems (sys_Particle_Elipse01, then sys_Particle_Kickhit01
//   on five lanes or Mat_Particle_Kickhit01_NORoland on four) and destroys them. Create2DParticleSystem (the table's
//   thunk 0x8218D180 -> sub_821B1AD8) is asked for nothing then: it answers 0, as it does when its 80 systems are all in
//   use. This game has no open sustain's glow.

#include <rex/cvar.h>
#include <rex/logging.h>
#include <rex/ppc/context.h>
#include <rex/system/kernel_state.h>
#include <rex/system/xmemory.h>

#include <atomic>
#include <cstdint>
#include <cstring>
#include <string_view>

REXCVAR_DEFINE_BOOL(ghmetallica_fx_hit_burst, true, "GHMetallica",
                    "The burst of flames and sparks on the strike line when you hit a note; false hides it. true = as on "
                    "the console");
REXCVAR_DEFINE_BOOL(ghmetallica_fx_star_power_burst, true, "GHMetallica",
                    "The blue burst on a hit while your Star Power is on; false hides it. true = as on the console");
REXCVAR_DEFINE_BOOL(ghmetallica_fx_sustain, true, "GHMetallica",
                    "The sparks on the strike line while you hold a sustained note; false hides them. true = as on the "
                    "console");
REXCVAR_DEFINE_BOOL(ghmetallica_fx_open_note, true, "GHMetallica",
                    "The wave across the highway when you hit an open note or a kick; false hides it. true = as on the "
                    "console");

namespace {

constexpr uint32_t QbKey(std::string_view name) {
  uint32_t crc = 0xFFFFFFFF;
  for (char c : name) {
    crc ^= uint8_t(c >= 'A' && c <= 'Z' ? c - 'A' + 'a' : c);
    for (int bit = 0; bit < 8; ++bit) crc = (crc & 1) ? (crc >> 1) ^ 0xEDB88320 : crc >> 1;
  }
  return crc;
}

constexpr uint32_t kMaterial = QbKey("material");
constexpr uint32_t kWaveRing = QbKey("sys_Particle_Elipse01_sys_Particle_Elipse01");
constexpr uint32_t kWaveFiveLanes = QbKey("sys_Particle_Kickhit01_sys_Particle_Kickhit01");
constexpr uint32_t kWaveFourLanes = QbKey("Mat_Particle_Kickhit01_NORoland");
constexpr uint32_t kStarPowerFlash = QbKey("sys_note_hit_blue_01_sys_note_hit_blue_01");
static_assert(kMaterial == 0x83418A6A && kWaveRing == 0x67AB99E5 && kWaveFiveLanes == 0x9E07DABE &&
              kWaveFourLanes == 0xA760489A && kStarPowerFlash == 0x07D634F2);
constexpr uint8_t kTypeName = 13;

bool HitBurst() {
  static const bool on = REXCVAR_GET(ghmetallica_fx_hit_burst);
  return on;
}
bool StarPowerBurst() {
  static const bool on = REXCVAR_GET(ghmetallica_fx_star_power_burst);
  return on;
}
bool Sustain() {
  static const bool on = REXCVAR_GET(ghmetallica_fx_sustain);
  return on;
}
bool OpenNote() {
  static const bool on = REXCVAR_GET(ghmetallica_fx_open_note);
  return on;
}

uint8_t* Base() {
  auto* kernel = rex::system::kernel_state();
  return kernel && kernel->memory() ? kernel->memory()->virtual_membase() : nullptr;
}

bool Plausible(uint32_t address) { return address >= 0x10000 && address < 0xFFFF0000 && !(address & 3); }

uint32_t Load32(const uint8_t* base, uint32_t address) {
  uint32_t v;
  std::memcpy(&v, base + address, 4);
  return __builtin_bswap32(v);
}

// The value of a params struct's checksum component of that name, or 0 (type at +2, name at +4, value at +8, next at
// +12; the first at the struct's +4).
uint32_t NameParam(const uint8_t* base, uint32_t params, uint32_t name) {
  if (!Plausible(params)) return 0;
  uint32_t c = Load32(base, params + 4);
  for (int guard = 0; Plausible(c) && guard < 64; ++guard) {
    if (Load32(base, c + 4) == name) {
      return base[c + 2] == kTypeName ? Load32(base, c + 8) : 0;
    }
    c = Load32(base, c + 12);
  }
  return 0;
}

void LogOnce(std::atomic<bool>& logged, const char* what) {
  if (!logged.exchange(true)) {
    REXLOG_INFO("[note effects] {} hidden", what);
  }
}

std::atomic<bool> g_burst_logged{false};
std::atomic<bool> g_star_logged{false};
std::atomic<bool> g_sustain_logged{false};
std::atomic<bool> g_open_logged{false};

}  // namespace

// [[midasm_hook]] 0x8219A8C0 (NoteFX, sub_8219A640: bl sub_821B2060, the burst's emission; r28 = the flash's material),
// jump_address_on_true = 0x8219AA68 (the ids written back to the script, as when the container is missing): the burst
// and the flash not made.
bool GHMetallicaNoteFxHook(PPCRegister& r28) {
  if (r28.u32 == kStarPowerFlash) {
    if (StarPowerBurst()) return false;
    LogOnce(g_star_logged, "Star Power's burst on a hit (ghmetallica_fx_star_power_burst)");
    return true;
  }
  if (HitBurst()) return false;
  LogOnce(g_burst_logged, "the burst on a hit (ghmetallica_fx_hit_burst)");
  return true;
}

// [[midasm_hook]] 0x8219ABD0 (WhammyFXOn, sub_8219AAD0: the held pattern just read into [r1 + 104], before the loop over
// its frets): the pattern read as 0 by the loop, so no fret's effect starts.
void GHMetallicaWhammyFxHook(PPCRegister& r1) {
  if (Sustain()) return;
  if (uint8_t* base = Base()) {
    std::memset(base + r1.u32 + 104, 0, 4);
    LogOnce(g_sustain_logged, "a sustain's sparks (ghmetallica_fx_sustain)");
  }
}

// [[midasm_hook]] 0x821B1AD8 (the entry of sub_821B1AD8, Create2DParticleSystem; r3 = its params), return_on_true: the
// open note's and the kick's wave not made (r3 = 0, as with no system free).
bool GHMetallicaParticleSystemHook(PPCRegister& r3) {
  if (OpenNote()) return false;
  const uint8_t* base = Base();
  if (!base) return false;
  const uint32_t material = NameParam(base, r3.u32, kMaterial);
  if (material != kWaveRing && material != kWaveFiveLanes && material != kWaveFourLanes) return false;
  LogOnce(g_open_logged, "the open note's and the kick's wave (ghmetallica_fx_open_note)");
  r3.u64 = 0;
  return true;
}
