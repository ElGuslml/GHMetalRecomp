// ghmetallica - the game's post-processing effects, each of which can be turned off.
//
// The engine's screen effects (the scripts' ScreenFX_AddFXInstance and ScreenFX_UpdateFXInstanceParams; the
// instances are made by sub_824B90E8) are created once per scene and then given new parameters by the scripts: at
// boot and at each venue Bloom2, Bright_Sat, DOF3, Noise2, Vignette, a radial blur and one more, plus InkBlotch in a
// song; the menus and the pause menu blur their 3D background with another DOF3. All of them work on the 3D scene:
// the note highway and the HUD are drawn after them.
//
// The final composite, sub_8251EC80, applies six of them in one pass: it picks a variant of the shader
// _Uber_ScreenFX by a mask of the effects that are on, one bit each (_bloom1 1, _dof1 2, _noise1 4, _color1 8,
// _vignette1 16, _inkblot1 32), and sets each effect's constants by the same bits. The hook takes the bits of the
// effects turned off out of that mask: the composite is then the variant without them. The passes that feed them
// (the bloom's and the depth of field's blurred copies) still run; their result is not used.
//
// The color pass is the only one that reads the finished scene: before it the game copies the scene into a texture
// (Resolve, inside the color bit's branch), the copy NativeXRenderer takes as the 3D view's end (its ambient occlusion,
// antialiasing and reduced 3D scene are applied there). With the color pass turned off here while the game has it on,
// the copy is still made, not bound for the composite and without the color pass's constants: the image is the same
// as without it, and the ambient occlusion and the reduced scene still apply (the antialiasing works on the copy,
// which the composite without the color pass does not read).

#include <rex/cvar.h>
#include <rex/logging.h>
#include <rex/ppc/context.h>
#include <rex/system/kernel_state.h>
#include <rex/system/xmemory.h>

#include <atomic>
#include <cstdint>
#include <cstring>

REXCVAR_DEFINE_BOOL(ghmetallica_fx_bloom, true, "GHMetallica",
                    "Screen effects: the bloom, the glow around lights and bright surfaces; false = off");
REXCVAR_DEFINE_BOOL(ghmetallica_fx_depth_of_field, true, "GHMetallica",
                    "Screen effects: the depth of field, the background blurred in some camera shots and behind the "
                    "menus and the pause menu; false = off");
REXCVAR_DEFINE_BOOL(ghmetallica_fx_grain, true, "GHMetallica",
                    "Screen effects: the film grain over the image; false = off (always off while the color "
                    "correction is off)");
REXCVAR_DEFINE_BOOL(ghmetallica_fx_color, true, "GHMetallica",
                    "Screen effects: the color correction (brightness, contrast, hue, saturation): each venue's look, "
                    "fades to black, the image greyed while the rock meter is red; false = off, and the grain with it");
REXCVAR_DEFINE_BOOL(ghmetallica_fx_vignette, true, "GHMetallica",
                    "Screen effects: the vignette, the corners darkened where a venue or a moment turns it on; "
                    "false = off");
REXCVAR_DEFINE_BOOL(ghmetallica_fx_scene_copy, true, "GHMetallica",
                    "Screen effects: with the color correction off, the game's copy of the finished scene is still made "
                    "(not used by the image): NativeXRenderer's ambient occlusion and reduced 3D scene apply at it; "
                    "false = no copy, as before");
REXCVAR_DEFINE_BOOL(ghmetallica_fx_ink, true, "GHMetallica",
                    "Screen effects: the ink blotches a song adds over the image; false = off");

namespace {

constexpr uint32_t kBloom = 1;
constexpr uint32_t kDepthOfField = 2;
constexpr uint32_t kGrain = 4;
constexpr uint32_t kColor = 8;
constexpr uint32_t kVignette = 16;
constexpr uint32_t kInk = 32;

// The color pass turned off in this frame's composite while the game had it on (set by the mask hook).
bool g_color_kept_out = false;

uint32_t Load32(uint32_t address) {
  auto* kernel = rex::system::kernel_state();
  const uint8_t* base = kernel && kernel->memory() ? kernel->memory()->virtual_membase() : nullptr;
  if (!base) return 0;
  uint32_t value;
  std::memcpy(&value, base + address, 4);
  return __builtin_bswap32(value);
}

uint32_t EffectsOff() {
  uint32_t off = 0;
  off |= REXCVAR_GET(ghmetallica_fx_bloom) ? 0 : kBloom;
  off |= REXCVAR_GET(ghmetallica_fx_depth_of_field) ? 0 : kDepthOfField;
  off |= REXCVAR_GET(ghmetallica_fx_grain) ? 0 : kGrain;
  off |= REXCVAR_GET(ghmetallica_fx_color) ? 0 : kColor;
  off |= REXCVAR_GET(ghmetallica_fx_vignette) ? 0 : kVignette;
  off |= REXCVAR_GET(ghmetallica_fx_ink) ? 0 : kInk;
  // The color pass also tones the grain down: without it the grain is far stronger, so it goes with the color.
  if (off & kColor) {
    off |= kGrain;
  }
  return off;
}

}  // namespace

// [[midasm_hook]] 0x8251EEA8 (sub_8251EC80, the screen effects' composite), after "lwz r31,12(r25)": r31 = the mask of
// the effects the composite applies; the shader variant (table[mask]) and each effect's constants follow from it.
void GHMetallicaScreenFxMaskHook(PPCRegister& r31) {
  const uint32_t off = EffectsOff();
  g_color_kept_out = (r31.u32 & kColor) && (off & kColor);
  if (!off) {
    return;
  }
  static std::atomic<uint32_t> logged{0};
  if (logged.exchange(off) != off) {
    REXLOG_INFO("[screen fx] effects turned off: mask 0x{:02X} (ghmetallica_fx_*)", off);
  }
  r31.u32 &= ~off;
}

// [[midasm_hook]] 0x8251EFF4 (sub_8251EC80: the color bit's branch, "beq 0x8251F0A4" when it is off),
// after f31 is loaded (the copy's and the composite's): with the color pass turned off here while the game had it on,
// and the game's color object there ([r25+36], the game's own condition for the copy), on to the copy's setup
// (0x8251F01C), past the color pass's constants.
bool GHMetallicaSceneCopyHook(PPCRegister& r25) {
  if (!g_color_kept_out || !REXCVAR_GET(ghmetallica_fx_scene_copy)) {
    return false;
  }
  if (!Load32(r25.u32 + 36)) {
    return false;
  }
  static std::atomic<bool> logged{false};
  if (!logged.exchange(true)) {
    REXLOG_INFO("[screen fx] the color correction off: the game's copy of the finished scene still made ("
                "ghmetallica_fx_scene_copy)");
  }
  return true;
}

// [[midasm_hook]] 0x8251F04C (after that copy's Resolve): the copy reached through the hook above is not bound for the
// composite (the color pass's input): on to it (0x8251F0A4).
bool GHMetallicaSceneCopyBindHook() {
  return g_color_kept_out;
}
