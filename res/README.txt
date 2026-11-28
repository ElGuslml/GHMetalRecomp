GHMetalRecomp {VERSION} - Guitar Hero: Metallica (Xbox 360), for Windows
========================================================================

A static recompilation of the Xbox 360 game to native Windows. The game's code is already translated and
compiled into GHMetallicaRecomp.exe: you do not need to compile anything. You do need your own copy of the
game, because this package contains no game files.

Not affiliated with Microsoft, Activision, Neversoft or Metallica.


REQUIREMENTS

- Windows 10 or 11, 64-bit.
- A GPU with up-to-date drivers that support Vulkan (NativeXRenderer, the default renderer) or
  Direct3D 12 (the Xenos renderer).
- A CPU with SSE4.2 (practically any 64-bit CPU from 2009 on).
- Microsoft Visual C++ Redistributable 2015-2022 (x64). Most PCs already have it. If Windows says that
  MSVCP140.dll or VCRUNTIME140.dll is missing, install it from:
  https://aka.ms/vs/17/release/vc_redist.x64.exe
- Your Guitar Hero: Metallica disc as an ISO file (the USA / Europe disc; about 7.2 GB once installed).
- An Xbox 360 guitar. Any other controller works as a guitar too, and so does the keyboard.
- To sing (experimental): any microphone connected to the PC, and a controller for the singer.


INSTALLATION

1. Either run the installer (GHMetalRecomp-{VERSION}-setup.exe: it installs for your Windows user, without
   administrator rights), or extract this zip to any folder, for example C:\Games\GHMetalRecomp.

2. Run "GH Metallica Launcher.exe". The first time, it asks for your Xbox 360 ISO, checks that it is the right
   game and extracts its files next to the launcher, then asks you to create your profile (your saves,
   achievements and playtime, shared with the other ElGus Recomps launchers). You only do this once.

   You can also copy the game files yourself instead: put the contents of the disc into the "assets"
   folder, so that assets\default.xex exists (extract-xiso, https://github.com/XboxDev/extract-xiso/releases,
   gets them out of an ISO).

3. Choose your options and press PLAY. Next time you can start GHMetallicaRecomp.exe directly: it uses the
   options you saved.

4. Calibrate: in the game's options, run the audio and video calibration once, so that the notes match what
   you hear on your own speakers or headphones.

If your default.xex is not the version this build was made from (CRC32 A7C93B87), the game warns you: a
different version will most likely crash.


"WINDOWS PROTECTED YOUR PC" / UNKNOWN PUBLISHER

The executables are not code-signed, so Windows SmartScreen warns about an unknown publisher the first time
you run them. To avoid it with the zip, unblock it before you extract it: right-click it, Properties, tick
"Unblock" at the bottom of the General tab, OK, and then extract it. Otherwise click "More info" and then
"Run anyway" in the warning (once for each program).


GH METALLICA LAUNCHER

The launcher works with the mouse, the keyboard or a controller. Changes are saved automatically and apply
when you press PLAY.

- Play: starts the game, with your current settings, achievements and updates at a glance. The first time,
  and after an update of the game or of your graphics driver, it first shows "Compiling shaders" for a
  moment: it prepares the game's graphics for your graphics card, so that the game does not stutter the
  first time it shows something (with NativeXRenderer). Skip starts the game at once; it then compiles
  them as you play.
- Your profile (your picture at the top right): hours played, streaks, the week's activity, your games
  and your favorite achievements; edit your name, picture and color, or switch profiles.
- DLC: choose the folder where you keep your Xbox 360 packages (LIVE, PIRS or CON files, in it or its
  subfolders). The game reads them from there: nothing is copied, and the other ElGus Recomps launchers can
  use the same folder. The packages are listed by the game they were made for, each with a switch; those
  made for another game come turned off (this game would only pass them by). Metallica's "Death Magnetic"
  album (the package made for Guitar Hero III, which this game also reads) adds 10 songs to Quickplay's song
  list (its blue button shows the downloaded content). DLC installed by an earlier version keeps working; if
  your folder has the same packages, "Remove copies" deletes the installed copies to free space (it asks
  first, and never touches your folder).
- Achievements: the game's 50 achievements, unlocked or not. In the game, F7 shows the same list.
- Controls: your guitars, controllers, the keyboard and the microphone.
  - A guitar or a controller: what each of its buttons does. A guitar's frets are A, B, Y, X and LB of an
    Xbox controller, strum is the D-pad, the whammy bar the right stick (a controller's, pushed to either
    side) and Star Power Back. A controller's Instrument: Guitar, Drums, or Vocals for the singer (see
    SINGING). With Drums, Drum kit chooses 5 lanes (Guitar Hero) or 4 lanes (the game's Rock Band highway, as
    with a Rock Band drum kit on the console); a real drum kit has the same choice.
    "Strum when a fret is pressed" makes the frets of every controller playing guitar strum as you press
    them, in songs. Each controller keeps its own assignments. Whammy bar: how far the game reads the bar.
    If it reads pressed with the bar at rest, or does nothing (some third-party guitars), press Assign,
    push the bar all the way and hold it, then let it go; X clears the assignment. Tilt: the same, if tilting
    gives you no Star Power (a Wii or PS3 guitar): press Assign, tilt the neck up as for Star Power and hold it,
    then go back to your playing position.
    Xbox One guitars (the PDP Riffmaster and Jaguar, the Mad Catz Stratocaster, the CRKD / RedOctane Stage
    Tour) are read through Microsoft GameInput: if your PC lacks it, the device list shows "Xbox One guitars ·
    GameInput missing · Install", which installs it (Windows asks for an administrator's consent).
  - Keyboard (experimental): turn on "Play with keyboard and mouse" to play with the keyboard as a guitar
    (frets D F J K L, strum with the Up and Down arrows, Star Power with Space, Start with Enter), and change
    any key. "Strum when a fret is pressed" makes each fret strum as you press it, in songs. Shift, Ctrl
    and Alt can be keys of their own (press and release one alone): each side is a separate key, so Left
    Alt can be Star Power. F1 to F12 can be assigned too: a key on a control only presses that control.
    Instrument: Drums plays the keyboard as a drum kit with keys of its own (5 lanes: D red, F yellow,
    J blue, K orange, L green; 4 lanes: K green; Space the kick pedal, Backspace Star Power); your guitar
    keys stay as they were.
  - Microphone (experimental): the microphone you sing with, its channel and gain, and its level (see
    SINGING).
- Mods (changes to the game itself; each applies when the game starts):
  - Highway: the preview at the right draws the note highway with the game's own textures, read from your game
    files: an approximation of the game's look.
    Highway scale (100 % by default): the note highway smaller or larger, 80 to 120 %, from the strike line.
    Highway length (100 % by default): each note shown that much earlier (125, 150 or 170 %), as in Clone
    Hero: the highway continues beyond its far end in its own perspective, and the notes reach the strike
    line at the same speed; the timing to hit them does not change; if it does not fit the screen it is
    shortened.
    Highway perspective (100 % by default): 25 to 150 %, flatter (as seen from higher, the far notes larger)
    or steeper; below 100 % the notes move slower near the strike line, above it faster. Notes at the
    console's speed (off by default, under the perspective): they reach the strike line as fast as at 100 %
    whatever the perspective.
    Highway style (Original by default): Dark is the community's black highway. Highway opacity (100 % by
    default): below it the venue shows through the highway (the notes and lines stay solid).
    Note effects (all on by default, as on the console): Hit burst (the flames and sparks of each note you
    hit), Star Power burst (the blue one while your Star Power is on), Sustain sparks (while you hold a long
    note), Open note wave; off hides each one, nothing else changes.
  - Gameplay: Infinite front-end (off by default): hammer-on, pull-off and tap notes fretted before they
    reach the strike line count as they enter the hit window; a miss clears it.
    Sustain drop leniency (Off by default, as on the console): 5 to 200 ms; a long note's fret let go is
    still held for that long, so letting go a moment early to reach the next note, or lifting a finger for
    an instant, does not cut the note.
  - Sound: Whammy sound effect (on by default): off, the whammy bar no longer bends your sustained notes'
    pitch (it still fills Star Power). Lower the track on a miss (on by default, as on the console), and
    under it Instrument volume on a miss (Muted by default, as on the console): how much of your guitar's or
    bass's track stays when you miss a note or strum without one, 10 to 100 %.
  - Tools: Game debug menu (off by default): the debug menu its developers used, in the main menu and the
    pause menu (its texts in English; Unlock All and the money items change your save). Debug keys (off by
    default): F3, F4 and ` open the developer's windows in the game (frame times, settings, console).
  - Custom textures (NativeXRenderer only, no launcher row): an image in the "textures" folder next to
    GHMetallicaRecomp.exe, named by a texture's hash (16 hexadecimal digits, then anything; .png, .jpg or
    .jpeg; subfolders too), replaces that texture. To find a texture's hash, add to ghmetallica.toml
    native_x_renderer_texture_log = true (each texture's hash in the log) or native_x_renderer_texture_dump =
    true (each one as a DDS file in texture_dump).
- Settings:
  - Display: the monitor, fullscreen, borderless or window, the resolution, the image format (fill a screen
    wider than 16:9, where the stage is seen wider while the note highway, the HUD and the menus stay 16:9
    in the center, or keep 16:9 with bars). Smoothness: the frame rate, 60 FPS (original), and 72, 75, 90,
    100, 120, 144, 160, 165 or 240 FPS (experimental; the songs keep their speed and stay in sync at every
    frame rate), and 300, 360, 480 or Unlimited (experimental, with V-Sync off: with V-Sync on the game runs
    at your monitor's rate), and V-Sync (on by default: no tearing, and no extra delay; leave it on with a
    G-Sync or FreeSync monitor too).
  - Graphics: the renderer and the graphics card. NativeXRenderer (the default) draws the game natively with
    Vulkan; Xenos emulates the Xbox 360 GPU instead (DirectX 12 or Vulkan): choose it if something looks wrong
    with NativeXRenderer, and tell us where. Graphics card: on a PC with two (a laptop's integrated and
    dedicated ones), the one the game draws with. Upscaling: AMD FSR 1 or NVIDIA NIS draw the game with fewer
    lines than your screen's and enlarge it keeping edges and text sharp (for a 4K screen or a slower
    graphics card), down to 360 lines on a 1080p screen; under it its quality, the internal resolution the
    game is drawn at (down to 360 lines), and "Lower resolution for": the stage, the band and the crowd only,
    keeping the note highway, the HUD and the menus at the screen's resolution, or the whole image, the
    lightest. Image: antialiasing (SMAA or FXAA), sharpness (it works without upscaling too), anisotropic
    filtering, Ambient occlusion (Original, the game's look; Low to Ultra, soft shadows in the corners and
    folds of the whole scene, the band included, for some work of the graphics card; the stage's light beams
    and haze keep their light) and Texture detail (the venue's textures half a level or a whole one sharper).
  - Effects: the game's screen effects (bloom, depth of field, color correction, film grain, vignette, ink
    blotches), each on by default; off, the grain goes with the color correction.
  - Audio: the output device (Windows default, or another one), the channels (Automatic, Stereo or Mono: the
    same sound on both sides), the volume (0 to 200 %: above 100 % the game is louder than its own mix and its
    loudest moments can distort), mute while another window is in front, and Low latency audio (off by
    default): the game takes your audio device in exclusive mode and the sound comes sooner (about 55 ms on a
    USB audio interface); other programs cannot play on that device while the game runs. Calibrate the audio
    again after changing it.
  - Game: the launcher's language and the game's (English, French, German, Italian or Spanish; the game has
    no language menu of its own). Skip the intro videos (off by default): the game starts at its title
    screen.
  - Online (experimental): online play with your Steam friends (see ONLINE PLAY).
  - Updates: the launcher checks for a new version when it starts (you can turn that off) and installs it
    for you, keeping your saves, settings and game files. Get beta versions (off by default) offers the betas
    too. Play shows a new version as a button when there is one.


SINGING (EXPERIMENTAL)

Any microphone connected to the PC works as the game's Xbox 360 USB microphone:
1. In the launcher's Controls tab, choose Microphone (under the keyboard) and pick your microphone, or the
   Windows default. With an audio interface, pick the channel of the input your microphone is on.
2. Sing as loud as you will in a song and watch the Level bar: it should reach the yellow without touching
   the red. Change the Gain if it does not (it starts at -12 dB).
3. Choose the controller that sings and set its Instrument to Vocals. In Quickplay, that controller sings.
If the pitch line jumps around, lower the Gain; if the game does not hear you, raise it. Headphones help: with
speakers, the microphone hears the song too. While a microphone is chosen, Windows shows that the game is using
it.


ONLINE PLAY (EXPERIMENTAL)

The game's online modes with your Steam friends (Pro Face-Off, Battle, Band Quickplay and the rest), without
Xbox Live. Everyone needs Steam running and signed in, and this same version of the game.
1. In the launcher's Settings > Online, turn on Online play, on every PC (Through Steam turns on with it).
2. In the game, go online from the main menu, as on the console: the party, invites, the modes. Your Steam
   friends who have the game open are in its friends list: invite them from there.
3. An invite shows at the top of the screen: hold START (or Enter) for 2 seconds to join.
You can also invite a friend from Steam's friends list (Invite to game), or join a friend there (Join game):
the game takes you to their party. No port needs opening: Steam carries the game between you. Steam shows you
playing "Spacewar" (Valve's test app, which games without a Steam page of their own use).


MORE THAN ONE CONTROLLER

The controller that presses a button at the title screen ("PRESS ANY BUTTON TO ROCK") plays with your profile
and its saves. The other controllers join as its guests, as on the Xbox 360 ("Name (1)", "Name (2)"): they play
without saves of their own.


QUITTING THE GAME

On the title screen or in the main menu, press B (the red fret): the game asks whether to quit. A (the green
fret, or Enter) quits, B (or Escape) goes back.


STEAM BIG PICTURE

Add GHMetallicaRecomp.exe as a non-Steam game: it starts straight into the game with the options saved by
GH Metallica Launcher. You can also add "GH Metallica Launcher.exe" to change options with a controller.


FILES

- ghmetallica.toml           Base settings. Created with the defaults this game needs if it is missing.
- ghmetallica_options.toml   What GH Metallica Launcher saves. Loaded after ghmetallica.toml.
- logs\                      Log files: the game's (ghmetallica_NNN.log) and the launcher's (launcher_NNN.log,
                             with a .dmp file when it stopped responding). Attach the latest ones when you report
                             a problem.
- userdata\                  The shader cache and the installed DLC. Keep this folder if you move the game to
                             another folder. If the game folder cannot be written (for example under Program
                             Files), it goes to Documents\ghmetallica instead.
- Your saves, achievements and playtime are in your profile: %APPDATA%\ElGuslml Recomps.

Command line options (--name=value, for example in Steam launch options) win over both files, e.g.
--user_language=1 (English), --ghmetallica_frame_rate=120, --native_x_renderer=false (the Xenos renderer) or
--gpu_adapter=10DE:2782 (a graphics card by its PCI IDs, vendor:device in hexadecimal, as the launcher's
Settings > Graphics writes it).


REPORTING A PROBLEM

Tell us on Discord (https://discord.gg/XQtM5TmNs8) or open an issue on the project's page, with where in the
game it happened, a screenshot if you can, and the latest files in the logs folder (the game's and, if the
launcher misbehaved, the launcher's).


KNOWN ISSUES

- Songs have been played with an Xbox 360 guitar on guitar and bass parts, sung with a PC microphone, and
  played online with friends. Drums have not been tested in a song yet.
- Singing is experimental (tested with one microphone): if the pitch line jumps or the game misses your
  voice, change the microphone's Gain in the launcher.
- Some USB audio interfaces add delay in Windows' shared audio mode (a Focusrite Scarlett about 20 ms more
  than a motherboard's audio): calibrate the audio in the game's options.
- Above 60 FPS is experimental: something may still run too fast, above 240 FPS more so. Tell us
  what and where.
- Playing with the keyboard is experimental.
- In an ultrawide window, the second controller's "not signed in" screen shows a colored band at its right
  edge.
- The first time an effect appears, it may show up a few frames late.
- With the color correction off, NativeXRenderer's antialiasing (SMAA or FXAA) does not apply; the ambient
  occlusion and upscaling still do.
- A frame rate that is not a whole fraction of your monitor's refresh rate (90 FPS on a 144 Hz monitor, for
  example) looks uneven with V-Sync, unless your monitor has G-Sync or FreeSync.
- The leaderboards and the other features that needed Activision's servers are gone with them.


MORE INFORMATION

{MORE_INFO}

GHMetalRecomp's own code is under the MIT license (LICENSE). It is built on the ReXGlue SDK and other
components under their own licenses: see THIRD_PARTY_NOTICES.md and the "licenses" folder.
