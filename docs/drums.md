# Drums on the keyboard or a controller, five or four lanes

**Status: added (2026-11-11), launcher 3.19.1:** Controls → a controller or Keyboard and mouse → Instrument: Drums, then
Drum kit: 5 lanes (Guitar Hero) or 4 lanes (Rock Band). Not yet played through a song with them.

**2026-11-27: five lanes fixed** (`src/drums.cpp`, GH Warriors of Rock's fix; local_docs/56): a kit chosen as five lanes
played on four, whatever the launcher said (found in GH Warriors of Rock, whose code is the same; not yet seen here).

## How the game tells the kits apart

The game asks each controller's kind with `XInputGetCapabilities` (`sub_8239D688`): subtype 8 is a drum kit, its
type 11, and bit 0 of its capability flags is kept as 128 at +216 of the port. At each state read (`sub_8239D890`)
a kit becomes type 10, Guitar Hero's five-lane kit, only while it holds L3 (the buttons are packed there PS2-style and
active-low: 0x200 is L3, which the first reading of this note took for RB) and has no flag: a Guitar Hero kit's own
sign. The keyboard, a controller as drums, a Rock Band kit or a MIDI adapter never hold it, so they stayed 11. `UseFourLaneHighway`
(`sub_82189AA0` / `sub_82189930`) plays type 11 on the game's own four-lane highway (`four_lane_highway`, its 4-lane
gems and HUD), as a Rock Band kit did on the console. The pads come from B (red), Y (yellow), X (blue) and A (green),
the orange cymbal from RB on five lanes only (`sub_82148980`), the kick pedal from LB; Star Power on Back.

## What the port does

- `src/drums.cpp` (`GHMetallicaDrumKitLanesHook`, `0x8239DBE0`): a kit without the four-lane flag becomes type 10 at its
  first read, for good. The log says `[drums] slot N: a drum kit on five lanes` once per slot.
  `ghmetallica_drum_kit_five_lanes = false` gives the game's own test back.

- The SDK's `gamepad_device_subtypes` (change 87) takes capability flags after the subtype: `keyboard=8` is a
  five-lane kit, `keyboard=8:1` a four-lane one; a controller by its serial number or GUID the same.
- The launcher's Instrument row writes it (Guitar, Drums, Vocals), and its Drum kit row the lanes. A real drum kit
  gets the Drum kit row too (4 lanes names it with `8:1`).
- The keyboard has drum keys of its own (the guitar's stay as they were): five lanes D red, F yellow, J blue,
  K orange, L green, Space the kick, Backspace Star Power; four lanes K green and no orange. The menus keep the
  guitar's keys (arrows, Enter).

## Turning it off

Instrument: Guitar (the entry leaves `gamepad_device_subtypes`).
