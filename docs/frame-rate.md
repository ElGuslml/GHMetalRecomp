# Frame rates above 60

**Status: working, experimental (2026-10-25).** The game runs at 120, 144, 160, 165 or 240 FPS, chosen in GH Metallica
Launcher's frame rate row (offered up to the monitor's refresh rate). Checked: 120 FPS through the career's first song
at the console's speed, 160 FPS in the menus; Gustavo's play test at 120 and 160: songs in sync and smooth, the boot's
star and both calibrations as at 60, the whammy on star power sustains as at 60.

**2026-11-27 (GH Warriors of Rock's rates, local_docs/56):** the row also offers 72, 75, 90 and 100 (for a PC that
cannot hold 120 and a monitor they fit), and, experimental, 300, 360, 480 and Unlimited (1000 Hz, with V-Sync off).
With V-Sync on, a rate above the display's runs at the display's (`src/options.cpp` logs it). The clamps go to 1000
(`src/framerate.cpp`, `src/thread_waits.cpp`); the presses kept for scripts and the whammy's samples hold a 60th of a
second at 1000 FPS (32 each).

## Symptom

The game runs at 60 FPS, as on the console, also on a monitor that shows more.

## Cause

The game paces its frames by the console's vertical blank, 60 times a second: it shows a frame when the previous
one has been shown and on the next vertical blank. No patch for a higher frame rate exists for any Guitar Hero
(Xenia's game patches, RPCS3's patches): they already run at 60 on the consoles.

## Fix

The vertical blank the SDK emulates runs at the chosen rate (`ghmetallica_frame_rate`, which sets the SDK's
`video_mode_refresh_rate`; `src/framerate.cpp`, `src/options.cpp`), and the game shows a frame on each one. Its clock
measures real time, so it keeps its speed: at 120 FPS the career's first song took as long from its start to the
failure of a player who presses nothing as at 60 (75.8 s and 74.5 s). With the vertical blank emulated every
millisecond (`vsync = false`) the menus ran at about 660 FPS: the game has no limit of its own.

The threads' waits follow the vertical blank's rate (`src/thread_waits.cpp`; their first version assumed 60 Hz and
held 120 at about 67 FPS).

Some of the game's timing counts frames instead of time, and ran twice as fast at 120 FPS and faster still at 160
(Gustavo: the boot's spinning star, the audio calibration's beeps after the first four, the video calibration's
targets). `ghmetallica_frame_rate_fix` (on) covers:
- **script waits in game frames** (`Wait N gameframes`, about 300 in the game's scripts, used by loops that animate a
  little each frame): above 60 FPS each lasts what it lasts on the console, N / 60 s, and a loop of them keeps the
  console's pace (the audio calibration's beeps: every 1.066 s at 60, 120 and 160 FPS, measured). Except the one
  loop that measures its own time: star power's drain, which takes the frame's time (`current_deltatime`) off the
  meter each frame. Held to 60 passes a second it took 60 frames' time a second, and star power lasted 160 / 60 times
  as long at 160 FPS (Gustavo, 2026-10-27). It runs every frame again; no other script of the game's 7822 waits in game
  frames and reads the frame's time;
- **button presses polled by those scripts**: a press shows for one frame, and a script held to the console's pace
  skips frames, so the calibrations missed strums (3 of 7 at 160 FPS in a test). Each script is given, once, the
  presses of the frames it skipped (7 of 7);
- **the whammy on a sustain**, told by the frame: the bar counted as moving when it moved more than 3 % of its
  travel since the previous frame, for the next 5 frames, and a star power sustain turns blue or back after 5 frames
  in a row. At 120 a frame's movement is half as big and 5 frames half as long, so the blue came and went (Gustavo).
  The bar is compared with its position a 60th of a second before, and the 5 frames last 5 / 60 s;
- **the loading screen**, which turns its star by a fixed angle each frame: the angle is scaled to the frame rate
  (3.60 radians a second at 60, 3.52 at 160 while the boot ran at 156 FPS; 9.34 without this);
- **clocks counted in vertical blanks**, which divide by the game's vertical blanks per second (60, or 50 for PAL):
  they divide by the real rate. The game's value itself stays 60, as other code compares it with 60.
- **the frets falling back** (2026-11-05, GH5's fix): on a hit the fret heads rise 20 pixels and fall back in 0.1 s. Each
  pass of the script `button_checker` (`0x716BADDC`, through `sub_82147B18`) lowers them by the frame's time; held to 60
  passes a second they fell back in 0.27 s at 160 FPS (measured in GH5). It runs every frame again (at 160 FPS: 160
  passes a second, 59 held);
- **the guitars' strings** (2026-11-04): Gustavo's character's strings shook wildly above 60 FPS while he played.
  The strings are placed each pass of a script loop (`BandManager_PrepareBandForRender`, then `Wait 1 gameframe`;
  script 0x827BA6B0): each string's start, end, fretting point and vibrating point, in the world, from the instrument's
  bones that frame. With the game-frame waits held to 60 passes a second (above), they were placed every second or
  third frame at 120 or 160 FPS and stayed where the guitar had been in between (a temporary probe: placed every
  16.7 ms at 120 FPS). That script's waits are not held now, as star power's drain. Placed every frame, their
  vibration (amplitude x sin(2 pi x 62 Hz x time), fading 0.99 a frame, `sub_82122138`, `sub_8211CFD0`) would show
  its real 62 Hz instead of the 2 Hz wobble 60 FPS shows: above 60 Hz the frequency is that 2 Hz and the fade 0.99 per
  60th of a second (hooks `0x821221B8` and `0x8211D00C`; the fade measured 0.546 a second at 60 and 0.545 at 160).
- **the physics** (Havok, 2026-11-04): the world is stepped by a fixed 1/60 s each frame (`sub_823B7798`), so above
  60 FPS it ran faster than real time (2.67 times at 160). Above 60 Hz it is stepped by the frame's own time (hook
  `0x823B77E4`, `GHMetallicaPhysicsStepHook`), as GH Aerosmith's fix for its hair and cables. Nothing seen depended on
  it here yet.
- **Star Power by Select** (2026-11-27, GH Warriors of Rock's finding; local_docs/56): the script
  `check_for_star_power` reads Select as the one-frame pressed bit through `check_for_star_power_CFunc`
  (`sub_8219BD68`) once a game frame, so above 60 FPS a press often fell in a frame it skipped (about half at 120 in
  GH Warriors of Rock). It is given the presses of the frames it skipped, as the calibrations' `ControllerMake`
  (hooks at its entry and its three exits). The log says `[frame rate] star power: a Back press ...` when it helped;
- **the music's start** (2026-11-27): `begin_song_after_intro` (`0x647F97EE`) waits a game frame per pass until the
  song's clock reaches the music's start, then unpauses the music; held to 60 passes a second it started up to
  16.7 ms late. It runs every frame now, as the frets' fall.

## Turning it off

Choose 60 FPS in GH Metallica Launcher's frame rate row, or start the game with `--ghmetallica_frame_rate=60`.
`--ghmetallica_frame_rate_fix=false` keeps the higher rate without those fixes (to compare). A calibration made at a
higher frame rate before these fixes may be off: calibrate again.
