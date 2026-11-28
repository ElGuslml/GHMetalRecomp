# Turning off the game's screen effects

**Status: options (2026-10-28), all on by default:** switches in GH Metallica Launcher's Settings → Graphics (since
launcher 3.0), or `ghmetallica.toml`.

## What the game applies

The engine's screen effects (its scripts' `ScreenFX_*` functions) work on the 3D image; the note highway and the HUD
are drawn after them. At boot and at each venue the game makes the same list and its scripts change their parameters
as the scene goes on:

| Option | Effect |
|---|---|
| `ghmetallica_fx_bloom` | The glow around lights and bright surfaces |
| `ghmetallica_fx_depth_of_field` | The background blurred in some camera shots, behind the menus and the pause menu |
| `ghmetallica_fx_grain` | The film grain over the image |
| `ghmetallica_fx_color` | The color correction: brightness, contrast, hue and saturation, each venue's look, fades to black, the image greyed while the rock meter is red |
| `ghmetallica_fx_vignette` | Darkened corners, where a venue or a moment turns it on |
| `ghmetallica_fx_ink` | The ink blotches a song adds over the image |

The list also has a radial blur (off by default) and one effect not identified yet; they have no option.

## How

The six effects are applied together by one final pass (the engine's `sub_8251EC80`), which picks a variant of its
shader by a mask of the effects that are on and sets each effect's constants by the same bits. `src/screen_fx.cpp`
(a `[[midasm_hook]]` in `ghmetallica_functions.toml`) takes the bits of the effects turned off out of that mask. The
passes that prepare the bloom and the blurred image still run.

## Turning one off

The launcher's switch (Settings → Graphics), or `ghmetallica_fx_<name> = false` in `ghmetallica.toml` (or
`--ghmetallica_fx_<name>=false`); they also show, and apply at once, in the F4 settings overlay (the GHMetallica
category).

The grain depends on the color correction: with the color correction on, the grain can be on or off; with the color
correction off, the grain is off too, whatever `ghmetallica_fx_grain` says, because that pass also tones the grain down
and without it the grain is far stronger. A launcher's switches follow the same rule (the grain's switch off and
disabled while the color's is off).

## The color correction off and NativeXRenderer (2026-11-27)

**Symptom:** with the color correction off, NativeXRenderer's ambient occlusion, its antialiasing (SMAA / FXAA) and the
3D scene drawn below the screen's resolution did nothing (found in GH Van Halen: its log's ambient occlusion line
"applied 0 times" with every effect off, every frame with the color on).

**Cause:** the color correction is the only effect that reads the finished scene, so the game copies the scene into a
texture (a Resolve) only inside that effect's branch of the final pass (`sub_8251EC80`, bit 8 of the mask). NativeXRenderer
applies those three at that copy, the end of the 3D view; without the color pass there was no copy.

**Fix:** `src/screen_fx.cpp` (`ghmetallica_fx_scene_copy`, on): with the color correction off while the game has it on, two
hooks still make the copy (0x8251EFF4, past the color pass's constants, to 0x8251F01C) and leave it unbound (0x8251F04C, on to
the composite at 0x8251F0A4): the image is the same as without the color pass. The ambient occlusion and the reduced
3D scene apply again; the antialiasing does not (it works on the copy, which the final pass without the color pass does
not read). **Off:** `ghmetallica_fx_scene_copy = false`.

**Pending (Gustavo's option B):** the color pass kept with a neutral matrix (its three rows, `m_ColorTransform0-2`,
written as the identity after the game writes them): the same image as with the color correction off, and the
antialiasing back too.
