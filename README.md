# Stack Spirits Advanced

`Stack Spirits Advanced` is a PlatformIO project for the `M5Cardputer` / `ESP32-S3` that turns the device into a compact expressive character interface with multiple selectable characters, animated face states, a keyboard-driven menu, and persistent settings.

This repository now serves as a stable Cardputer enhancement baseline and a future-facing behavior testbed for later `Stack-chan` work.

Project planning and session continuity live in:

- [docs/ROADMAP.md](docs/ROADMAP.md)
- [docs/SESSION_NOTES.md](docs/SESSION_NOTES.md)

## Current Features

- Multiple selectable characters/skins: `Luna`, `Totoro`, `Jiji`, `Calcifer`, and `Heen`
- Animated face expressions with idle motion, blinking, gaze shifts, and status text
- Character-weighted idle behavior so each character feels a bit more distinct
- Keyboard shortcuts for quick emotion changes
- Overlay menu for character selection, expressions, actions, and settings
- Saved preferences for active skin, brightness, animation speed, and blink rate
- Basic robot state flow for idle, happy, thinking, speaking, sleeping, and simulator output
- Usage memory for boot count, interaction count, and character preference tracking
- Settings reset actions for display tuning and usage stats

## Current Status

The project is currently in a solid `safe v1` state on Cardputer:

- behavior foundation is in place
- portability seams for future Stack-chan work are in place
- visual and menu polish passes have been completed
- sound is present in code but disabled by default
- mic-reactive behavior was tested and parked after causing device glitches

## Hardware Target

- `M5Cardputer`
- `ESP32-S3`
- Arduino framework through `PlatformIO`

## Dependencies

Defined in [platformio.ini](platformio.ini):

- `m5stack/M5Unified`
- `m5stack/M5Cardputer`

## Build And Upload

Use PlatformIO from VS Code or the CLI:

```powershell
pio run
pio run -t upload
pio device monitor -b 115200
```

## Controls

### Quick Shortcuts

- `1`-`5`: switch characters
- `` ` `` or `Tab`: open/close menu
- `I`: idle
- `H`: happy
- `C`: curious
- `S`: surprised
- `E` or `Y`: sleepy
- `R`: scared
- `A`: angry
- `D`: sad
- `M`: mischief
- `N`: confused
- `F`: focused

### Menu Navigation

- `;` or `W`: move up
- `.` or `X`: move down
- `Enter` or `Space`: select
- `Backspace`: go back

## Project Structure

```text
src/
  input/       Keyboard handling
  robot/       Robot state and expression engine
  settings/    Persistent preferences
  ui/          Face manager, menu, expressions, skins, sprites
```

## Current App Flow

The main loop currently runs in this order:

```cpp
input.update();
robot.update();
expressions.update(face);
face.update();
menu.update();
```

That keeps input responsive, updates robot state, applies expression logic, redraws the face, and finally draws the menu overlay on top.

## Roadmap Direction

This repo is intended to evolve into a richer character platform and Stack-chan prototyping base. Likely next areas include:

- on-device tuning based on testing
- more refined animation and mood transitions
- safer audio design revisited later
- more polished skins and visual effects
- future Stack-chan adaptation once the Cardputer behavior baseline feels right

## Repository

GitHub: `https://github.com/yersin13/stack-spirits-adv`
