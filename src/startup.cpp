// ghmetallica - startup (see startup.h).

#include "startup.h"

#include <rex/cvar.h>
#include <rex/filesystem.h>
#include <rex/logging.h>
#include <rex/system/flags.h>

#include <algorithm>
#include <cwctype>
#include <array>
#include <cstdint>
#include <fstream>
#include <iterator>
#include <optional>
#include <sstream>
#include <string>
#include <vector>

#ifdef _WIN32
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#endif

#include "profile_store.h"
#include "project.h"

namespace ghmetallica {
namespace {

// Whether `folder` is inside the repository the build was made from (the parent of its assets\ folder): a
// development build run from out\build\. A copy anywhere else (a release package, an installation) is not, even
// on the machine that built it.
bool InsideRepository(const std::filesystem::path& folder, const std::filesystem::path& repository_assets) {
  std::error_code ec;
  auto normal = [&ec](const std::filesystem::path& p) {
    std::wstring s = std::filesystem::weakly_canonical(p, ec).generic_wstring();
    std::transform(s.begin(), s.end(), s.begin(), [](wchar_t c) { return wchar_t(std::towlower(c)); });
    if (!s.empty() && s.back() != L'/') s += L'/';
    return s;
  };
  std::wstring root = normal(repository_assets.parent_path());
  std::wstring inside = normal(folder);
  return root.size() > 1 && inside.compare(0, root.size(), root) == 0;
}

// CRC32 of the default.xex this code was recompiled from (10,366,976 bytes, title ID 41560830, version 0.0.0.1,
// media ID 2E0C8E5F).
constexpr uint32_t kGameExecutableCrc32 = 0xA7C93B87;

// The GPU settings KameoRecomp, GRAWRecomp and POTCAWERecomp share, none shown to be needed by this game yet:
// when something draws wrong, try the SDK default of each one from the command line first. Each comment says what
// the setting does and what the other value gives back.
constexpr const char kDefaultConfig[] =
    R"(# GHMetallicaRecomp.exe runtime configuration, loaded at startup. The game recreates this file with these
# defaults if it is missing, and adds the settings an existing file lacks. GH Metallica Launcher saves its choices to
# ghmetallica_options.toml, which is loaded after this file; command line options (--name=value) win over both.
log_level = "info"
# Do not wait at the end of the frame for new D3D12 pipelines (a stutter the first time an effect
# appears): the object appears a few frames later. false = wait.
gpu_async_pipelines_no_frame_wait = true
# Translate the shaders' control flow with if blocks instead of a switch. In POTCAWERecomp the
# switch (the SDK's default) made the pixel shader body re-execute under GPU load and lit objects
# turned into flat saturated colors. true = the SDK default.
dxbc_switch = false
# Clears drawn through a surface with another MSAA mode or pitch than the scene: without these
# settings the SDK copies the render target into that alias and back around each clear. Run the
# vertex shader of unclipped draws on the CPU to know how much EDRAM they use (the Xenia default;
# the SDK default is false)...
execute_unclipped_draw_vs_on_cpu = true
# ...and skip the copy into a render target when the draw replaces every sample of it.
render_target_skip_transfers_on_overwrite = true
# Write constant full-coverage draws (clears) straight into the render targets that hold that
# memory. Off: in KameoRecomp it removed all the geometry from a cinematic (a bug not found yet).
render_target_draw_clears = false
# Keep the GPU copies of memory the CPU uploaded valid across frames. With the SDK default (true)
# every page uploaded by the CPU is re-uploaded the next frame even if it did not change. false is
# the original Xenia behavior (true is a hack for one game).
clear_memory_page_state = false
# Anisotropic filtering for textures with mipmaps, sharper at oblique angles: 5 = 16x, 4 = 8x,
# 3 = 4x (the SDK default), 2 = 2x, 0 = off, -1 = only what the game asks. GH Metallica Launcher's
# "Anisotropic filtering" row sets it.
anisotropic_override = 5
# The game's audio callback is called as soon as the sound device frees a frame (0, the SDK default). 3000
# spaced the calls at least 3 ms apart for FMOD's own mixing thread, which polled the ring it mixes into and missed
# the blocks of the device's bursts (the music as noise from the title screen on). FMOD now mixes on the audio worker
# after each frame (ghmetallica_fmod_on_audio_thread), and the spacing left a slower PC under 2.3 ms for each frame:
# crackling, or with low latency audio the sound muting every few seconds (docs/audio-crackling.md). Set 3000 again
# only with ghmetallica_fmod_on_audio_thread = false.
audio_callback_min_interval_us = 0
# Audio frames queued for the sound device (5.3 ms each): 4 is the least the SDK allows, 21 ms less
# delay between a strum and its sound than the SDK's 8. The queue stays full (no gap in a whole song,
# measured); the game's calibration covers what is left. 8 = the SDK default.
audio_maxqframes = 4
# The SDK's audio threads (its audio worker runs the game's sound callback and, with ghmetallica_fmod_on_audio_thread,
# FMOD's mixing) in Windows' multimedia class "Pro Audio", as the sound device's thread: a busy PC holds them up less.
# false = normal priority (the SDK default).
audio_thread_priority = true
# When the game's sound still comes late (its audio thread held up longer than the 21 ms queue), the silence played
# meanwhile is made up by dropping as many of its next frames: a short skip, and the music stays with the notes (the
# SDK default, false, plays the rest of the song that much late, until a pause).
audio_keep_time = true
# GH Metallica Launcher's "Low latency audio" (audio_wasapi_exclusive, off by default) takes the output device in
# exclusive mode, past Windows' audio engine. With it, 10 ms kept in the device's buffer and 2 of the game's frames
# queued instead of 4: on a Focusrite Scarlett 2i2, 20 ms from the game's frame to the driver playing it, where the
# shared output takes 77 ms (docs/audio-latency.md). Without it these do nothing.
audio_wasapi_exclusive_buffer_ms = 10
audio_wasapi_exclusive_queue = 2
# V-Sync (GH Metallica Launcher's row writes both; docs/vsync.md): NativeXRenderer presents with FIFO, each frame
# shown once and never torn, and the game's vertical blank follows the monitor's where the frame rate is its refresh
# rate or a whole fraction of it, so the game never runs ahead of the display. Measured at 160 FPS on a 160 Hz
# display: 4 ms from present to display, no frame dropped (MAILBOX with the SDK's timer: 16-19 ms, NVIDIA queuing
# three frames). "immediate" and false = V-Sync off (tearing, or a G-Sync / FreeSync display following the game).
native_x_renderer_present_mode = "vsync"
vblank_follows_display = true
# V-Sync in a window that does not cover its display (NativeXRenderer D182; GH Warriors of Rock's local_docs/74):
# MAILBOX there, the compositor or a display plane showing one whole picture a refresh. Measured there at 160 FPS in a
# 1280x720 window: every frame shown, 2.6-3.1 ms from present to display; a composed window (an animated desktop
# behind it) with FIFO held frames a refresh longer. Borderless and full screen keep FIFO. "vsync" = FIFO in a window
# too, as before.
native_x_renderer_window_present_mode = "mailbox"
# NativeXRenderer's ambient occlusion (GH Metallica Launcher's Graphics row, off by default) is computed at half the 3D
# view's width and height and enlarged onto it by depth (D184): in GH Warriors of Rock at 3440x1440, Ultra 1.36 ->
# 0.41 ms of the GPU a frame. "full" = at the view's resolution.
native_x_renderer_ao_resolution = "half"
# The ambient occlusion's denoise (NativeXRenderer D187, Rock Band 2's settings): without DLSS or FSR 3.1 (not offered
# here) its noise is not accumulated away, so four edge-aware passes instead of two, each blurring more (the pixel's own
# weight 0.5 instead of XeGTAO's 1.2): in Rock Band 2 the grain on the characters' skin gone in a song (Gustavo,
# 3440x1440, 2026-11-27). Above 60 FPS src/options.cpp also has the noise change every frame.
native_x_renderer_ao_denoise = 4
native_x_renderer_ao_denoise_blur = 0.5
# The ambient occlusion's strength: 1.5 (an exponent on its multiplier; 1 as computed), Gustavo's choice in Rock Band 2.
native_x_renderer_ao_strength = 1.5
# Images that replace the game's textures (NativeXRenderer's D176): a folder next to the executable, each image named
# by the texture's hash (16 hexadecimal digits, then anything; .png, .jpg or .jpeg; subfolders too).
# native_x_renderer_texture_log = true logs every texture's hash as it loads; native_x_renderer_texture_dump = true
# writes them as DDS files. Without the folder nothing is read.
native_x_renderer_texture_replacements = "textures"
# Where the vertical blank runs on the SDK's timer (a G-Sync / FreeSync display, V-Sync off): its ticks within a few
# microseconds of their time (700 us of spinning each; without, up to half a millisecond late), as the display shows
# each frame when it comes.
vblank_timer_spin_us = 700
# A thread entering a game lock another thread holds watches it for up to 20 us before it sleeps (the console's
# kernel puts it to sleep at once when the game asks for no spin, as it does for its job queue's lock). The main
# thread and the three job workers took that lock by turns and slept and woke each other ~92,000 times a second in
# a song; with this ~31,000, and 1.84 -> 1.66 cores (docs/cpu-usage.md). 0 = the SDK default.
critical_section_spin_us = 20
# Report a controller (and the keyboard's emulated one) as a guitar: the game gives a plain gamepad
# the vocals, which need a microphone. Frets on A (green), B (red), Y (yellow), X (blue) and LB
# (orange), strumming on the D-pad, the whammy bar on the right stick, Star Power on Back. A real
# guitar or drum kit keeps its own kind. 8 = drum kit, 0 = the SDK default (a gamepad).
gamepad_subtype = 6
# An Xbox 360 guitar reads its whammy bar half pressed until the bar first moves: at rest until then.
guitar_whammy_rest = true
# A PS3 Guitar Hero guitar (a CRKD guitar on its P3 setting too): yellow and blue, swapped on that protocol, put right,
# and its whammy bar, which rests at the middle of its axis, at rest there.
guitar_ps3_protocol = true
# A controller or the keyboard playing guitar: the whammy bar at rest while the right stick is centred (or its keys
# are up), and pressed as far as the stick goes from the centre, on either side. The stick's own value, 0 at rest,
# is the bar held about half way for the game (its bar rests at -0.76 of the axis).
gamepad_whammy_rest = true
# A PC microphone 12 dB quieter than Windows records it (usb_microphone_1, off until GH Metallica
# Launcher's Microphone chooses one): the game turns its own USB microphone down to the bottom of its
# range for a song; a PC microphone at full level also hears the room and the speakers (the first test,
# a condenser microphone at 0 dB: the pitch line jumped). The launcher's Gain row changes it.
usb_microphone_1_gain = -12
usb_microphone_2_gain = -12
# Start pressed on a second controller: the game asks that controller to sign in, and only the first
# has a profile. The sign-in UI closes as when the player cancels it, and the game shows its "not
# signed in" message (sign in / continue without saving); the SDK default reported a sign-in change
# and the game waited for that controller's profile forever on an empty screen.
signin_ui_cancel = true
# The other controllers are the profile's guests, as on the console (Name (1)): signed in, so the game
# does not ask them to sign in, with no saves or settings of their own. The controller that presses a
# button at the title screen is the profile's (ghmetallica_profile_follows_press, src/players.cpp).
signin_guests = true
# The keyboard as a guitar (with mnk_mode; GH Metallica Launcher's Keyboard page changes them): the frets
# on D, F, J, K and L (green, red, yellow, blue, orange: A, B, Y, X, LB), strumming on the up and down
# arrows (the D-pad), Star Power on Space or Backspace (Back), Start on Enter or X, the whammy bar on the
# right arrow (the right stick). The sticks' other keys are off: W A S D, F and K would move them with the
# frets.
keybind_a = "D"
keybind_b = "F"
keybind_y = "J"
keybind_x = "K"
keybind_left_shoulder = "L"
keybind_dpad_up = "Up"
keybind_dpad_down = "Down"
keybind_back = "Space,Backspace"
keybind_start = "Return,X"
keybind_rstick_right = "Right"
keybind_rstick_up = ""
keybind_rstick_down = ""
keybind_rstick_left = ""
keybind_rstick_press = ""
keybind_lstick_up = ""
keybind_lstick_down = ""
keybind_lstick_left = ""
keybind_lstick_right = ""
keybind_lstick_press = ""
# The keyboard's frets strum as they are pressed with mnk_tap_target = "dpad_down" (the launcher's switch),
# frets pressed within mnk_tap_window_ms of each other making one chord: one strum. Empty: off, the
# arrows strum.
mnk_tap_sources = "a,b,y,x,lb"
mnk_tap_target = ""
# The SDK's developer keys (F3 the debug overlay, F4 its settings window, ` the console) do nothing, so that
# the keyboard can play with them (a player's request, 2026-11-02); GH Metallica Launcher's Settings > Game >
# Debug keys turns them on. A key on one of the keyboard's controls plays only that control either way, F7
# (the achievements) included.
debug_hotkeys = false
# The same for a controller playing guitar (its frets A, B, Y, X and LB) with gamepad_tap_target = "dpad_down" (the
# launcher's switch on the controller's page), only in a song as the keyboard's (src/keyboard.cpp's gate).
gamepad_tap_sources = "a,b,y,x,lb"
gamepad_tap_target = ""
# The game's screen effects over the 3D image (src/screen_fx.cpp; the note highway and the HUD are drawn after
# them): false turns one off. Bloom: the glow around lights. Depth of field: the background blurred in some camera
# shots and behind the menus and the pause menu. Grain: the film grain. Color: the color correction (each venue's
# look, fades to black, the image greyed while the rock meter is red); with it off the grain is off too (without the
# color pass it is far stronger). Vignette: darkened corners, where a venue turns it on. Ink: the ink blotches a song
# adds. true = as on the console.
ghmetallica_fx_bloom = true
ghmetallica_fx_depth_of_field = true
ghmetallica_fx_grain = true
ghmetallica_fx_color = true
ghmetallica_fx_vignette = true
ghmetallica_fx_ink = true
# The game's own debug menu (Neversoft's, src/debug_menu.cpp): true adds a Debug item to the main menu and the pause
# menu (Unlock All, Skip Into Song, Settings with Toggle Bot, Show Song Time, Change Venue, ...). The development
# shortcuts the same switch had (unlocking or completing songs from the setlist and the gig posters) stay off. Some
# items need Neversoft's development tools and do nothing. false = as on the console.
ghmetallica_debug_menu = false
# The videos at the start (Activision, RedOctane, Neversoft, the game's intro) skipped, and the legal notice not waited
# for once the game has loaded: the game starts at its title screen (src/intro.cpp). false = as on the console.
ghmetallica_skip_intro = false
# The launcher's Mods (src/mods.cpp, docs/mods.md), changes of the game's own script data when it starts. The note
# highway's size with one player in percent (the launcher offers 80-120; from the strike line, the gems and sidebars
# with it); its length in time in percent (100, 125, 150, 170: the notes seen that much earlier, the console's highway
# continued in its own perspective, at the same speed at the strike line, for every player); its perspective in percent
# of the console's (25-150: flatter or steeper), and with ghmetallica_highway_keep_speed the notes at the console's
# speed at the strike line whatever the perspective; its look, "original" or "dark" (the community's black highway);
# its opacity in percent (below 100 the venue shows through it). 100, 100, 100, false, "original" and 100 = as on the
# console.
ghmetallica_highway_scale = 100
ghmetallica_highway_length = 100
ghmetallica_highway_perspective = 100
ghmetallica_highway_keep_speed = false
ghmetallica_highway_style = "original"
ghmetallica_highway_opacity = 100
# The whammy bar's bend of a held sustain (true, as on the console; false keeps the pitch, the bar still wobbles the
# note and fills Star Power), and how much of your instrument's track stays on a miss or a strum without a note, in
# percent (0, as on the console: muted until the next hit; 100 = never muted; guitar and bass). src/mods.cpp.
ghmetallica_whammy_sound = true
ghmetallica_miss_lower = true
ghmetallica_miss_volume = 0
# The flames and sparks on the strike line (src/note_effects.cpp): the burst when you hit a note, its blue one while
# your Star Power is on, a held sustain's sparks, and the wave of an open note or a kick. false hides each. true = as on
# the console.
ghmetallica_fx_hit_burst = true
ghmetallica_fx_star_power_burst = true
ghmetallica_fx_sustain = true
ghmetallica_fx_open_note = true
# Sustain drop leniency in milliseconds (src/gameplay.cpp; the launcher offers 0-200 by 5): a sustained note's fret let
# go is still held for that long, so letting go a moment early to reach the next note, or lifting a fret for an
# instant, does not drop the sustain. 0 = as on the console.
ghmetallica_sustain_leniency_ms = 0
# Infinite front-end (src/gameplay.cpp): HOPOs and taps fretted before they reach the hit window count as they enter
# it, as in Clone Hero and YARG; a miss or an overstrum clears it. false = as on the console.
ghmetallica_infinite_front_end = false
# The main menu's online item named "ONLINE" (the game's own PlayStation 3 text, in the game's language), as online
# play here is through Steam (src/online_text.cpp). false = "Xbox LIVE", as on the console.
ghmetallica_online_text = true
# The mouse cursor hidden over the game after cursor_auto_hide_ms without moving it (shown again when it moves, while
# another window has the focus, and over the SDK's overlays). false = always shown.
cursor_auto_hide = true
cursor_auto_hide_ms = 2000
)";

uint32_t Crc32(const std::vector<char>& data) {
  static const std::array<uint32_t, 256> table = [] {
    std::array<uint32_t, 256> t{};
    for (uint32_t i = 0; i < 256; ++i) {
      uint32_t c = i;
      for (int k = 0; k < 8; ++k) {
        c = (c & 1) ? 0xEDB88320u ^ (c >> 1) : c >> 1;
      }
      t[i] = c;
    }
    return t;
  }();
  uint32_t crc = 0xFFFFFFFFu;
  for (char byte : data) {
    crc = table[(crc ^ uint8_t(byte)) & 0xFF] ^ (crc >> 8);
  }
  return crc ^ 0xFFFFFFFFu;
}

#ifdef _WIN32
// MB_* flags; returns the button pressed.
int ShowMessage(const std::wstring& text, UINT flags) {
  return MessageBoxW(nullptr, text.c_str(), L"" GAME_TITLE, flags);
}

std::wstring Hex32(uint32_t value) {
  wchar_t buffer[16];
  swprintf(buffer, 16, L"%08X", value);
  return buffer;
}
#endif

}  // namespace

std::filesystem::path DefaultGameRoot() {
  std::filesystem::path next_to_exe = rex::filesystem::GetExecutableFolder() / "assets";
  if (std::filesystem::exists(next_to_exe / GAME_XEX)) {
    return next_to_exe;
  }
  // The repository's assets\, for a development build run from the repository only: a package or an installation
  // uses its own (the launcher extracts the game there), even on the machine that built it.
  std::filesystem::path repository = GHMETALLICA_DEFAULT_GAME_ROOT;
  if (InsideRepository(rex::filesystem::GetExecutableFolder(), repository) &&
      std::filesystem::exists(repository / GAME_XEX)) {
    return repository;
  }
  // Neither has the game: report the folder next to the executable (the release layout), not a path
  // of the machine the build was made on.
  return next_to_exe;
}

void ConfigureUserData(std::filesystem::path& user_data_root, std::filesystem::path& cache_root) {
  if (!rex::cvar::Query<std::string>("user_data_root").empty()) {
    return;  // chosen on the command line
  }
  std::filesystem::path portable = rex::filesystem::GetExecutableFolder() / "userdata";
  std::error_code ec;
  std::filesystem::create_directories(portable, ec);
  // Writable? Logging is not set up yet: the folder in use is logged later
  // (GhmetallicaApp::SetupEnvironment).
  std::filesystem::path probe = portable / ".write_test";
  {
    std::ofstream f(probe, std::ios::binary);
    if (!f) {
      return;
    }
  }
  std::filesystem::remove(probe, ec);
  user_data_root = portable;
  if (rex::cvar::Query<std::string>("cache_root").empty()) {
    cache_root = portable / "cache";
  }
}

void ConfigureProfile(const std::filesystem::path& user_data_root) {
  if (!REXCVAR_GET(profile_root).empty()) {
    return;  // chosen on the command line
  }
  if (std::optional<launcher::profiles::GameProfile> profile = launcher::profiles::ForGame(user_data_root)) {
    std::u8string folder = profile->folder.u8string();
    REXCVAR_SET(profile_root, std::string(folder.begin(), folder.end()));
    if (REXCVAR_GET(profile_name).empty()) {
      REXCVAR_SET(profile_name, profile->name);
    }
  }
}

// Settings whose default changed after a release: a file that still has the old value gets the new one, with its
// comment (its lines in kDefaultConfig), once. A value the player chose is left alone.
struct ChangedDefault {
  const char* key;
  const char* old_value;
};
constexpr ChangedDefault kChangedDefaults[] = {
    // 0.2.3: no spacing between the audio callback's calls (docs/audio-crackling.md).
    {"audio_callback_min_interval_us", "3000"},
};

// The lines of `text` split at '\n' (a last piece without one included; joined back with '\n', the text again).
std::vector<std::string> SplitLines(const std::string& text) {
  std::vector<std::string> lines;
  size_t start = 0;
  for (;;) {
    size_t end = text.find('\n', start);
    if (end == std::string::npos) {
      lines.push_back(text.substr(start));
      return lines;
    }
    lines.push_back(text.substr(start, end - start));
    start = end + 1;
  }
}

// The index of `key`'s line (`key = value`, spaces around) in `lines`, its value trimmed in `value`; -1 when absent.
int FindSettingLine(const std::vector<std::string>& lines, const std::string& key, std::string* value) {
  for (size_t i = 0; i < lines.size(); ++i) {
    const std::string& line = lines[i];
    size_t first = line.find_first_not_of(" \t");
    if (first == std::string::npos || line.compare(first, key.size(), key) != 0) {
      continue;
    }
    size_t eq = line.find_first_not_of(" \t", first + key.size());
    if (eq == std::string::npos || line[eq] != '=') {
      continue;
    }
    std::string v = line.substr(eq + 1);
    v.erase(0, v.find_first_not_of(" \t"));
    v.erase(v.find_last_not_of(" \t\r") + 1);
    if (value) {
      *value = v;
    }
    return int(i);
  }
  return -1;
}

// The first line of the comments right above line `index`.
size_t CommentStart(const std::vector<std::string>& lines, size_t index) {
  while (index > 0) {
    const std::string& above = lines[index - 1];
    size_t first = above.find_first_not_of(" \t");
    if (first == std::string::npos || above[first] != '#') {
      break;
    }
    --index;
  }
  return index;
}

// Replaces in `existing` the settings of kChangedDefaults that still have their old value; true when one was.
bool ApplyChangedDefaults(std::string& existing) {
  std::vector<std::string> lines = SplitLines(existing);
  const std::vector<std::string> defaults = SplitLines(kDefaultConfig);
  bool changed = false;
  for (const ChangedDefault& setting : kChangedDefaults) {
    std::string value;
    int line = FindSettingLine(lines, setting.key, &value);
    int default_line = FindSettingLine(defaults, setting.key, nullptr);
    if (line < 0 || default_line < 0 || value != setting.old_value) {
      continue;
    }
    size_t from = CommentStart(lines, size_t(line));
    size_t default_from = CommentStart(defaults, size_t(default_line));
    lines.erase(lines.begin() + from, lines.begin() + line + 1);
    lines.insert(lines.begin() + from, defaults.begin() + default_from, defaults.begin() + default_line + 1);
    changed = true;
  }
  if (changed) {
    existing.clear();
    for (size_t i = 0; i < lines.size(); ++i) {
      existing += (i ? "\n" : "") + lines[i];
    }
  }
  return changed;
}

// Creates ghmetallica.toml with the defaults, or appends to an existing one the settings (with their
// comments) it does not mention, so that a setting added in a newer build takes effect without
// deleting the user's file. A setting the file has, with any value, is left alone, but for a changed default the
// file still has the old value of (kChangedDefaults).
void EnsureDefaultConfig(const std::filesystem::path& config_path) {
  // Logging is not initialized yet (the config sets it up): nothing to log here.
  std::string existing;
  if (std::filesystem::exists(config_path)) {
    std::ifstream in(config_path, std::ios::binary);
    existing.assign((std::istreambuf_iterator<char>(in)), std::istreambuf_iterator<char>());
  } else {
    std::ofstream f(config_path, std::ios::binary);
    f << kDefaultConfig;
    return;
  }
  const bool migrated = ApplyChangedDefaults(existing);
  auto has_key = [&existing](const std::string& key) {
    size_t pos = 0;
    while ((pos = existing.find(key, pos)) != std::string::npos) {
      size_t line_start = existing.rfind('\n', pos);
      line_start = line_start == std::string::npos ? 0 : line_start + 1;
      size_t after = pos + key.size();
      bool only_spaces_before = existing.find_first_not_of(" \t", line_start) == pos;
      size_t next = existing.find_first_not_of(" \t", after);
      if (only_spaces_before && next != std::string::npos && existing[next] == '=') {
        return true;
      }
      pos = after;
    }
    return false;
  };
  std::string missing;
  std::string comments;
  std::istringstream defaults(kDefaultConfig);
  std::string line;
  while (std::getline(defaults, line)) {
    if (line.empty()) {
      comments.clear();
      continue;
    }
    if (line[0] == '#') {
      comments += line + '\n';
      continue;
    }
    size_t eq = line.find('=');
    if (eq == std::string::npos) {
      comments.clear();
      continue;
    }
    std::string key = line.substr(0, eq);
    key.erase(key.find_last_not_of(" \t") + 1);
    if (!has_key(key)) {
      missing += comments + line + '\n';
    }
    comments.clear();
  }
  if (missing.empty() && !migrated) {
    return;
  }
  std::ofstream f(config_path, std::ios::binary | (migrated ? std::ios::trunc : std::ios::app));
  if (migrated) {
    f << existing;
  }
  if (!missing.empty()) {
    if (!existing.empty() && existing.back() != '\n') {
      f << '\n';
    }
    f << missing;
  }
}

bool CheckGameFiles(const std::filesystem::path& game_root) {
  std::filesystem::path exe = game_root / GAME_XEX;
  std::ifstream f(exe, std::ios::binary);
  if (!f) {
    REXLOG_ERROR("[startup] Game files not found: {} does not exist", exe.string());
#ifdef _WIN32
    ShowMessage(L"Game files not found.\n\n"
                L"Copy the files of your " GAME_TITLE " (Xbox 360) disc into:\n" +
                    game_root.wstring() + L"\n\nso that this file exists:\n" + exe.wstring(),
                MB_OK | MB_ICONERROR);
#endif
    return false;
  }
  std::vector<char> data((std::istreambuf_iterator<char>(f)), std::istreambuf_iterator<char>());
  uint32_t crc = Crc32(data);
  if (crc == kGameExecutableCrc32) {
    REXLOG_INFO("[startup] {}: CRC32 {:08X} (expected version)", exe.string(), crc);
    return true;
  }
  REXLOG_WARN("[startup] {}: CRC32 {:08X}, expected {:08X}: a different version of the game",
              exe.string(), crc, kGameExecutableCrc32);
#ifdef _WIN32
  int answer = ShowMessage(L"" GAME_XEX " is not the version this build was recompiled from "
                           L"(CRC32 " + Hex32(crc) + L", expected " + Hex32(kGameExecutableCrc32) +
                               L").\nThe game will most likely crash.\n\nStart anyway?",
                           MB_YESNO | MB_ICONWARNING | MB_DEFBUTTON2);
  return answer == IDYES;
#else
  return true;
#endif
}

}  // namespace ghmetallica
