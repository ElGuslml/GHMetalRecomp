// ghmetallica - a drum kit on five lanes unless the launcher marks it four-lane (GH Warriors of Rock's fix, its
// src/drums.cpp and local_docs/25-drum-five-lanes.md; here local_docs/56-wor-parity-plan.md).
//
// The game tells a Guitar Hero kit from a Rock Band kit by itself. sub_8239D688 (a port's capabilities) makes a drum kit
// (XInput subtype 8) the game's type 11 and remembers bit 0 of its capability flags as 128 at +216 of the port.
// sub_8239D890 (the port's state, each frame) packs the buttons PS2-style and active-low into the halfword at the port +
// 23 (0x8000 left, 0x4000 down, 0x2000 right, 0x1000 up, 0x800 Start, 0x400 R3, 0x200 L3, 0x100 Back, 0x80 X, 0x40 A,
// 0x20 B, 0x10 Y, 0x08 RB, 0x04 LB, 0x02 RT, 0x01 LT; GH Warriors of Rock's sub_823CF980 instruction for instruction,
// checked in memory there) and then, at 0x8239DBE0: type 11 with L3 held and without the flag -> type 10, Guitar Hero's
// five lanes; type 10 with L3 let go within its first 300 reads (+244) -> 11 again. UseFourLaneHighway (sub_82189AA0,
// sub_82189930) keeps type 11 on the four-lane highway, a Rock Band kit's. So a kit is five-lane only while it holds the
// left stick's click from the start: a Guitar Hero kit's own sign, which neither the keyboard nor a Rock Band kit, a
// MIDI adapter or a controller played as drums gives. local_docs/47 had read the 0x200 bit as RB (XInput's own RB bit,
// not the packed halfword's): every kit played on four lanes, whatever the launcher's Drum kit row said.
//
// The launcher's choice decides instead: four lanes is the SDK's flag 1 (gamepad_device_subtypes "8:1", +216 & 128),
// and any other drum kit becomes type 10 at its first read, for good (the reads counter at 300).
//
// Off (ghmetallica_drum_kit_five_lanes = false): the game's own test.

#include <rex/cvar.h>
#include <rex/logging.h>
#include <rex/ppc/context.h>
#include <rex/system/kernel_state.h>
#include <rex/system/xmemory.h>

#include <atomic>
#include <cstdint>
#include <cstring>

REXCVAR_DEFINE_BOOL(ghmetallica_drum_kit_five_lanes, true, "GHMetallica",
                    "A drum kit plays on five lanes (Guitar Hero's) unless the launcher marks it four-lane "
                    "(gamepad_device_subtypes \"8:1\"); false = the game's own test, five lanes only for a kit that "
                    "holds the left stick's click (a Guitar Hero kit's sign), four for every other");

namespace {

constexpr uint32_t kPortType = 8;     // 11: a drum kit as read from its capabilities; 10: a five-lane kit
constexpr uint32_t kPortFlags = 216;  // 128: the capability flags' bit 0, the four-lane mark
constexpr uint32_t kPortReads = 244;  // a five-lane kit's reads (a word; +252 is a byte of another field)
constexpr uint32_t kPortUser = 12;
constexpr uint32_t kTypeDrumKit = 11;
constexpr uint32_t kTypeFiveLanes = 10;
constexpr uint32_t kFourLaneMark = 128;
constexpr uint32_t kReadsForGood = 300;

uint8_t* GuestBase() {
  auto* kernel = rex::system::kernel_state();
  return kernel && kernel->memory() ? kernel->memory()->virtual_membase() : nullptr;
}

uint32_t Load32(const uint8_t* base, uint32_t address) {
  uint32_t value;
  std::memcpy(&value, base + address, 4);
  return __builtin_bswap32(value);
}

void Store32(uint8_t* base, uint32_t address, uint32_t value) {
  value = __builtin_bswap32(value);
  std::memcpy(base + address, &value, 4);
}

}  // namespace

// [[midasm_hook]] 0x8239DBE0 (sub_8239D890, "cmpwi cr6,r10,11" after "lwz r10,8(r31)"): r10 = the port's type, r31 =
// the port. A drum kit without the four-lane mark becomes type 10 here, in the register and in the port.
void GHMetallicaDrumKitLanesHook(PPCRegister& type, PPCRegister& port) {
  static const bool on = REXCVAR_GET(ghmetallica_drum_kit_five_lanes);
  if (type.u32 != kTypeDrumKit || !on) {
    return;
  }
  uint8_t* base = GuestBase();
  if (!base || (Load32(base, port.u32 + kPortFlags) & kFourLaneMark)) {
    return;
  }
  type.u64 = kTypeFiveLanes;
  Store32(base, port.u32 + kPortType, kTypeFiveLanes);
  Store32(base, port.u32 + kPortReads, kReadsForGood);
  static std::atomic<uint32_t> logged{0};
  const uint32_t user = Load32(base, port.u32 + kPortUser);
  if (user < 32 && !(logged.fetch_or(1u << user) & (1u << user))) {
    REXLOG_INFO("[drums] slot {}: a drum kit on five lanes (not marked four-lane; ghmetallica_drum_kit_five_lanes)",
                user);
  }
}
