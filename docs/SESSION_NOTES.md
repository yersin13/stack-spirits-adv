# Session Notes

This file is a lightweight working memory for short notes between sessions.

## Current Status

- Repo has been created and pushed to GitHub
- Base project snapshot is established
- `README.md`, roadmap, and session continuity docs were committed
- Phase 1 foundation has been implemented and builds successfully
- Follow-up enhancement pass is implemented and builds successfully
- New core modules added:
  - `CharacterProfile`
  - `MoodEngine`
  - `BehaviorEngine`
- New experience modules added:
  - `CharacterDialogue`
  - `SoundManager`
- Sound is now disabled by default via `STACK_SPIRITS_ENABLE_SOUND=0`
- Mic-reactive listening has been parked and is disabled by default via `STACK_SPIRITS_ENABLE_MIC_REACTIVE=0`
- Behavior/dialogue polish pass added:
  - more idle scene variety
  - contextual dialogue using boot/interactions/favorite character
- Calmer presentation pass added:
  - less chatty wording
  - idle behaviors update status text less often
  - direct expression labels are preserved instead of being replaced by generic text
  - idle pacing has been slowed down to feel less busy
  - most ambient idle actions now stay visual instead of constantly changing status text
  - main menu wording now uses `Characters` instead of `Spirits`
  - quieter internal snapshot layer for future simulator/Stack-chan reuse
- Character tuning and polish passes added:
  - angry/sad render inversion fixed at the display layer
  - idle behavior is now weighted by each character's traits
  - Totoro, Calcifer, and Heen expressions were refined
  - status footer treatment was improved on selected skins
- Menu/settings polish added:
  - `Actions` menu naming replaces `Robot`
  - `Preview` / `Think` / `Rest` wording is cleaner
  - blink rate displays in seconds instead of raw milliseconds
  - persisted display settings are clamped on load
- Settings refinement added:
  - `Reset Display` action restores brightness/motion/blink defaults
  - `Reset Stats` clears boots/interactions/usage tracking
- Portability pass added:
  - `CharacterOutputRouter` now separates character intent from direct face/expression/sound wiring
  - `RobotController` is less coupled to Cardputer-specific output paths
- Input portability pass added:
  - `InputEvent` now represents higher-level user intent
  - `InputHandler` can emit hardware-agnostic input events
  - `MenuOS` can consume intent events instead of depending only on raw keys
- Command portability pass added:
  - `CharacterCommand` now represents reusable robot actions
  - `MenuOS` routes robot actions through the command layer instead of one-off direct calls
- Core portability pass added:
  - `CharacterCore` now centralizes behavior/state/mood/profile logic
  - `RobotController` is thinner and more orchestration-focused
- Ambient enhancement experiment was rolled back from active runtime:
  - `AmbientListener` files remain in the repo for later investigation
  - live mic polling caused periodic screen/audio glitches on device
  - feature should stay disabled unless explicitly revisited
- These are now integrated with:
  - `RobotController`
  - `ExpressionEngine`
  - `MenuOS`
  - `Settings`

## Next Task

Test the current stable baseline on device:

- confirm behavior pacing feels right across characters
- decide whether dialogue/status output needs any further trimming
- decide whether audio should stay parked for now
- decide when to branch into explicit Stack-chan adaptation work

## Resume Prompt

Use:

`Please read README.md, docs/ROADMAP.md, and docs/SESSION_NOTES.md, then continue from the current stable Cardputer baseline.`
