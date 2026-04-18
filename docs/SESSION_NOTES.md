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
- Behavior/dialogue polish pass added:
  - more idle scene variety
  - contextual dialogue using boot/interactions/favorite character
- Calmer presentation pass added:
  - less chatty wording
  - idle behaviors update status text less often
  - quieter internal snapshot layer for future simulator/Stack-chan reuse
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
- Ambient enhancement pass added:
  - `AmbientListener` uses the Cardputer mic for subtle reactive listening
  - ambient sound can trigger a brief `Listening` state with cooldowns
  - controlled by `STACK_SPIRITS_ENABLE_MIC_REACTIVE`
- These are now integrated with:
  - `RobotController`
  - `ExpressionEngine`
  - `MenuOS`
  - `Settings`

## Next Task

Refine the new behavior/audio/memory stack:

- improve idle-action variety and timing
- add richer status/dialogue phrasing
- consider microphone/reactive listening hooks
- decide how much memory should be persisted versus session-only
- prepare cleaner hardware abstraction for later Stack-chan migration
- keep the UX calm and avoid over-stylized dialogue

Then move toward Phase 2:

- richer contextual reactions
- on-device interaction polish
- companion-like responsiveness

## Resume Prompt

Use:

`Please read README.md, docs/ROADMAP.md, and docs/SESSION_NOTES.md, then continue Phase 1 implementation.`
