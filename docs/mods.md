# The Mods tab: the note highway, the note effects, two sounds and the gameplay

**Status (2026-11-27):** ported from GH Warriors of Rock (its `docs/mods.md`) and GH Aerosmith, every C site found
again in this game and checked instruction by instruction (local_docs/56). Built; the game started with all of them on
(the highway's script data changed as the log shows, no error). Gustavo played songs with the highway's scale, length
and perspective changed: the highway, and the multiplier and Star Power meter attached to its edge and turned with it,
right. The other rows not reported one by one yet.

Every option is off by default, which means the game is as on the console, and each one applies when the game starts.
The launcher's **Mods** tab has them in Highway, Sound and Gameplay; the Highway section has the preview drawn from
the installed game's own textures (the skull logo's highway, the notes' cup, ring and cap; RecompLauncher 3.39). Not
here: the highway's pictures (gallery) and mod packs (Gustavo's choice); the custom textures folder works without them.

| Row | cvar (`ghmetallica_options.toml`) | Values |
|---|---|---|
| Highway scale | `ghmetallica_highway_scale` | 80-120 % in steps of 5; 100 = the console's |
| Highway length | `ghmetallica_highway_length` | 100, 125, 150 or 170 %; 100 = the console's |
| Highway perspective | `ghmetallica_highway_perspective` | 25-150 % in steps of 25; 100 = the console's |
| Notes at the console's speed | `ghmetallica_highway_keep_speed` | `false`; `true` with a perspective other than 100 % |
| Highway style | `ghmetallica_highway_style` | `"original"`, `"dark"` |
| Highway opacity | `ghmetallica_highway_opacity` | 30-100 % in steps of 10; 100 = the console's |
| Note effects: hit burst, Star Power burst, sustain sparks, open note and kick wave | `ghmetallica_fx_hit_burst`, `ghmetallica_fx_star_power_burst`, `ghmetallica_fx_sustain`, `ghmetallica_fx_open_note` | `true`; `false` hides it |
| Whammy sound effect | `ghmetallica_whammy_sound` | `true`; `false` keeps the pitch |
| Lower the track on a miss | `ghmetallica_miss_lower` | `true`, the console's; `false` never lowers it |
| Instrument volume on a miss | `ghmetallica_miss_volume` | 0-100 % in steps of 10; 0 = muted, the console's |
| Infinite front-end (Gameplay) | `ghmetallica_infinite_front_end` | `false`, the console's; `true` on |
| Sustain drop leniency (Gameplay) | `ghmetallica_sustain_leniency_ms` | 0-200 ms in steps of 5; 0 = the console's |
| (no row) Custom textures | `native_x_renderer_texture_replacements` | a folder, `"textures"` next to the game |

## The highway's shape (scale, length, perspective)

**How the game draws the highway:** in 2D, from its far end to the strike line at y = 655 of the game's 720. One
player's highway (`highway_guitar1`) is 350 high, 160 wide at the top and 512 at the bottom, cut into 1024 rows that are
linear in time (a note crosses them in `scroll_time - destroy_time`: 1.5 s on Expert) and whose heights follow
h[i] = (h[i-1] · `perspectivefact`)^`perspectiveexp`. It is GH Warriors of Rock's highway to the digit. Two and three
players' highways (`highway_guitar2`, `highway_guitar3`) have their own sizes and projection.

- **Length:** each note shows up that much earlier (on Expert 1.5 s on the console, 2.25 s at 150 %). The console's
  highway continues beyond its far end in its own perspective: the console's part stays where it was and every note
  reaches the strike line at the console's speed. Every player's highway.
- **Perspective:** the projection's compression times p, flatter below 100 % (as seen from higher), steeper above. The
  notes take the same time to cross the highway, so they arrive slower near the strike line below 100 % (0.78 of the
  speed at 75 %) and faster above. **Notes at the console's speed** multiplies the times on the highway by that speed
  instead (each note then shows for less time below 100 %: 1.18 s at 75 % on Expert).
- **Scale (one player):** every size of the one-player highway times s, from the strike line: the gems, beat lines,
  sustains, sidebars, strike buttons, strings and the Star Power effect with it. This game has no table that scales the
  whole highway with its meters (GH Warriors of Rock's `highway_scale_chart`), so the multiplier and the Star Power meter
  beside it (the HUD layouts `hud_1g` / `hud_1g1v`, their group `g1` at (592, 350), loaded with the song's zone) are
  scaled about the strike line's middle too, right before the game builds the HUD (`GHMetallicaHudLayoutHook` at
  CreateScreenElement's entry); with the length or the perspective the group also follows the highway's right edge at
  the meter's bar's height, turned about the bar's middle by the edge's change of lean (a negative `rot_angle` turns
counterclockwise on screen). The log: `[mods] the HUD (hud_1g) with the highway: ..., turned N degrees`. The band's rock meter (top left) keeps
  its place. With two or more players the meters stay as on the console.
- **How:** `src/mods.cpp` changes the three structs, `difficulty_list_props`' scroll times and `destroy_time` in the
  game's script data before the game first reads them (`src/script_globals.cpp`, at the first `$` read of any of them;
  the interpreter's hooks in `src/debug_menu.cpp`). The game's own `generate_pos_table` then builds the highway.
- **Limit:** the far end stays below y = 50; a length that does not fit is shortened in steps of 5 %, and the log says
  so.
- **The log:** `[mods] the one-player highway: ...` with its height, far end, top width and projection.

## Style and opacity

- **Dark** is the community's black highway: `highway_normal` (the highway's color, a multiplier on its picture) from
  `[255 255 255 255]` to `[0 0 0 255]`, and `highway_starpower` (the color it returns to in Star Power after a miss) from
  `[64 255 255 255]` to `[64 0 0 255]`.
- **Opacity:** below 100 % the venue shows through the highway; the notes, the lines and the sidebars stay opaque. The
  alpha of `highway_normal`, `highway_starpower` and `highway_pulse` (a miss's flash). The game also stops drawing the
  venue under the highway: World Tour's 3D prepass (`create_highway_prepass` draws a highway-shaped model first,
  `enable_highway_prepass` makes it active). With the opacity below 100 %, `enable_highway_prepass`'s
  `SetViewportProperties` calls do nothing (a hook at its entry, `0x823F8BD0`), which is how the game's own
  `disable_highway_prepass` leaves it: the venue drawn whole. The log: `[mods] the highway's cut-out of the venue left
  out`.

## Note effects

Each switch hides one effect on the strike line; the notes, their points and the sound do not change
(`src/note_effects.cpp`).

- **Hit burst** and **Star Power burst:** `NoteFX` (`sub_8219A640`) makes, at each hit, a burst of particles and a flash
  sprite (blue with Star Power). Hidden, it skips from the burst (`0x8219A8C0`) to where it writes the ids back to the
  script (`0x8219AA68`), the game's own way when the strike line's container is missing.
- **Sustain sparks:** `WhammyFXOn` (`sub_8219AAD0`) sees an empty pattern (`0x8219ABD0`), so no fret's sparks start.
- **Open note and kick wave:** `Create2DParticleSystem` (`sub_821B1AD8`) answers 0 for the wave's three materials, as
  when its 80 systems are in use.

## Two sounds

- **Whammy sound effect:** off, the whammy bar no longer bends a held sustain's pitch: the bend given to the stream at
  `0x821488E0` (`sub_82148620`) is held at 1.0. The bar still wobbles the note on the highway and fills Star Power.
- **Lower the track on a miss** and **Instrument volume on a miss:** on a miss or a strum without a note the game mutes
  your instrument's track until the next hit (`GuitarEvent_MissedNote`, `GuitarEvent_UnnecessaryNote`,
  `UpdateGuitarVolume`). The ramp (`sub_820E2CC8`) gets the "on" flag instead, and its target times the percentage, in
  the console's ramp down time (`0x820E2E44`). A miss is told from the game's other mutes by the last script to read a
  global on that thread (`src/script_globals.cpp`) and by the player having been on. Guitar and bass; in a face-off or
  a battle (the two parts through a crossfade table) only 100 % changes it; the drums mute through other code. The log:
  `[mods] a miss (script 8D14D919, player 1): the instrument kept at 50 %`.

## Gameplay

- **Infinite front-end:** as in Clone Hero and YARG, a hammer-on, pull-off or tap note fretted before it reaches the hit
  window counts as soon as it enters it. A miss or an overstrum clears it. Strummed notes are not changed.
  `src/gameplay.cpp`: a player's input each frame (`sub_82137F18`) makes a hammer candidate only when the frets held
  differ from the last frame's (player + `0xC0E8`); once they changed since the last hit or miss, each frame without a
  strum is made one with a change (`0x8213878C`). A hit (`0x82138DC4`), a miss (`0x821381E8`) and an overstrum
  (`0x82139068`, `0x821390B0`) end it.
- **Sustain drop leniency:** a sustained note's fret let go is still held for that long (Clone Hero's setting): let go
  a moment early, or lift a finger for an instant, and the sustain is not dropped. While a fret is forgiven the sustain
  scores as if held. `src/gameplay.cpp`: a player's sustain each frame (`sub_82148DA8`) reads the frets held; at
  `0x82148F58` the sustaining frets let go less than the leniency ago are added. A string broken in Battle stays broken.

## Turning them off

Set each row back to its default (the launcher's Reset in each section), or the cvars to `100`, `100`, `100`, `false`,
`"original"`, `100`, the note effects' and the sounds' switches `true`, `ghmetallica_miss_volume = 0`,
`ghmetallica_infinite_front_end = false` and `ghmetallica_sustain_leniency_ms = 0`. Nothing is then changed: the
interpreter's hooks do not run for the mods.
