# Stack Spirits Advanced

`Stack Spirits Advanced` is a PlatformIO project for the `M5Cardputer` / `ESP32-S3` that turns the device into a small expressive character interface with multiple spirits, animated face states, a keyboard-driven menu, and persistent settings.

This repository is the base we will build from as we add new enhancements, behaviors, visuals, and interaction features.

Project planning and session continuity live in:

- [docs/ROADMAP.md](docs/ROADMAP.md)
- [docs/SESSION_NOTES.md](docs/SESSION_NOTES.md)

## Current Features

- Multiple selectable spirits/skins: `Luna`, `Totoro`, `Jiji`, `Calcifer`, and `Heen`
- Animated face expressions with idle motion, blinking, gaze shifts, and status text
- Keyboard shortcuts for quick emotion changes
- Overlay menu for spirit selection, expressions, robot actions, and settings
- Saved preferences for active skin, brightness, animation speed, and blink rate
- Basic robot state flow for idle, happy, thinking, speaking, sleeping, and simulator output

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

- `1`-`5`: switch spirits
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

This repo is intended to evolve into a richer character platform. Likely next areas include:

- better animation and mood transitions
- more robot behaviors and interaction states
- audio, dialogue, or simulator integration
- more polished skins and visual effects
- cleaner architecture for adding future spirits and features

## Repository

GitHub: `https://github.com/yersin13/stack-spirits-adv`
