<p align="center">
  <img src="res/icon.svg" width="200" alt="GHMetalRecomp icon">
</p>

<h1 align="center">GHMetalRecomp</h1>

<p align="center">
  <a href="https://github.com/ElGuslml/GHMetalRecomp/releases/latest"><img alt="Latest release" src="https://img.shields.io/github/v/release/ElGuslml/GHMetalRecomp?style=for-the-badge&label=Latest%20release&color=c5dc3a"></a>
  <a href="https://github.com/ElGuslml/GHMetalRecomp/releases"><img alt="Latest beta" src="https://img.shields.io/github/v/release/ElGuslml/GHMetalRecomp?include_prereleases&sort=semver&style=for-the-badge&label=Latest%20beta&color=7c8f1f"></a>
</p>
<p align="center">
  <a href="https://github.com/ElGuslml/GHMetalRecomp/releases"><img alt="Downloads" src="https://img.shields.io/github/downloads/ElGuslml/GHMetalRecomp/total?style=for-the-badge&label=Downloads&color=30363d"></a>
  <a href="https://discord.gg/XQtM5TmNs8"><img alt="Discord: join the server" src="https://img.shields.io/badge/Discord-Join%20the%20server-5865F2?style=for-the-badge&logo=discord&logoColor=white"></a>
  <a href="https://ko-fi.com/elguslml"><img alt="Ko-fi: support me" src="https://img.shields.io/badge/Ko--fi-Support%20me-FF5E5B?style=for-the-badge&logo=kofi&logoColor=white"></a>
  <a href="https://x.com/ElGuslml"><img alt="X: follow @ElGuslml" src="https://img.shields.io/badge/X-Follow%20%40ElGuslml-000000?style=for-the-badge&logo=x&logoColor=white"></a>
  <a href="https://github.com/ElGuslml/ElGusRecomps"><img alt="More games: ElGus Recomps" src="https://img.shields.io/badge/More%20games-ElGus%20Recomps-2f6b45?style=for-the-badge&logo=github"></a>
</p>

🎸 **Play Guitar Hero: Metallica on your PC, natively.** The Xbox 360 game by Neversoft (2009), recompiled to run
directly on Windows: no emulator to set up, sharp graphics, wide screens, high frame rates, and your Xbox 360
guitar.

> [!IMPORTANT]
> 💿 **You need your own original copy of the game.** This project does not include any of the game's files, and
> never will.
> - To play, you need an Xbox 360 copy of *Guitar Hero: Metallica* that you own (the USA / Europe disc).
> - You make an image (ISO) of your own disc, and the launcher installs the game from it.
> - Please do not ask for the game's files, and do not share them or links to them.
>
> This project is not affiliated with or endorsed by Microsoft, Activision, Neversoft or Metallica.

> [!NOTE]
> 🤘 **Version 1.0.** Songs have been played from start to finish with an Xbox 360 guitar, on guitar and bass parts,
> sung with a PC microphone, and played online with friends. Guitar Hero: Metallica shares its engine with
> [GHVanHRecomp](https://github.com/ElGuslml/GHVanHRecomp) and [GHSmashHRecomp](https://github.com/ElGuslml/GHSmashHRecomp),
> and what [GHWoRRecomp](https://github.com/ElGuslml/GHWoRRecomp) adds, such as its Mods tab, is here too. If
> something goes wrong, please [tell us](#-reporting-a-problem)!

> [!WARNING]
> ⚠️ **Not fully tested yet:** AMD and Intel graphics cards (AMD only in a simulation so far), and drum kits. If you
> play with one and something goes wrong, please report it in [issues](https://github.com/ElGuslml/GHMetalRecomp/issues)
> or on [Discord](https://discord.gg/XQtM5TmNs8).

## 🎮 How to play

1. **Download** the latest version from [Releases](https://github.com/ElGuslml/GHMetalRecomp/releases/latest):
   - **the installer** (`GHMetalRecomp-...-setup.exe`): installs for your Windows user, no administrator rights
     needed, with a Start menu shortcut; or
   - **the zip** (`GHMetalRecomp-...-win64.zip`): extract it into any folder you can write to (not `Program Files`).
2. **Open GH Metallica Launcher.** The first time, it asks for the ISO of your game, checks it and installs the game
   files (about 7.2 GB), then asks you to create your profile. You only do this once.
3. **Pick your settings and press PLAY.** 🎉
4. **Calibrate:** in the game's options, run the audio and video calibration once, so that the notes match what you
   hear on your own speakers or headphones.

<p align="center">
  <img src="docs/images/launcher-welcome.png" width="49%" alt="The first run: welcome">
  <img src="docs/images/launcher-profile.png" width="49%" alt="Creating your profile">
</p>
<p align="center"><sub>The first run: the launcher checks your ISO, installs the game from it, and asks for your profile.</sub></p>

From then on, the launcher keeps itself up to date: when a new version comes out, it offers to install it for you.

### 💻 What you need

- Windows 10 or 11 (64-bit).
- A graphics card with up-to-date drivers that support Vulkan (practically any card from the last ten years).
- The [Microsoft Visual C++ Redistributable](https://aka.ms/vs/17/release/vc_redist.x64.exe) (most PCs already
  have it).
- An Xbox 360 guitar, or an Xbox One guitar (through Microsoft GameInput, which the launcher offers to install). Any
  other controller works as a guitar too, and so does the keyboard.
- To sing: any microphone connected to the PC, and a controller for the singer.

## ✨ Features

- 🎸 **Your guitar:** an Xbox 360 guitar plays as on the console, whammy bar and Star Power included. Any other
  controller is a guitar too, and the keyboard can be one (experimental: turn it on in the launcher's Keyboard page;
  frets on D F J K L). Each controller's buttons can be reassigned in the launcher, and a whammy bar that reads
  pressed at rest or does nothing, or a tilt that gives no Star Power (some third-party guitars), can be assigned there.
- 🎮 **Auto-strum, GH2 / GH3 style:** on a controller or the keyboard, each fret strums as you press it, so you play
  with the frets alone (a chord is one strum). Turn it on in the launcher's Controls tab; it only acts during a song,
  so the menus work as usual. The whammy bar is the right stick, pushed to either side.
- 🎸 **Xbox One guitars:** the PDP Riffmaster and Jaguar, the Mad Catz Stratocaster and the CRKD / RedOctane Stage
  Tour read through Microsoft GameInput, as in [GHWoRRecomp](https://github.com/ElGuslml/GHWoRRecomp). The launcher
  offers to install GameInput if your PC lacks it.
- 🥁 **Drum kits on five or four lanes:** a Guitar Hero kit, a Rock Band kit, a controller or the keyboard as drums,
  on five lanes (Guitar Hero's) or four (Rock Band's) as you choose in the launcher's **Controls** tab.
- 🎤 **Sing (experimental):** any microphone on your PC is the game's USB microphone. Choose it in the launcher, and
  choose which controller sings.
- 🖥️ **Sharp, native graphics:** the game is drawn by your graphics card at your screen's resolution, with smooth
  edges (antialiasing) and sharper textures.
- 🚀 **No first-time stutters:** "Compiling shaders" prepares every graphics combination the game uses for your
  graphics card before you play, in a moment, only the first time and after an update.
- 🔍 **Upscaling:** AMD FSR 1 or NVIDIA NIS, on any graphics card, with their quality and sharpness: for a 4K screen
  or a slower graphics card ([how they compare](docs/scaling.md)). They, or a lower internal resolution, can go down to
  540, 480 or 360 lines. Either the stage, the band and the crowd alone are drawn smaller, with the note highway, the
  HUD and the menus kept sharp at the screen's resolution; or the whole image is drawn smaller, the lightest for the
  graphics card.
- 🌗 **Ambient occlusion:** soft shadows in the corners, the folds and where the band touches the stage (XeGTAO, Low to
  Ultra), which the game does not have; the stage's light beams and haze keep their light. **Texture detail** sharpens
  the venue's textures.
- ⚡ **High frame rates:** 60 FPS as on the console, or 72, 75, 90, 100, 120, 144, 160, 165 or 240 FPS if your monitor
  supports it (experimental), and 300, 360, 480 or Unlimited with V-Sync off (experimental: with V-Sync on the game runs
  at your monitor's rate). The songs keep their speed and stay in sync. V-Sync is on by default (no tearing, the game
  in step with your monitor, without V-Sync's usual delay); leave it on with a G-Sync or FreeSync monitor too. Star
  Power answers every press of Back (Select) at any frame rate. *(Star Power fix by
  [Panchovix](https://github.com/Panchovix).)*
- 🪶 **Light on your PC:** the game's threads no longer spin while they wait or wake each other up thousands of times a
  second, and the renderer records the graphics card's work on a thread of its own and compiles each shader for its
  draw's textures. A song at 160 FPS on a 3440x1440 screen takes less than two cores of an i7-13700K.
- 🎵 **The music in time with the notes:** after a hitch (a loading, a stall), the music no longer falls behind the
  notes ([details](docs/song-stutters.md)).
- 🔊 **Low latency audio:** optional, in the launcher's Settings: the game takes your audio device in exclusive mode,
  and the sound comes up to about 55 ms sooner (measured on a USB audio interface).
- 🔈 **Louder when you need it:** the volume goes up to 200 % in **Settings → Audio**, for a game that sounds quiet next
  to the rest of your PC (above 100 % its loudest moments can distort). *(By [Panchovix](https://github.com/Panchovix).)*
- 🛣️ **Your note highway (optional):** in the launcher's **Mods** tab, all previewed with the game's own highway (read
  from your game files): the highway smaller or larger (80-120 %), longer so that the notes show up earlier at the same
  speed, as in Clone Hero (up to 170 %, the highway continued in its own perspective), its perspective flatter or
  steeper (with the notes at the console's speed if you want), the community's black highway, its opacity, and each of
  the note effects (the burst on a hit, Star Power's, a sustain's sparks, the open note's wave) hidden if you want. In
  **Mods → Sound**, the whammy bar's sound effect, and how much of your instrument stays when you miss a note (0-100 %;
  the console mutes it). All as on the console by default.
- 🎯 **Improved gameplay (optional):** two choices in the launcher's **Mods → Gameplay**, both off by default, as on
  the console. **Infinite front-end:** a hammer-on, pull-off or tap note fretted before it reaches the hit window counts as soon
  as it enters it (a missed note or an overstrum clears it, so you fret again). **Sustain drop leniency** (5 to
  200 ms): a long note's fret let go a moment early to reach the next note, or lifted for an instant, does not drop
  the sustain.
- 🖼️ **Custom textures:** put an image named by a texture's hash in the `textures` folder next to the game and it
  replaces that texture (with NativeXRenderer). The game can log and dump its textures by hash to find them.
- 📺 **Wide and ultrawide screens:** the stage fills 16:9, 21:9 and wider screens, while the note highway, the HUD and
  the menus keep their shape in the center.
- 👤 **Profiles:** your saves, achievements and playtime in a profile shared by all the ElGus Recomps launchers.
- 👥 **Play together:** the controller that presses a button at the title screen plays with your profile; the other
  controllers join as its guests, as on the Xbox 360.
- 🌐 **Online with your friends (experimental):** the game's online modes through Steam, without Xbox Live: invite your
  Steam friends who have the game open from the game's friends list, or from Steam
  ([how it works](docs/online-play.md)).
- 🎶 **Downloadable content:** point the launcher's DLC tab at the folder where you keep your Xbox 360 packages (the
  *Death Magnetic* album): the game reads them from there (nothing is copied, and the other ElGus Recomps launchers can
  use the same folder), and packages made for another game come turned off ([details](docs/dlc.md)).
- 🏆 **Achievements:** a notification when you unlock one, and all 50 in the launcher or with F7 in the game.
- 🌍 **Languages:** English, French, German, Italian and Spanish, in the game and in the launcher.
- 🔄 **Automatic updates** from this page.

## 🔧 Better than the original

Some problems come from the game itself and happen on an Xbox 360 too. They are fixed here, and each fix can be
turned off (the [notes](docs/README.md) say how):

- ⏱️ **Songs drifting out of sync.** On the later Xbox 360 models the music slowly falls behind the notes during a
  song, about 150 ms a minute, until you pause: the game corrects its clock for the first consoles' timer, which
  runs 0.25 % slow, and the later ones' does not. Here the game's clock runs at the right rate, and whole songs stay
  in sync ([details](docs/song-sync.md)).
- 👏 **Crowd claps out of time.** With Star Power on, the crowd claps on the beat, but the claps ignored your audio
  calibration and came late by it. They follow the calibration now, as the music does ([details](docs/crowd-claps.md)).
- 🎛️ **Screen effects you can turn off.** Bloom, depth of field, film grain, color correction, vignette and the ink
  blotches each have a switch in the launcher's **Settings → Effects** (all on by default, as on the console; with
  the color correction off, the grain is off too) ([details](docs/screen-effects.md)).

<p align="center">
  <img src="docs/images/launcher-screen-effects.png" width="70%" alt="Settings, Effects: the screen effects' switches">
</p>

## 🧭 GH Metallica Launcher

Everything is set up from **GH Metallica Launcher**, with the mouse, the keyboard or a controller:

<p align="center">
  <img src="docs/images/launcher-play.png" width="100%" alt="GH Metallica Launcher: the Play tab">
</p>

| Tab | What you find there |
|---|---|
| ▶️ **Play** | Start the game, see your settings and achievements at a glance, and a new version when there is one. |
| 🎶 **DLC** | Your DLC folder: the game reads your packages from there, nothing copied. They are grouped by the game they were made for, each with its switch. |
| 🏆 **Achievements** | All 50 achievements, the ones you have unlocked and when. |
| 🧩 **Mods** | **Highway:** previewed with the game's own highway; its scale, its length (the notes seen earlier at the same speed), perspective (the notes at the console's speed with it, if you want), style (original or dark) and opacity; the note effects, each with a switch. **Gameplay:** infinite front-end for hammer-ons, pull-offs and taps, sustain drop leniency (0-200 ms). **Sound:** the whammy's sound effect, the instrument's volume on a miss. **Tools:** the game's own debug menu, the developer's keys. |
| 🎮 **Controls** | Your guitars, controllers and keyboard: what each button or key does, and which controller plays drums (five or four lanes) or sings. The keyboard as a guitar or a drum kit (experimental). Frets that strum as you press them, on a controller or the keyboard. Xbox One guitars, and GameInput to install when it is missing. A whammy bar's and a tilt's assignment. Your microphone (experimental): device, gain and level. |
| ⚙️ **Settings** | **Display:** monitor, fullscreen or window, resolution, image format (fill a wide screen or keep 16:9), frame rate, V-Sync (on by default: no tearing, without V-Sync's usual delay; leave it on with a G-Sync or FreeSync monitor too). **Graphics:** renderer, graphics card, upscaling (AMD FSR 1, NVIDIA NIS) with its quality and the internal resolution (the 3D scene alone or the whole image), antialiasing (SMAA or FXAA), sharpness, texture sharpness, ambient occlusion, texture detail. **Effects:** the game's screen effects. **Audio:** output device, channels (Automatic, Stereo, Mono), volume (up to 200 %), mute in the background, Low latency audio. **Game:** the game's and the launcher's language, the intro videos skipped. **Online** (experimental): online play with your Steam friends. **Updates:** your version, and new ones when they come out (the betas too, if you choose); Play shows a new one. |
| 👤 **Profile** | Your picture at the top right: hours played, streaks, your week, your games and your favorite achievements. |

<p align="center">
  <img src="docs/images/launcher-mods.png" width="70%" alt="Mods: the note highway's look, previewed with the game's own highway">
</p>
<p align="center"><sub>Mods: the note highway's scale, length, perspective and look, previewed with the game's own highway.</sub></p>
<p align="center">
  <img src="docs/images/launcher-controls.png" width="49%" alt="Controls: a guitar's frets">
  <img src="docs/images/launcher-microphone.png" width="49%" alt="Controls: the microphone">
</p>
<p align="center"><sub>Controls: what each fret of your guitar does, and the microphone you sing with.</sub></p>
<p align="center">
  <img src="docs/images/launcher-display.png" width="49%" alt="Settings: Display">
  <img src="docs/images/launcher-graphics.png" width="49%" alt="Settings: Graphics">
</p>
<p align="center"><sub>Settings: Display (your screen, window or fullscreen, the image format, the frame rate, V-Sync) and Graphics (the renderer, the graphics card, upscaling, antialiasing).</sub></p>
<p align="center">
  <img src="docs/images/launcher-achievements.png" width="49%" alt="Achievements">
  <img src="docs/images/launcher-dlc.png" width="49%" alt="DLC: your DLC folder and its packages">
</p>
<p align="center"><sub>The 50 achievements, and your DLC folder.</sub></p>

Your choices are saved as soon as you make them. When you quit the game, the launcher comes back.

**Tips:**
- 🎤 **To sing:** in **Controls → Microphone**, choose your microphone and sing as loud as in a song: the level bar
  should reach the yellow without touching the red (change **Gain** if not). Then choose the singer's controller and
  set its **Instrument** to **Vocals**. Headphones help: with speakers, the microphone hears the song too.
- 🚪 On the title screen or in the main menu, press **B** (the red fret) to quit the game.
- 🎮 **Steam Big Picture:** add `GH Metallica Launcher.exe` as a non-Steam game and play from your couch.
- 🛡️ **"Windows protected your PC":** the programs are not signed by a company, so Windows may warn you the first
  time. Click **More info**, then **Run anyway**.

## 🐞 Reporting a problem

Something looks wrong, sounds wrong, or crashes? Tell us on [Discord](https://discord.gg/XQtM5TmNs8) or open an
[issue](https://github.com/ElGuslml/GHMetalRecomp/issues), with:
- where in the game it happened, and a screenshot if you can;
- the latest files in the `logs` folder next to the game: `ghmetallica_NNN.log`, and if the launcher misbehaved,
  `launcher_NNN.log` (with its `.dmp` file if there is one).

If something looks wrong, try the other renderer: in the launcher, **Graphics → Xenos** (it emulates the Xbox 360's
graphics instead), and tell us whether it happens there too.

### Known issues

- 🌐 The leaderboards and GHTunes needed Activision's servers, which are gone.
- 🥁 Drums have not been tested in a song yet: guitar, bass and vocals are known to work.
- 🎤 Singing is experimental (tested with one microphone): if the pitch line jumps around, lower the microphone's
  **Gain** in the launcher; if the game does not hear you, raise it. While a microphone is chosen, Windows shows that
  the game is using it.
- ⌨️ Playing with the keyboard is experimental.
- 🖼️ Custom textures, ambient occlusion, texture detail and upscaling need NativeXRenderer (the default renderer); with
  Xenos the game draws its own.
- 🎛️ With the color correction off, NativeXRenderer's antialiasing (SMAA or FXAA) does not apply; the ambient
  occlusion and upscaling still do.
- 🛣️ With two to four players, a perspective other than 100 % and the notes at the console's speed on, the notes come
  a few percent faster than on the console.
- 🔊 Some USB audio interfaces add delay in Windows' shared audio mode (a Focusrite Scarlett about 20 ms more than
  a motherboard's audio): calibrate the audio in the game's options.
- 📺 A frame rate that is not a whole fraction of your monitor's refresh rate (90 FPS on a 144 Hz monitor, for
  example) looks uneven with V-Sync, unless your monitor has G-Sync or FreeSync.
- ⚡ Above 60 FPS is experimental: something may still run too fast. Above 240 FPS more so.
- 📺 In an ultrawide window, the second controller's "not signed in" screen shows a colored band at its right edge.
- ✨ With the Xenos renderer, or if you skip "Compiling shaders", the first time an effect appears it may show up a
  moment late.

## ❤️ Support

If you enjoy rocking out with Metallica on your PC, you can support the work on [Ko-fi](https://ko-fi.com/elguslml) ☕.
For news about the next updates, follow [@ElGuslml on X](https://x.com/ElGuslml) and join the
[Discord](https://discord.gg/XQtM5TmNs8). And if you'd like more Xbox 360 classics running natively, the other
recompiled games are at [ElGus Recomps](https://github.com/ElGuslml/ElGusRecomps).

## 🛠️ For developers

GHMetalRecomp is a *static recompilation*: the game's original Xbox 360 code is translated to C++ and compiled for
Windows, on top of the [ReXGlue SDK](https://github.com/rexglue/rexglue-sdk). It is drawn by
[NativeXRenderer](https://github.com/ElGuslml/NativeXRenderer), a renderer that draws the game's graphics calls
natively on Vulkan.

- [Building and developing](docs/development.md): requirements, building from source, configuration, how the SDK is
  modified.
- [`docs/`](docs/README.md): a short note on each problem found and how it was solved.

## 🚧 In the works

New features on the way:
- 🥁 **MIDI drum kits:** play the drums on an electronic drum kit connected to your PC.
- 💿 **Guitar Hero: World Tour DLC:** import your World Tour songs and play them here.
- 🎵 **Custom songs:** play songs made by the community.
- 🐧 **Linux and Steam Deck:** a port to play there too.
- ✨ **And more...**

Follow along on [Discord](https://discord.gg/XQtM5TmNs8) and on [X](https://x.com/ElGuslml).

## 🤖 A note about AI

This project is developed with the help of AI ([Claude](https://claude.ai), by Anthropic). I know it's a touchy
subject for many people, so I want to be open about it and explain how the work is done:

- 🎮 **The game is still the original game.** Its code is translated by the ReXGlue recompiler, not written by an
  AI, so it plays as it did on the Xbox 360: the same songs, the same charts, the same scoring.
- 🧪 **Every change is tested by hand.** I play each fix and improvement myself, with an Xbox 360 guitar, before it
  is released, and check it against how the game behaves on the console: the notes in time with the music, its
  graphics, its sound and how it feels to play.
- ⚡ **Performance is measured, not guessed.** CPU use, frame times, GPU time and the sync between the notes and the
  music are measured on real hardware before and after each change, so that the game runs smoothly and doesn't
  waste your computer's resources.
- 🙌 **Claude helps with the research and the code;** the decisions, the testing and the care for the game are mine.

If something doesn't run as well as it should, it's a bug like any other: tell us on
[Discord](https://discord.gg/XQtM5TmNs8) or open an [issue](https://github.com/ElGuslml/GHMetalRecomp/issues), and
it will get fixed. Thanks for giving this game a try! 💜

## 🙏 Credits

- [ReXGlue SDK](https://github.com/rexglue/rexglue-sdk), whose runtime is derived from [Xenia](https://xenia.jp).
- [GHWoRRecomp](https://github.com/ElGuslml/GHWoRRecomp), whose Mods tab and fixes this game shares.
- [extract-xiso](https://github.com/XboxDev/extract-xiso), for extracting game files.
- [Panchovix](https://github.com/Panchovix), who contributed:
  - Star Power answering every press above 60 FPS;
  - the volume up to 200 %;
  - work on NativeXRenderer's speed (a one-pass present, per-pass GPU timings).
- [LuisText](https://github.com/LuisText), for contributions that made the game run faster.
- Developed by Gustavo Garcia with the help of Claude (Anthropic): see [the note about AI](#-a-note-about-ai).

## 📜 License

MIT for this project's own code (see [`LICENSE`](LICENSE)). The ReXGlue SDK and the other components keep their
own licenses (see [`THIRD_PARTY_NOTICES.md`](THIRD_PARTY_NOTICES.md)). Guitar Hero: Metallica, its code and its
assets belong to their respective owners.
