// This game's profile: everything the launcher knows about the game it belongs to. The launcher's code is the same for
// every game (the RecompLauncher submodule, recomp_launcher\, with game_types.h for the types below); game.h, game.cpp
// (the game's own texts) and palette.h (its colors) are each game's, with the art (launcher\art), the icon
// (res\icon.ico), the resource script (res\launcher.rc) and the version (res\version.h). The names and the options the
// game executable shares are src/project.h's.

#pragma once

#include <array>
#include <cstdint>
#include <vector>

#include "game_types.h"
#include "project.h"
#include "version.h"

namespace launcher::game {

// --- Names ---

// The game, as the texts name it ("the .iso file of %s").
inline constexpr const char* kName = GAME_TITLE;
// The recompiled executable and the launcher, side by side; the launcher's name is its window's title.
inline constexpr const char* kRecompExecutable = GAME_EXE;
inline constexpr const char* kLauncherExecutable = GAME_LAUNCHER ".exe";
inline constexpr const char* kLauncherName = GAME_LAUNCHER;
// The game's settings next to it: its base file (src/startup.cpp writes the defaults) and what the launcher saves.
inline constexpr const char* kConfigFile = GAME_CONFIG;
inline constexpr const char* kOptionsFile = GAME_OPTIONS;
// The game's user data when its folder cannot be written: Documents\<this> (the SDK's default, the app's name).
inline constexpr const char* kDocumentsFolder = "ghmetallica";
// res\version.h.
inline constexpr const char* kVersion = RECOMP_VERSION_STR;

// --- The look ---

// The title the Play page shows over the art: a small line above, the name below.
inline constexpr const char* kArtKicker = "GUITAR HERO";
inline constexpr const char* kArtTitle = "Metallica";
// The name's size in dp (launcher 3.18's mockup: 120; game_types.h's default is 96).
inline constexpr float kArtTitleSize = 120.0f;
// The mark in the header's logo while the game's icon is unknown: an icon's SVG paths in a 24-unit box, stroked as the
// launcher's icons are (ui.cpp). A guitar pick with a lightning bolt (the mockup's, local_docs/launcher_design).
inline constexpr const char* kBrandIcon =
    "<path d='M12 21c-4-4-8-9-8-13 0-3 4-5 8-5s8 2 8 5c0 4-4 9-8 13z'/><path d='M13 6l-3 5h4l-3 5'/>";
// The header's name beside the logo, on two lines (in capitals).
inline constexpr const char* kBrandTitle = "Guitar Hero";
inline constexpr const char* kBrandSubtitle = "Metallica";
// Where the art under the pages (launcher\art\background.svg, 1280 x 760) is cropped in a window of another shape: the
// point kept in view, as fractions of its width and height. The pile of skulls, at the bottom right.
inline constexpr float kArtFocusX = 0.8f;
inline constexpr float kArtFocusY = 1.0f;
// The art's corner under the pages other than Play (launcher 3.18, game_types.h's defaults): the pile of skulls and its
// bones, without the lightning bolts above it, its top peeking over the footer (Gustavo's 2026-11-11 mockup).
inline constexpr ArtPart kArtCorner{480.0f, 330.0f, 1280.0f, 760.0f};
inline constexpr float kArtCornerRise = 145.0f;
// The logo's mark on a disc instead of a rounded square.
inline constexpr bool kBrandRound = false;
// The titles in capitals, as the mockup draws them (the game's own texts that the launcher shows as titles).
inline constexpr bool kUppercaseTitles = true;

// --- The disc ---

// The disc's executable, at its root and in assets\ once extracted; extracted last, so that its presence marks a
// complete installation.
inline constexpr const char* kDiscExecutable = GAME_XEX;
// The disc this build was recompiled from (src/startup.cpp checks the same CRC at the game's start).
inline constexpr uint32_t kTitleId = 0x41560830;
inline constexpr uint32_t kExecutableCrc32 = 0xA7C93B87;
inline constexpr const char* kRegion = "USA";
// The game's files on that disc (1470 files): the space the first run asks for before an ISO is chosen.
inline constexpr uint64_t kInstalledBytes = 7220319995;
// The game's frame: the Xenos path's scales and NativeXRenderer's internal resolutions are multiples of it.
inline constexpr int kFrameWidth = GAME_FRAME_WIDTH;
inline constexpr int kFrameHeight = GAME_FRAME_HEIGHT;

// --- Updates ---

// This project's releases (updater.cpp): GitHub's API for them, newest first, and their page. Empty: the launcher
// does not look for updates, and its Updates page only shows the version. Set from the first release on, while the
// repository is still private (the check fails until it is public, and the releases made then are found).
inline constexpr const char* kReleasesApi = "https://api.github.com/repos/ElGuslml/GHMetalRecomp/releases?per_page=20";
inline constexpr const char* kReleasesPage = "https://github.com/ElGuslml/GHMetalRecomp/releases";

// --- The game's own options (a cvar each; empty: the game has no such option, and the launcher no row) ---

// NativeXRenderer draws this game (src/native_x_renderer_ghmetallica.cpp): the Graphics page's renderer cards, its
// internal resolution, antialiasing and image format. False: the game is drawn by Xenos only, and the launcher says
// nothing of NativeXRenderer.
inline constexpr bool kHasNativeXRenderer = GAME_HAS_NATIVE_X_RENDERER;
// The renderer chosen until the player picks one (an options file without native_x_renderer): NativeXRenderer, as in
// Kameo, since Gustavo's play at 3440x1440 up to 160 FPS went through it (the first release, 0.1.0).
inline constexpr bool kNativeXRendererDefault = true;
// The upscaling row's AMD FSR 3.1 and NVIDIA DLSS (NativeXRenderer's D47-D49, D116: the main 3D view rebuilt from
// several frames). This game marks no views: NativeXRenderer finds the view from its draws, up to the profile's upscale
// point (D118-D121, src/native_x_renderer_ghmetallica.cpp); the note highway and the HUD are drawn after it.
// The views are found (kHasDlaa), so the rows that need them work: the 3D scene drawn below the screen's resolution,
// ambient occlusion and texture detail. FSR 3.1 and DLSS themselves are not offered (kOffersTemporalUpscalers, launcher
// 3.x; Gustavo for 0.3.0, 2026-11-04: the stage ghosts at the camera's cuts, no reset there yet): the upscaling row
// offers AMD FSR 1 and NVIDIA NIS, and FSR 3.1 or DLSS set by hand in the options file stays as it is.
inline constexpr bool kHasDlaa = true;
inline constexpr bool kOffersTemporalUpscalers = false;
// Resolutions below the game's 720 lines (RecompLauncher 3.27, NativeXRenderer's D174 and D175), for weaker graphics
// cards: the internal resolution also offers 540, 480 and 360 lines, FSR 1's and NIS's Quality goes below 720 too, and
// "Lower resolution for" chooses the 3D scene only (the stage and the band, enlarged at the profile's upscale point
// before the screen effects; the note highway and the HUD at the screen's resolution) or the whole image.
inline constexpr bool kLowResolutions = true;
// Settings > Graphics' Ambient occlusion and Texture detail rows (RecompLauncher 3.31; NativeXRenderer's
// native_x_renderer_ao and native_x_renderer_texture_lod_bias, found from the game's views at its upscale point): XeGTAO
// on the stage, the band and the crowd (this game has no ambient occlusion of its own), its radius from the profile
// (src/native_x_renderer_ghmetallica.cpp); the 3D view's textures half a mip level or a whole one sharper. The note
// highway and the HUD, drawn after the upscale point, are left as they are.
inline constexpr bool kAmbientOcclusion = kHasNativeXRenderer && true;
inline constexpr bool kTextureDetail = kHasNativeXRenderer && true;

// The Graphics page's shadow quality row: NativeXRenderer draws the game's shadow maps at a scale of their own
// (native_x_renderer_shadow_scale, its D92): at least twice or four times the game's resolution. Only where it
// finds them: the depth passes with no color target that are not of the game's output size.
// Turned on once the log shows NativeXRenderer finding the game's shadow maps ("shadow map: ...") with
// native_x_renderer_shadow_scale = 4, and their image is right.
inline constexpr bool kShadowQuality = kHasNativeXRenderer && false;

// The Graphics page's frame rate row: kFrameRateCvar's choices (game_types.h's FrameRate) and the value without the
// key. Here src/framerate.cpp's ghmetallica_frame_rate, the frame rate itself: 60 as on the console, above it the emulated
// vblank's rate (src/options.cpp), which the game follows at its own speed.
inline constexpr const char* kFrameRateCvar = GAME_FRAME_RATE_CVAR;
inline constexpr bool kFrameRateIsBool = false;
// Between 60 and 120 (GH Warriors of Rock's performance plan, Phase 2): 72, 75, 90 and 100, for a PC that cannot hold
// 120 and a monitor they fit. Above 240 (RecompLauncher 3.31, V-Sync off; with V-Sync on a rate above the display's
// runs at the display's, src/options.cpp): 300, 360, 480 and Unlimited (1000 Hz, the SDK's ceiling), experimental.
inline constexpr std::array<FrameRate, 14> kFrameRates{{{60, 60},
                                                        {72, 72},
                                                        {75, 75},
                                                        {90, 90},
                                                        {100, 100},
                                                        {120, 120},
                                                        {144, 144},
                                                        {160, 160},
                                                        {165, 165},
                                                        {240, 240},
                                                        {300, 300},
                                                        {360, 360},
                                                        {480, 480},
                                                        {1000, 0}}};
inline constexpr int kFrameRateDefault = 60;

// The Xenos path's MSAA turned off (src/msaa.cpp): the Graphics page's antialiasing row with Xenos, the game's own
// antialiasing (its label, "2× MSAA") or none.
inline constexpr const char* kNoMsaaCvar = "";
inline constexpr const char* kMsaaLabel = "";

// The game's cameras widened for a screen wider than 16:9 (src/widescreen.cpp), set with the Video page's image
// format; the Xenos path then stretches its image over the screen (present_letterbox = false). Empty: the format
// applies to NativeXRenderer only.
inline constexpr const char* kUltrawideCvar = GAME_ULTRAWIDE_CVAR;

// The languages the game has (game_types.h's Language): the Game page's language row, in this order. Empty: the game
// asks in its own menu, and the launcher has no row.
// The disc's text packs (DATA/COMPRESSED/PAK/qs_*.pak.xen): English and French, German, Italian, Spanish (Spain's);
// the game picks one from XGetLanguage at start (checked: Spanish's main menu, German's title screen).
inline constexpr std::array<Language, 5> kLanguages{{
    {3, "Deutsch", nullptr, nullptr},
    {1, "English", nullptr, nullptr},
    {5, "Español", nullptr, nullptr},
    {4, "Français", nullptr, nullptr},
    {6, "Italiano", nullptr, nullptr},
}};

// Switches of the game's own (src/), each a boolean cvar with a row in the Settings tab (game_types.h's Toggle); their
// titles, hints and help are game.cpp's (GameTexts::toggles and toggle_help, in this order). Their places are launcher
// 3.28's and the Mods tab's (3.30-3.38), as GH Warriors of Rock's:
// - Effects: the screen effects (src/screen_fx.cpp, docs/screen-effects.md), all on as on the console: the grain only
//   with the color correction (without that pass the grain is far stronger, Gustavo's rule).
// - Game > Starting the game: the boot's videos skipped (src/intro.cpp, docs/intro.md), off as on the console.
// - Mods > Tools: the game's debug menu (src/debug_menu.cpp, docs/debug-menu.md), before the launcher's Debug keys.
// - Mods > Sound: the whammy bar's bend of a held sustain and the track lowered on a miss, on as on the console
//   (src/mods.cpp; the miss's volume under it, kChoices).
// - Mods > Highway: the notes at the console's speed whatever the perspective (under the perspective's row, locked at
//   100 %); Note effects, the flames and sparks on the strike line, each on as on the console (src/note_effects.cpp).
// - Mods > Gameplay: the infinite front-end, off as on the console (src/gameplay.cpp).
inline constexpr std::array<Toggle, 16> kToggles{{
    {"ghmetallica_fx_bloom", true, ToggleGroup::kScreenEffects},
    {"ghmetallica_fx_depth_of_field", true, ToggleGroup::kScreenEffects},
    {"ghmetallica_fx_color", true, ToggleGroup::kScreenEffects},
    {"ghmetallica_fx_grain", true, ToggleGroup::kScreenEffects, "ghmetallica_fx_color"},
    {"ghmetallica_fx_vignette", true, ToggleGroup::kScreenEffects},
    {"ghmetallica_fx_ink", true, ToggleGroup::kScreenEffects},
    {"ghmetallica_skip_intro", false, ToggleGroup::kStart},
    {"ghmetallica_debug_menu", false, ToggleGroup::kModsTools},
    {"ghmetallica_whammy_sound", true, ToggleGroup::kModsSound},
    {"ghmetallica_miss_lower", true, ToggleGroup::kModsSound},
    {"ghmetallica_highway_keep_speed", false, ToggleGroup::kModsHighway, "ghmetallica_highway_perspective"},
    {"ghmetallica_fx_hit_burst", true, ToggleGroup::kModsNoteEffects},
    {"ghmetallica_fx_star_power_burst", true, ToggleGroup::kModsNoteEffects},
    {"ghmetallica_fx_sustain", true, ToggleGroup::kModsNoteEffects},
    {"ghmetallica_fx_open_note", true, ToggleGroup::kModsNoteEffects},
    {"ghmetallica_infinite_front_end", false, ToggleGroup::kModsGameplay},
}};

// Rows of the game's own with several values (game_types.h's Choice, launcher 3.29): Mods > Highway, the note
// highway's size with one player (80-120 % by 5), its length in time (the console's highway continued in its own
// perspective, the notes seen earlier at the same speed: 100, 125, 150, 170 %), its perspective (25-150 % of the
// console's compression by 25) and its look (the original or the community's black highway; its opacity), each a change
// of the game's script data when it starts (src/mods.cpp, docs/mods.md). Mods > Sound: how much of the player's
// instrument track stays on a miss (0 = muted as on the console). Mods > Gameplay: Clone Hero's sustain drop leniency,
// 0 (as on the console) to 200 ms by 5 (src/gameplay.cpp). Their titles, hints, help and values' names are game.cpp's
// (GameTexts::choices, choice_help, choice_values).
inline constexpr const char* kHighwayScales[] = {"80", "85", "90", "95", "100", "105", "110", "115", "120"};
inline constexpr const char* kHighwayLengths[] = {"100", "125", "150", "170"};
inline constexpr const char* kHighwayPerspectives[] = {"25", "50", "75", "100", "125", "150"};
inline constexpr const char* kHighwayStyles[] = {"original", "dark"};
inline constexpr const char* kHighwayOpacities[] = {"100", "90", "80", "70", "60", "50", "40", "30"};
inline constexpr const char* kMissVolumes[] = {"0", "10", "20", "30", "40", "50", "60", "70", "80", "90", "100"};
inline constexpr const char* kSustainLeniencies[] = {
    "0",   "5",   "10",  "15",  "20",  "25",  "30",  "35",  "40",  "45",  "50",  "55",  "60",  "65",
    "70",  "75",  "80",  "85",  "90",  "95",  "100", "105", "110", "115", "120", "125", "130", "135",
    "140", "145", "150", "155", "160", "165", "170", "175", "180", "185", "190", "195", "200"};
inline constexpr std::array<Choice, 7> kChoices{{
    {"ghmetallica_highway_scale", kHighwayScales, "100", ToggleGroup::kModsHighway, " %"},
    {"ghmetallica_highway_length", kHighwayLengths, "100", ToggleGroup::kModsHighway, " %"},
    {"ghmetallica_highway_perspective", kHighwayPerspectives, "100", ToggleGroup::kModsHighway, " %"},
    {"ghmetallica_highway_style", kHighwayStyles, "original", ToggleGroup::kModsHighwayLook, "", true},
    {"ghmetallica_highway_opacity", kHighwayOpacities, "100", ToggleGroup::kModsHighwayLook, " %"},
    {"ghmetallica_miss_volume", kMissVolumes, "0", ToggleGroup::kModsSound, " %", false, "ghmetallica_miss_lower"},
    {"ghmetallica_sustain_leniency_ms", kSustainLeniencies, "0", ToggleGroup::kModsGameplay, " ms"},
}};

// The Mods tab's Highway preview (launcher 3.30), without the player's pictures (launcher 3.39: the gallery's cvars
// null; Gustavo, 2026-11-27): the installed game's own textures, animated with the shape and look rows above. The gems'
// parts are in data/compressed/ZONES/z_in_game.pak.xen's pak\highway\basic_gems\basic_gems.tex (GH Warriors of Rock's
// dictionary key), the string in the same pak's z_in_game.tex, and the highway, one per character, in its own pak:
// data/compressed/PAK/highway_<name>.pak.xen; the preview shows the skull logo's (skulllogo_1_highway.tex). This game's
// notes are a cup (NB_Cup1: its glow tinted by the lane, its chrome ring) with a chrome cap inside (nb_cap1_base_01,
// drawn at 0.6 of the gem); the strike line's rings are GH Warriors of Rock's button_grey_Collar01.
inline constexpr bool kHighwayPreview = true;
inline constexpr HighwayGallery kHighwayGallery{
    nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr,
    "ghmetallica_highway_scale", "ghmetallica_highway_length", "ghmetallica_highway_perspective",
    "ghmetallica_highway_opacity", "ghmetallica_highway_style", "dark", "ghmetallica_highway_keep_speed",
};
inline constexpr HighwayAssets kHighwayAssets{
    L"data/compressed/ZONES/z_in_game.pak.xen",
    0xF3FB8221,  // pak\highway\basic_gems\basic_gems.tex
    0xABD315A3,  // skulllogo_1_highway's texture (in highway_pak)
    0x7F2DACD6,  // sidebar01
    0x2ED9AC77,  // the string (in z_in_game.tex)
    0x12871CA5,  // FretBar_Med01_DNC
    0x452CB6D1,  // button_grey_Collar01 (the strike line's rings)
    0x7BA886B7,  // NB_Cup1_Ring_01 (the cup's chrome ring)
    0xF09A29E8,  // NB_Cup1_Base_GLOW_02 (the cup, tinted by the lane)
    0x173D5AFF,  // nb_cap1_base_01 (the chrome cap)
    0xF03CA939,  // WhammyBAR_Grey_Cthru (a sustain)
    // guitar_tweaks.qb's highway_guitar1 (src/mods.cpp): GH Warriors of Rock's.
    655.0f, 350.0f, 160.0f, 512.0f, 1.00108, 1.00125, 1024, 1.5f, 50.0f, 1.5f,
    L"data/compressed/PAK/highway_skulllogo.pak.xen",
    0x29765306,  // models/guitarists/skulllogo_1_highway.tex
    nullptr,
    nullptr,
    0.6f,
};

// --- Downloadable content ---

// The DLC page (page_dlc.cpp, dlc.h; docs/dlc.md): the player's DLC folder, its packages read by the game where they
// are (SDK change 80, content_packages.txt); packages extracted by launchers before 3.16 still read. Checked with Guitar
// Hero III's "Death Magnetic" album (title 415607F7), whose 10 songs the game lists in Quickplay.
inline constexpr bool kHasDlcPage = true;
inline constexpr DlcMode kDlcMode = DlcMode::kFolder;

// Which installed packages the game reads (docs/dlc.md, local_docs/32): its DLC script (5A4B6A0C) looks for one file,
// adl1.pak, Death Magnetic's manifest, in every content folder; a package without it is passed by (World Tour's
// adl2, Guitar Hero 5's bmanifest_*). Nothing resolves folders here, so such a package does no harm: only nothing.
inline constexpr const char* kDlcFiles[] = {"adl1.pak.xen"};
inline constexpr DlcRule kDlcRule{.files = kDlcFiles, .foreign = DlcForeign::kUnused};

// NativeXRenderer's pipeline list (its D129, pipelines.h): Play first runs the game's --native_x_renderer_prepare_pipelines
// ("Compiling shaders") when the executable, the list (<TITLEID>.pipelines.list beside it) or the graphics driver
// changed since the last time. On when the game's NativeXRenderer profile names its shader files.
inline constexpr bool kHasPipelineList = true;

// --- The keyboard ---

// The Keyboard page's defaults where they are not the SDK's (its "Reset to defaults", and a control the files do not
// set): keybind_* cvars and their keys, as src/startup.cpp writes them for the game. The keyboard as a guitar
// (Gustavo's frets): D, F, J, K, L; the arrows strum; Space or Backspace Star Power; the sticks' other keys off, as
// W A S D, F and K would move them with the frets. Empty: the SDK's (game_types.h's KeyDefault).
inline constexpr std::array<KeyDefault, 19> kKeyboardDefaults{{
    {"keybind_a", "D"},
    {"keybind_b", "F"},
    {"keybind_y", "J"},
    {"keybind_x", "K"},
    {"keybind_left_shoulder", "L"},
    {"keybind_dpad_up", "Up"},
    {"keybind_dpad_down", "Down"},
    {"keybind_back", "Space,Backspace"},
    {"keybind_start", "Return,X"},
    {"keybind_rstick_right", "Right"},
    {"keybind_rstick_up", ""},
    {"keybind_rstick_down", ""},
    {"keybind_rstick_left", ""},
    {"keybind_rstick_press", ""},
    {"keybind_lstick_up", ""},
    {"keybind_lstick_down", ""},
    {"keybind_lstick_left", ""},
    {"keybind_lstick_right", ""},
    {"keybind_lstick_press", ""},
}};
// The keyboard playing drums (kHasDrums): its keys apart from the guitar's, in the highway's order. Five lanes, a
// Guitar Hero kit (pads on B, Y, X and A, the orange cymbal on RB, the kick pedal on LB): D red, F yellow, J blue,
// K orange, L green, Space the kick; four lanes, a Rock Band kit (no orange): K green. Backspace is Star Power (Space
// is the kick); the right stick's arrow off (a Guitar Hero kit's sticks carry its pads' velocity). The others are the
// guitar's (kKeyboardDefaults), as the menus' keys.
inline constexpr std::array<KeyDefault, 8> kDrumKeyboardDefaults{{
    {"keybind_b", "D"},
    {"keybind_y", "F"},
    {"keybind_x", "J"},
    {"keybind_right_shoulder", "K"},
    {"keybind_a", "L"},
    {"keybind_left_shoulder", "Space"},
    {"keybind_back", "Backspace"},
    {"keybind_rstick_right", ""},
}};
inline constexpr std::array<KeyDefault, 8> kDrumKeyboardDefaultsFourLanes{{
    {"keybind_b", "D"},
    {"keybind_y", "F"},
    {"keybind_x", "J"},
    {"keybind_right_shoulder", ""},
    {"keybind_a", "K"},
    {"keybind_left_shoulder", "Space"},
    {"keybind_back", "Backspace"},
    {"keybind_rstick_right", ""},
}};
// The Keyboard page's switch that makes the keyboard's frets strum as they are pressed (the SDK's mnk_tap_target with
// src/startup.cpp's mnk_tap_sources, the frets): the control it presses when on, the D-pad (strumming); "": no switch.
// The same on each controller's page for the controllers playing guitar (gamepad_tap_target, gamepad_tap_sources).
// Its title and hint are game.cpp's (GameTexts::keyboard_tap_title, keyboard_tap_hint).
inline constexpr const char* kKeyboardTapTarget = "dpad_down";
// The whammy bar's row on each controller playing guitar (page_controls.cpp): how far the game reads the bar, and its
// calibration (the SDK's gamepad_whammy_calibration, recomp change 60: the axis it is on, at rest and all the way).
inline constexpr bool kHasWhammy = true;

// --- Singing ---

// The Controls tab's microphone and each controller's part (page_controls.cpp): a recording device of the PC as each of
// the game's two USB microphones (the SDK's usb_microphone_1 and _2, recomp change 55), and a controller playing the
// game's instrument (gamepad_subtype's guitar, src/startup.cpp) or singing (a plain gamepad, XInput subtype 1, which the
// game gives the vocals; the SDK's gamepad_device_subtypes, change 56). Real guitars and drum kits keep their own.
// Their names are GameTexts::part_instrument and part_vocals.
inline constexpr bool kHasMicrophones = true;

// --- Drums ---

// A controller or the keyboard playing drums (launcher 3.19.1, the Instrument row): the SDK's gamepad_device_subtypes
// gives it XInput's drum kit subtype, 8. The game plays a kit as a Rock Band kit on its own four-lane highway unless it
// holds L3 at its first read (a Guitar Hero kit's sign); src/drums.cpp makes every kit five lanes unless its capability
// flags have bit 0 (sub_8239D688 / sub_8239D890, the SDK's change 87: "8:1"), so the Drum kit row chooses. A real drum
// kit gets the row too.
inline constexpr bool kHasDrums = true;
// The microphone's gain (usb_microphone_1_gain) until the player changes it, and the Microphone's Reset: src/startup.cpp's.
inline constexpr int kMicrophoneGainDefault = -12;

// --- Online ---

// Settings > Online (launcher 3.20): online play between friends (the SDK's online_play, its changes 89-97): one
// player hosts, the others join by address and port, or through Steam (rexsteam.exe, experimental).
inline constexpr bool kHasOnline = true;

// --- The controls in the game's words ---

// The game's functions (game_types.h's GameControl) in groups, in the launcher's language (game.cpp); empty: the pages show the Xbox 360 controls
// (texts.cpp). The Keyboard page lists after them, under "Other controls", the ones no function is on.
const std::vector<GameControlGroup>& GameControlsFor(uint32_t language);
// The same for a controller or the keyboard playing drums (kHasDrums), five or four lanes.
const std::vector<GameControlGroup>& GameDrumControlsFor(uint32_t language, bool four_lanes);

// --- Texts of the game's own (game.cpp) ---

struct GameTexts {
  // The first run's welcome, in the game's spirit; null: the launcher's own (texts.cpp).
  const char* welcome_title;
  const char* welcome_text;
  // kToggles' rows: a title and a hint each.
  std::array<const char*, kToggles.size() * 2> toggles;
  // kToggles' help, the Settings tab's panel for the row in focus; null: the hint.
  std::array<const char*, kToggles.size()> toggle_help{};
  // kChoices' rows (launcher 3.29): a title and a hint each, their help (null: the hint) and their values' names (null
  // or missing: the value and the row's suffix).
  std::array<const char*, kChoices.size() * 2> choices{};
  std::array<const char*, kChoices.size()> choice_help{};
  std::array<std::array<const char*, 2>, kChoices.size()> choice_values{};
  // The first run's last screen (the game installed), in the game's spirit; null: the launcher's own.
  const char* done_title = nullptr;
  const char* done_text = nullptr;
  // The DLC page: where the game shows what was installed; null: nothing said.
  const char* dlc_where = nullptr;
  // The first run's extraction screen (while it runs), in the game's spirit; null: the launcher's own.
  const char* extracting_title = nullptr;
  const char* extracting_text = nullptr;
  // The Controls tab's keyboard switch for kKeyboardTapTarget, and its tip in the help.
  const char* keyboard_tap_title = nullptr;
  const char* keyboard_tap_hint = nullptr;
  // kHasMicrophones: a controller's two parts, the game's instrument and the singer's; null: the launcher's words.
  const char* part_instrument = nullptr;
  const char* part_vocals = nullptr;
};
// In the language of the launcher's texts (an XLanguage); missing ones fall back to English.
const GameTexts& GameTextsFor(uint32_t language);

}  // namespace launcher::game
