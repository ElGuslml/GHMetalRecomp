// ghmetallica - the launcher's Mods (Gustavo, 2026-11-27: GH Warriors of Rock's, local_docs/56-wor-parity-plan.md;
// docs/mods.md): the note highway's scale, length, perspective, style and opacity, the whammy bar's sound and the
// instrument's volume on a miss. The highway's are changes of the game's own script data (src/script_globals.cpp), made
// when the game starts; the sound's are hooks on its C functions. GH Warriors of Rock's src/mods.cpp and GH Aerosmith's
// (Guitar Hero III's engine) are the models; this engine sits between them.
//
// - The highway (scripts\guitar\highway_2d.qb's generate_pos_table, at each song's setup for each player): it takes
//   get_highway_struct's struct (guitar_tweaks.qb's highway_guitar1, highway_guitar2 or highway_guitar3, by the players
//   not singing: one, two, three or more) into highway_pos_table and computes from it the strike buttons' lines, the
//   sidebars and GeneratePosTable's rows (a C function). It is drawn in 2D from y = playline - height to the strike line
//   (655 of the game's 720), highway_top_width wide at the top and top x (1 + widthoffsetfactor) at the bottom (512 for
//   one player), cut into highway_lines = 1152 rows of which real_highway_lines = 1024 reach the strike line, rows linear
//   in time (a note crosses them in scroll_time - destroy_time: 2.5 - 1 = 1.5 s on Expert, as GH Warriors of Rock's)
//   whose heights follow h[0] = 1, h[i] = (h[i-1] x f) ^ e (the struct's perspectivefact and perspectiveexp), normalised
//   over the 1024: ln h[i] = A (e^i - 1) with A = e ln f / (e - 1). One player's struct is GH Warriors of Rock's
//   highway_guitar1 to the digit (350, 160, 2.2, 1.00108, 1.00125); two and three players' have their own (270 high, 170
//   and 152 wide, 1.00096 / 1.00098 and 1.00087 / 1.00095), each its own projection, so each is changed the same way.
//   - Highway perspective p: the projection's compression A times p (the same e): flatter below 100 %, steeper above;
//     the top width the one a camera gives with that compression (top x sqrt(R) ^ (1 - p), R the near rows over the far
//     ones), the far end's sizes with it and the bottom's unchanged.
//   - Highway length k: k times the time on the highway, the same projection continued beyond the console's far end
//     (e' = e^k, A' = A e^(1024 (1 - k))), so the console's part stays where it was and the notes keep their speed at
//     the strike line; the height then what the longer highway takes, the top width on the console's side lines, the
//     texture's tiling times k, and every difficulty's scroll_time and destroy_time times k (setup_highway's
//     Set2DHighwaySpeed and gem_scroller use their difference).
//   - With ghmetallica_highway_keep_speed and a perspective other than 100 %, the times are also multiplied by the strike
//     line row's share of the highway against the console's: the notes reach the strike line at its speed.
//   - Highway scale s (one player): every one-player size times s, anchored at the strike line (the height, the widths,
//     the gems', beat lines', sustains', sidebars', strike buttons', strings' and Star Power effect's scales, the fade),
//     the projection kept (generate_pos_table normalises the rows over the height). This game has no
//     highway_scale_chart (GH Warriors of Rock's): get_highway_pos_and_scale gives every highway's container the scale
//     (1, 1), so the multiplier and the Star Power meter beside the highway are moved by their HUD layout's group
//     instead (HudMove, GHMetallicaHudLayoutHook); the band's rock meter keeps its place.
// - Highway style: highway_normal (guitar_tweaks.qb, [255 255 255 255]) is the highway's color, the texture's
//   multiplier: setup_highway creates the highway's sprite with rgba = $highway_normal, GuitarEvent_StarPowerOff sets it
//   back, and a miss's highway_pulse_black morphs it to $highway_pulse ([0 0 0 255]) and back to $highway_starpower in
//   Star Power ([64 255 255 255]). Dark is the community's black highway: [0 0 0 255] and [64 0 0 255].
// - Highway opacity: the alpha of highway_normal, highway_starpower and highway_pulse, and the cut-out of the venue under
//   the highway (World Tour's 3D prepass: create_highway_prepass, enable_highway_prepass) left out
//   (GHMetallicaHighwayPrepassHook).
// - Whammy sound effect: sub_82148620, the whammy bar's work on a held sustain (GH Warriors of Rock's sub_8218C8A8, GH5's
//   sub_821E8DE0; called by ControlWhammyPitchShift and the note hold sub_82148DA8), gives the stream its pitch at
//   0x821488E0 (bl sub_820E31A0, f1 = 1 - the bar x 0.057). Off: f1 = 1.0 there, the pitch unbent; the bar still wobbles
//   the sustain on the highway and fills Star Power (other code). A remote online player's bend through the script
//   set_whammy_pitchshift (SongSetPlayerWhammy) is left alone; its first loop goes through ControlWhammyPitchShift,
//   as in GH Warriors of Rock.
// - Instrument volume on a miss: GuitarEvent_MissedNote and GuitarEvent_UnnecessaryNote set the player's guitar_volume
//   to 0 and call UpdateGuitarVolume (sub_82194670), which for each player not drumming calls sub_8218D358 (vocals
//   left out), which calls the ramp sub_820E2CC8(the song player 0x829445C0, the player, guitar_volume > 0). Other
//   scripts and C code mute the same way (a Freeplay player sitting out, practice, the note hold), so a miss is known by
//   the thread's last "$" reader (the miss's script) and by the entry's flag stored on. Then the flag is passed on (the
//   "on" target) and the target times the percentage at 0x820E2E44, with the ramp down's time. A face-off or a battle
//   (the song player's mode 4, the two players' parts through a crossfade table): only 100 %. The drums mute through
//   other code: not changed.

#include "mods.h"

#include <rex/cvar.h>
#include <rex/logging.h>
#include <rex/ppc/context.h>
#include <rex/system/kernel_state.h>
#include <rex/system/xmemory.h>

#include <algorithm>
#include <atomic>
#include <cmath>
#include <cstring>
#include <mutex>
#include <string>
#include <vector>

#include "script_globals.h"

REXCVAR_DEFINE_INT32(ghmetallica_highway_scale, 100, "GHMetallica",
                     "The note highway's size with one player, in percent (80-120 in the launcher; it shrinks and grows "
                     "from the strike line); 100 = as on the console");
REXCVAR_DEFINE_INT32(ghmetallica_highway_length, 100, "GHMetallica",
                     "The note highway's length in time, in percent (100, 125, 150 or 170): the notes seen that much "
                     "earlier, the console's highway continued in its own perspective, at the same speed at the strike "
                     "line; 100 = as on the console");
REXCVAR_DEFINE_INT32(ghmetallica_highway_perspective, 100, "GHMetallica",
                     "The note highway's perspective, in percent of the console's (25-150 in the launcher): below 100 "
                     "flatter, as seen from higher, above 100 steeper; 100 = as on the console");
REXCVAR_DEFINE_BOOL(ghmetallica_highway_keep_speed, false, "GHMetallica",
                    "With a highway perspective other than 100, the notes reach the strike line at the console's speed: "
                    "the times on the highway multiplied by the perspective's speed there (shorter below 100, longer "
                    "above); false = the console's times, the notes slower near the strike line below 100 and faster "
                    "above");
REXCVAR_DEFINE_STRING(ghmetallica_highway_style, "original", "GHMetallica",
                      "The note highway's look: original, or dark (the community's black highway)");
REXCVAR_DEFINE_INT32(ghmetallica_highway_opacity, 100, "GHMetallica",
                     "The note highway's opacity in percent: below 100 the venue shows through it (the game's cut-out of "
                     "the venue under the highway left out); 100 = as on the console");
REXCVAR_DEFINE_BOOL(ghmetallica_whammy_sound, true, "GHMetallica",
                    "The whammy bar bends a held sustain's pitch; false keeps the pitch (the bar still wobbles the note "
                    "and fills Star Power). true = as on the console");
REXCVAR_DEFINE_BOOL(ghmetallica_miss_lower, true, "GHMetallica",
                    "Your instrument's track lowered on a miss or a strum without a note, to ghmetallica_miss_volume; "
                    "false: never lowered. true = as on the console");
REXCVAR_DEFINE_INT32(ghmetallica_miss_volume, 0, "GHMetallica",
                     "How much of your instrument's track stays when you miss a note or strum without one, in percent "
                     "(0-100 by 10 in the launcher; guitar and bass): 0 = muted until the next hit, as on the console; "
                     "100 = never muted");

namespace ghmetallica::mods {
namespace {

constexpr double kPlayline = 655.0;
constexpr int kRows = 1024;           // real_highway_lines
constexpr double kHighestTop = 50.0;  // the far end no higher than this (of 720)

double AsFloat(double v) { return double(float(v)); }

struct Projection {
  double f;  // perspectivefact
  double e;  // perspectiveexp
};

// A player count's highway on the console (guitar_tweaks.qb).
struct Console {
  const char* name;
  double height;               // highway_height
  double top_width;            // highway_top_width
  double width_offset;         // widthoffsetfactor
  double whammy_width_offset;  // whammy_width_offset
  Projection projection;
  double BottomWidth() const { return top_width * (1.0 + width_offset); }
};

const Console kConsole[3] = {
    {"highway_guitar1", 350.0, 160.0, AsFloat(2.2), AsFloat(2.2), {AsFloat(1.00108), AsFloat(1.00125)}},
    {"highway_guitar2", 270.0, 170.0, AsFloat(1.33), AsFloat(1.5), {AsFloat(1.00096), AsFloat(1.00098)}},
    {"highway_guitar3", 270.0, 152.0, AsFloat(1.2), AsFloat(1.4), {AsFloat(1.00087), AsFloat(1.00095)}},
};

double Exponent(const Projection& p) { return p.e * std::log(p.f) / (p.e - 1.0); }

// The projection with its compression times `perspective` and its time window times `length`.
Projection Transform(const Projection& in, double perspective, double length) {
  const double a = Exponent(in) * perspective * std::pow(in.e, kRows * (1.0 - length));
  const double e = std::pow(in.e, length);
  return {std::exp(a * (e - 1.0) / e), e};
}

// The place from the far end (0) to the strike line (1) of a fractional row, as GeneratePosTable makes them.
double Place(const Projection& p, double row) {
  std::vector<double> h(kRows + 1);
  h[0] = 1.0;
  for (int i = 1; i <= kRows; ++i) {
    h[i] = std::pow(h[i - 1] * p.f, p.e);
  }
  double sum = 0.0;
  for (int i = 0; i < kRows; ++i) {
    sum += h[i];
  }
  const int whole = std::clamp(int(std::floor(row)), 0, kRows - 1);
  double place = 0.0;
  for (int i = 0; i < whole; ++i) {
    place += h[i];
  }
  place += h[whole] * (row - whole);
  return place / sum;
}

// The notes' speed in pixels at the strike line with the perspective p, against the console's: the last row's share of
// the one-player highway (the same for every length: the length continues the projection beyond the far end).
double StrikeLineSpeed(double p) {
  const auto last_row = [](const Projection& projection) { return 1.0 - Place(projection, kRows - 1); };
  return last_row(Transform(kConsole[0].projection, p, 1.0)) / last_row(kConsole[0].projection);
}

struct Shape {
  Projection projection;
  double height;
  double top_width;
};

// A player count's highway for a perspective p and a length k (1, 1 = the console's).
Shape Make(const Console& c, double p, double k) {
  Shape out;
  out.projection = Transform(c.projection, p, k);
  // The console's far end, at the time T, is the new row 1024 (1 - 1/k); it stays where it was.
  out.height = k == 1.0 ? c.height : c.height / (1.0 - Place(out.projection, kRows * (1.0 - 1.0 / k)));
  // The top width a camera gives with this compression at the console's far end (the width goes with the square root of
  // the rows' heights: one player's near rows are R = exp(A (e^1024 - 1)) = 9.4 times its far ones, its bottom 3.2
  // times its top, sqrt(R) = 3.06; two players' 2.33 and 2.33), and beyond it on the same side lines.
  const double sqrt_r = std::exp(Exponent(c.projection) * (std::pow(c.projection.e, kRows) - 1.0) / 2.0);
  const double top_at_far_end = std::min(c.BottomWidth(), c.top_width * std::pow(sqrt_r, 1.0 - p));
  out.top_width = top_at_far_end + (c.BottomWidth() - top_at_far_end) * (c.height - out.height) / c.height;
  return out;
}

// The changes of one player count's highway: the shape `shape` (the length k) at the scale `s` (one player only).
void Apply(const Console& c, const Shape& shape, double s, double k, bool changed_shape) {
  const std::string n = std::string(c.name) + ".";
  const double width_ratio = shape.top_width / c.top_width;  // the far end's sizes
  if (changed_shape || s != 1.0) {
    script::Set(n + "highway_height", std::round(shape.height * s));
    script::Set(n + "highway_top_width", shape.top_width * s);
  }
  if (changed_shape) {
    script::Set(n + "widthoffsetfactor", c.BottomWidth() / shape.top_width - 1.0);
    // The sustain's width at the bottom kept: its top times the far end's ratio, its offset to the same bottom.
    script::Set(n + "whammy_width_offset", (1.0 + c.whammy_width_offset) / width_ratio - 1.0);
    script::Set(n + "perspectivefact", shape.projection.f);
    script::Set(n + "perspectiveexp", shape.projection.e);
  }
  if (k != 1.0) {
    script::Scale(n + "ghighwaytiling", k);
  }
  const double far = width_ratio * s;
  if (far != 1.0) {
    script::Scale(n + "gem_start_scale[*]", far);
    script::Scale(n + "fretbar_start_scale[0]", far);
    script::Scale(n + "fretbar_start_scale[1]", far);
    script::Scale(n + "whammy_top_width", far);
  }
  // The sidebars lie along the slanted sides (their angle generate_pos_table's own): their length with the side's.
  const auto side = [](double h, double top, double bottom) { return std::hypot(h, (bottom - top) / 2.0); };
  const double sidebar =
      side(shape.height, shape.top_width, c.BottomWidth()) / side(c.height, c.top_width, c.BottomWidth()) * s;
  if (sidebar != 1.0) {
    script::Scale(n + "sidebar_y_scale", sidebar);
  }
  if (s != 1.0) {
    script::Scale(n + "gem_end_scale[*]", s);
    for (const char* field : {"highway_fade", "sidebar_x_offset", "sidebar_x_scale", "starpower_fx_scale",
                              "nowbar_scale_x", "nowbar_scale_y", "string_scale_x", "string_scale_y",
                              "touch_glow_scale_x", "touch_glow_scale_y", "drum_fill_scale_x"}) {
      script::Scale(n + field, s);
    }
  }
}

// The one-player HUD (the multiplier and the Star Power meter beside the highway): the desc layouts hud_1g and
// hud_1g1v (z_in_game.pak.xen, its ui/uidesc_hud_1g*.qb) put them in the group g1 at (592, 350), the meter at (157.663,
// 127.922) in it, the highway's right edge beside it; the meter's bar (player_mult_1g's body, 32 x 128, turned -25
// degrees as the console's edge, 26.7 from upright) has its middle at about (240.1, 215.2) of the group. The scale makes
// the highway the console's scaled about the strike line's middle (640, 655), so g1 is scaled about the same point; the
// length and the perspective move the edge at the bar's height and lean it more or less, so g1 follows the edge there
// and is turned by the lean's change about the bar's middle (GHMetallicaHudLayoutHook; Gustavo's look, 2026-11-27).
struct HudMove {
  bool active = false;
  double scale = 1.0;
  double shift = 0.0;  // the edge's move at the bar's height, before the scale
  double lean = 0.0;   // the edge's lean from upright less the console's, in degrees (more lean: positive)
};

HudMove& TheHudMove() {
  static HudMove move;
  return move;
}

constexpr double kHudGroupX = 592.0;
constexpr double kHudGroupY = 350.0;
constexpr double kHudBarX = 240.1;  // the meter's bar's middle in the group (player_meter + its containers + body)
constexpr double kHudBarY = 215.2;

// The right edge's x at a height y of a highway `top` wide at its far end, `height` high, 512 wide at the strike line.
double RightEdge(double top, double height, double y) {
  const double far_end = kPlayline - height;
  return 640.0 + (top + (kConsole[0].BottomWidth() - top) * (y - far_end) / height) / 2.0;
}

// The right edge's lean from upright, in degrees.
double EdgeLean(double top, double height) {
  return std::atan((kConsole[0].BottomWidth() - top) / 2.0 / height) * 180.0 / 3.14159265358979323846;
}

}  // namespace

void Configure() {
  static std::once_flag once;
  std::call_once(once, [] {
    std::string summary;

    // The highway's geometry.
    const int32_t scale = std::clamp(REXCVAR_GET(ghmetallica_highway_scale), 50, 150);
    const int32_t perspective = std::clamp(REXCVAR_GET(ghmetallica_highway_perspective), 10, 200);
    const int32_t asked = std::clamp(REXCVAR_GET(ghmetallica_highway_length), 100, 300);
    // The length that fits: the one-player far end, with the scale, no higher than y = 50.
    int32_t length = asked;
    const double room = (kPlayline - kHighestTop) / (scale / 100.0);
    while (length > 100 && Make(kConsole[0], perspective / 100.0, length / 100.0).height > room) {
      length -= 5;
    }
    if (length != asked) {
      REXLOG_INFO("[mods] highway length {} % with perspective {} % and scale {} %: {} %, the most that fits", asked,
                  perspective, scale, length);
    }
    const double s = scale / 100.0;
    const double p = perspective / 100.0;
    const double k = length / 100.0;
    const bool changed_shape = perspective != 100 || length != 100;
    if (changed_shape || scale != 100) {
      for (int i = 0; i < 3; ++i) {
        const Shape shape = changed_shape ? Make(kConsole[i], p, k)
                                          : Shape{kConsole[i].projection, kConsole[i].height, kConsole[i].top_width};
        Apply(kConsole[i], shape, i == 0 ? s : 1.0, k, changed_shape);
        if (i == 0) {
          const double y = kHudGroupY + kHudBarY;
          TheHudMove() = {true, s,
                          RightEdge(shape.top_width, shape.height, y) -
                              RightEdge(kConsole[0].top_width, kConsole[0].height, y),
                          EdgeLean(shape.top_width, shape.height) -
                              EdgeLean(kConsole[0].top_width, kConsole[0].height)};
          REXLOG_INFO("[mods] the one-player highway: {:.0f} high (far end at y = {:.0f}), {:.0f} wide at the top, "
                      "perspective {:.7f} {:.7f}",
                      std::round(shape.height * s), kPlayline - std::round(shape.height * s), shape.top_width * s,
                      shape.projection.f, shape.projection.e);
        }
      }
      if (scale != 100) {
        summary += " highway scale " + std::to_string(scale) + " %";
      }
    }
    if (changed_shape) {
      // The times on the highway: the length's, and with ghmetallica_highway_keep_speed the perspective's speed.
      const double speed = perspective != 100 ? StrikeLineSpeed(p) : 1.0;
      const bool keep_speed = perspective != 100 && REXCVAR_GET(ghmetallica_highway_keep_speed);
      const double time = k * (keep_speed ? speed : 1.0);
      if (time != 1.0) {
        script::Scale("difficulty_list_props.*.scroll_time", time);
        script::Scale("destroy_time", time);
      }
      if (perspective != 100) {
        summary += " highway perspective " + std::to_string(perspective) + " %";
        // Expert's 2.5 s scroll time less the 1 s destroy time, without Hyperspeed.
        const double expert = 1.5 * time;
        if (keep_speed) {
          summary += " (notes at the console's speed)";
          REXLOG_INFO("[mods] highway perspective {} %: the notes reach the strike line at the console's speed "
                      "(ghmetallica_highway_keep_speed: the times on the highway x {:.3f}, {:.2f} s on Expert instead "
                      "of {:.2f})",
                      perspective, speed, expert, 1.5 * k);
        } else {
          REXLOG_INFO("[mods] highway perspective {} %: the notes reach the strike line at {:.2f} of the console's "
                      "speed ({:.2f} s on Expert; ghmetallica_highway_keep_speed off)",
                      perspective, speed, expert);
        }
      }
      if (length != 100) {
        summary += " highway length " + std::to_string(length) + " %";
      }
    }

    const std::string style = REXCVAR_GET(ghmetallica_highway_style);
    if (style == "dark") {
      for (int i = 0; i < 3; ++i) {
        script::Set("highway_normal[" + std::to_string(i) + "]", 0);
      }
      script::Set("highway_starpower[1]", 0);
      script::Set("highway_starpower[2]", 0);
      summary += " highway style dark";
    } else if (style != "original" && !style.empty()) {
      REXLOG_WARN("[mods] ghmetallica_highway_style \"{}\": not a style (original, dark); the original", style);
    }
    // The highway's opacity: the alpha of its colors (the normal one, Star Power's after a miss, a miss's flash), and
    // the game's cut-out of the venue under it left out (GHMetallicaHighwayPrepassHook).
    const int32_t opacity = std::clamp(REXCVAR_GET(ghmetallica_highway_opacity), 0, 100);
    if (opacity < 100) {
      const double alpha = std::round(255.0 * opacity / 100.0);
      script::Set("highway_normal[3]", alpha);
      script::Set("highway_starpower[3]", alpha);
      script::Set("highway_pulse[3]", alpha);
      summary += " highway opacity " + std::to_string(opacity) + " %";
    }
    if (!REXCVAR_GET(ghmetallica_whammy_sound)) {
      summary += " whammy sound off";
    }
    const int32_t miss =
        REXCVAR_GET(ghmetallica_miss_lower) ? std::clamp(REXCVAR_GET(ghmetallica_miss_volume), 0, 100) : 100;
    if (miss > 0) {
      script::TrackReaders();
      summary += " instrument on a miss " + std::to_string(miss) + " %";
    }
    if (!summary.empty()) {
      REXLOG_INFO("[mods]{}", summary);
    }
  });
}

}  // namespace ghmetallica::mods

namespace {

bool WhammySound() {
  static const bool on = REXCVAR_GET(ghmetallica_whammy_sound);
  return on;
}

// The launcher's switch off: never lowered, as at 100 %.
int32_t MissVolume() {
  static const int32_t volume =
      REXCVAR_GET(ghmetallica_miss_lower) ? std::clamp(REXCVAR_GET(ghmetallica_miss_volume), 0, 100) : 100;
  return volume;
}

bool SeeThrough() {
  static const bool see_through = std::clamp(REXCVAR_GET(ghmetallica_highway_opacity), 0, 100) < 100;
  return see_through;
}

uint8_t* GuestBase() {
  auto* kernel = rex::system::kernel_state();
  return kernel && kernel->memory() ? kernel->memory()->virtual_membase() : nullptr;
}

uint32_t Load32(const uint8_t* base, uint32_t address) {
  uint32_t value;
  std::memcpy(&value, base + address, 4);
  return __builtin_bswap32(value);
}

float LoadFloat(const uint8_t* base, uint32_t address) {
  const uint32_t bits = Load32(base, address);
  float value;
  std::memcpy(&value, &bits, 4);
  return value;
}

constexpr uint32_t kMissedNote = 0x8D14D919;            // GuitarEvent_MissedNote
constexpr uint32_t kUnnecessaryNote = 0x1D649F39;       // GuitarEvent_UnnecessaryNote
constexpr uint32_t kEnableHighwayPrepass = 0x5E459291;  // enable_highway_prepass
constexpr uint32_t kScriptName = 216;                   // the running script's name in the interpreter's script object
constexpr uint32_t kEntries = 20;                       // the song player's player entries, 480 bytes each
constexpr uint32_t kEntrySize = 480;
constexpr uint32_t kMode = 4;                           // 4: a face-off or battle, the parts' crossfade table
constexpr uint32_t kRampDownTime = 2012;                // instrument_missed_note_ramp_down_time

// The part of the "on" target a miss leaves in this call (1 = no change), set at the ramp's entry for its store.
thread_local double t_miss_part = 1.0;

std::atomic<int> g_whammy_logged{0};
std::atomic<int> g_miss_logged{0};

}  // namespace

// [[midasm_hook]] 0x823F8BD0 (the entry of sub_823F8BD0, the script function SetViewportProperties: r3 = its params, r4
// = the script), return_on_true: with the highway's opacity below 100, enable_highway_prepass's calls do nothing (r3 =
// 1, done). create_highway_prepass (setup_highway) adds a prepass viewport to bg_viewport that draws a highway-shaped
// model (Props\highway\highway_prepass\highway_prepass.mdl) seen by its own camera, and enable_highway_prepass makes it
// active and stops bg_viewport clearing its buffers: the venue is never drawn under the highway (black behind a
// see-through one). Left as the game's own disable_highway_prepass leaves it (prepasses inactive, buffers cleared), the
// venue is drawn whole and shows through. GH Aerosmith does the same at its create_highway_prepass (local_docs/56).
bool GHMetallicaHighwayPrepassHook(PPCRegister& r3, PPCRegister& r4) {
  if (!SeeThrough()) {
    return false;
  }
  const uint8_t* base = GuestBase();
  if (!base || r4.u32 < 0x10000 || Load32(base, r4.u32 + kScriptName) != kEnableHighwayPrepass) {
    return false;
  }
  static std::atomic<bool> logged{false};
  if (!logged.exchange(true)) {
    REXLOG_INFO("[mods] the highway's cut-out of the venue left out (ghmetallica_highway_opacity)");
  }
  r3.u64 = 1;
  return true;
}

// [[midasm_hook]] 0x821488E0 (sub_82148620, the whammy bar's work on a held sustain: bl sub_820E31A0, the bend into the
// player's stream's pitch): f1 = the pitch (1 - the bar x 0.057, as GH5's and GH Warriors of Rock's).
void GHMetallicaWhammySoundHook(PPCRegister& f1) {
  if (WhammySound()) {
    return;
  }
  if (f1.f64 != 1.0 && g_whammy_logged.fetch_add(1) < 2) {
    REXLOG_INFO("[mods] the whammy's bend {:.3f} held at 1 (ghmetallica_whammy_sound off)", f1.f64);
  }
  f1.f64 = 1.0;
}

// [[midasm_hook]] 0x820E2CC8 (the entry of sub_820E2CC8, the instrument's volume ramp, from UpdateGuitarVolume through
// sub_8218D358): r3 = the song player (0x829445C0), r4 = the player (1-4), r5 = the flag (guitar_volume > 0). The
// player's entry is the song player + 20 + 480 (player - 1): +0 its type (1 guitar, 2 bass or rhythm), +8 the flag the
// last call stored.
void GHMetallicaMissVolumeHook(PPCRegister& r3, PPCRegister& r4, PPCRegister& r5) {
  t_miss_part = 1.0;
  const int32_t volume = MissVolume();
  if (volume <= 0 || (r5.u32 & 0xFF) != 0 || r4.u32 < 1 || r4.u32 > 4) {
    return;
  }
  const uint32_t reader = ghmetallica::script::LastReader();
  if (reader != kMissedNote && reader != kUnnecessaryNote) {
    return;
  }
  uint8_t* base = GuestBase();
  if (!base) {
    return;
  }
  const uint32_t entry = r3.u32 + kEntries + (r4.u32 - 1) * kEntrySize;
  const uint32_t type = Load32(base, entry);
  // Guitar or bass, and on until now: the game's own mute (a Freeplay player sitting out) is not a miss.
  if ((type != 1 && type != 2) || base[entry + 8] == 0) {
    return;
  }
  // A face-off or a battle: the two players' parts through a crossfade table, only 100 % changes it.
  if (Load32(base, r3.u32 + kMode) == 4 && volume < 100) {
    return;
  }
  r5.u64 = 1;
  t_miss_part = volume / 100.0;
  if (g_miss_logged.fetch_add(1) < 4) {
    REXLOG_INFO("[mods] a miss (script {:08X}, player {}): the instrument kept at {} %", reader, r4.u32, volume);
  }
}

// [[midasm_hook]] 0x820E2E44 (sub_820E2CC8, after sub_820E29B8 gave the target): r31 = the song player, f1 = the
// target, f0 = the ramp's time. The target times the part a miss leaves, ramped down in the console's time (the "on"
// target would ramp up).
void GHMetallicaMissVolumeSingleHook(PPCRegister& r31, PPCRegister& f1, PPCRegister& f0) {
  if (t_miss_part >= 1.0) {
    return;
  }
  if (uint8_t* base = GuestBase()) {
    f0.f64 = LoadFloat(base, r31.u32 + kRampDownTime);
  }
  if (g_miss_logged.load() <= 4) {
    REXLOG_INFO("[mods] a miss's target {:.3f} -> {:.3f} in {:.3f} s", f1.f64, f1.f64 * t_miss_part, f0.f64);
  }
  f1.f64 *= t_miss_part;
  t_miss_part = 1.0;
}

// [[midasm_hook]] 0x823F54E8 (the entry of sub_823F54E8, the script function CreateScreenElement: r3 = its params):
// setup_band_hud creating hud_root, the HUD of the layout g_hud_2d_struct_used names (a descinterface, desc 'hud_1g' or
// 'hud_1g1v' with one highway). Right before it is built from the layout (loaded with the zone, so as the console's at
// each song), the layout's g1 group is placed and scaled with the highway (HudMove): its position about the strike
// line's middle (640, 655), its scale the highway's.
void GHMetallicaHudLayoutHook(PPCRegister& r3) {
  using namespace ghmetallica::mods;
  const HudMove move = TheHudMove();
  if (!move.active) {
    return;
  }
  uint8_t* base = GuestBase();
  const uint32_t params = r3.u32;
  if (!base || params < 0x10000 || (params & 3)) {
    return;
  }
  static const uint32_t kId = ghmetallica::script::QbKey("id");
  static const uint32_t kDesc = ghmetallica::script::QbKey("desc");
  static const uint32_t kHudRoot = ghmetallica::script::QbKey("hud_root");
  uint32_t id = 0;
  uint32_t desc = 0;
  uint32_t c = Load32(base, params + 4);
  for (int guard = 0; c >= 0x10000 && !(c & 3) && guard < 64; ++guard, c = Load32(base, c + 12)) {
    const uint32_t name = Load32(base, c + 4);
    if (name == kId && base[c + 2] == 13) id = Load32(base, c + 8);
    if (name == kDesc && base[c + 2] == 3) desc = Load32(base, c + 8);
  }
  if (id != kHudRoot || desc < 0x10000) {
    return;
  }
  std::string layout;
  for (uint32_t i = 0; i < 32 && base[desc + i]; ++i) layout += char(base[desc + i]);
  if (layout != "hud_1g" && layout != "hud_1g1v") {
    return;
  }
  const std::string g1 = "uidesc_" + layout + ".elements.children[0].props.";
  double x = 0.0, y = 0.0, sx = 0.0, rot = 0.0;
  if (!ghmetallica::script::ReadNow(g1 + "pos[0]", x) || !ghmetallica::script::ReadNow(g1 + "pos[1]", y) ||
      !ghmetallica::script::ReadNow(g1 + "scale[0]", sx) || !ghmetallica::script::ReadNow(g1 + "rot_angle", rot)) {
    static std::atomic<bool> logged{false};
    if (!logged.exchange(true)) {
      REXLOG_WARN("[mods] the HUD's layout {} not found: the multiplier stays where the console puts it", layout);
    }
    return;
  }
  // Scaled about the strike line's middle and moved with the edge: the group's place, then turned about the bar's middle
  // (a screen element turns about its position; a negative rot_angle turns counterclockwise on screen, leaning the bar's
  // bottom further right, as the meter's own -25 does).
  const double at_x = 640.0 + move.scale * (kHudGroupX + move.shift - 640.0);
  const double at_y = kPlayline + move.scale * (kHudGroupY - kPlayline);
  const double a = move.lean * 3.14159265358979323846 / 180.0;
  const double turned_x = kHudBarX * std::cos(a) + kHudBarY * std::sin(a);
  const double turned_y = -kHudBarX * std::sin(a) + kHudBarY * std::cos(a);
  const double to_x = at_x + move.scale * (kHudBarX - turned_x);
  const double to_y = at_y + move.scale * (kHudBarY - turned_y);
  const double to_rot = -move.lean;
  if (std::abs(x - to_x) < 0.01 && std::abs(y - to_y) < 0.01 && std::abs(sx - move.scale) < 0.001 &&
      std::abs(rot - to_rot) < 0.001) {
    return;  // already moved (the zone kept from the last song)
  }
  if (std::abs(x - kHudGroupX) > 0.01 || std::abs(y - kHudGroupY) > 0.01 || std::abs(sx - 1.0) > 0.001 ||
      std::abs(rot) > 0.001) {
    static std::atomic<bool> logged{false};
    if (!logged.exchange(true)) {
      REXLOG_WARN("[mods] the HUD's group g1 at ({:.1f}, {:.1f}) scale {:.2f} turned {:.2f}, not the console's: left as "
                  "it is",
                  x, y, sx, rot);
    }
    return;
  }
  ghmetallica::script::SetNow(g1 + "pos[0]", to_x);
  ghmetallica::script::SetNow(g1 + "pos[1]", to_y);
  ghmetallica::script::SetNow(g1 + "scale[0]", move.scale);
  ghmetallica::script::SetNow(g1 + "scale[1]", move.scale);
  ghmetallica::script::SetNow(g1 + "rot_angle", to_rot);
  static std::atomic<int> logged{0};
  if (logged.fetch_add(1) < 2) {
    REXLOG_INFO("[mods] the HUD ({}) with the highway: the multiplier's group (592, 350) -> ({:.1f}, {:.1f}), scale "
                "{:.2f}, turned {:.2f} degrees",
                layout, to_x, to_y, move.scale, to_rot);
  }
}
