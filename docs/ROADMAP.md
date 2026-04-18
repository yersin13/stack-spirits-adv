# Stack Spirits Advanced Roadmap

This document is the persistent project memory for the direction of this repository.

If a future chat starts without context, use this file first to recover the intended direction, priorities, and current implementation plan.

## Project Intent

This project is not just a Cardputer face demo.

It is a `Cardputer-based character behavior prototyping platform` that we can use now to test interaction ideas, mood systems, sound, and behavior logic before moving those ideas to future `Stack-chan` hardware.

The Cardputer is the fast iteration device.
Stack-chan is the future embodied target.

## Product Direction

Preferred framing:

- character platform
- companion behavior prototype
- Stack-chan interaction testbed

Avoid overcommitting to supernatural wording like `spirits` in the product direction unless needed for compatibility with older naming.

`Spirits` may remain in older code, repo naming, or menus for now, but the long-term direction should favor:

- `characters`
- `companions`
- `personas`

## Core Principles

- Build features on Cardputer that will transfer well later to Stack-chan
- Keep behavior logic hardware-agnostic where possible
- Separate intent from hardware implementation
- Prefer incremental phases over one large refactor
- Keep the system expressive, character-driven, and extensible

## Long-Term Vision

The project should evolve toward:

- multiple characters with distinct personalities
- mood-driven behavior and reactions
- sound and voice-like feedback
- memory and persistence
- event-based behavior
- portable architecture for later Stack-chan adaptation

## Phase Plan

### Phase 1: Foundation

Goal:
Create portable character logic that can drive behavior beyond simple manual expression switching.

Target additions:

- `CharacterProfile`
- `MoodEngine`
- `BehaviorEngine`
- event/reaction scaffolding
- integration with current `RobotController` and `ExpressionEngine`

Expected outcome:

- idle behavior feels more alive
- personalities can begin to diverge
- mood can affect expression decisions
- architecture is set up for future audio and memory work

### Phase 2: Cardputer Interaction Layer

Goal:
Use the current hardware better without locking the design to Cardputer forever.

Target additions:

- better contextual reactions to key input
- richer idle timing and autonomous behaviors
- short status/dialogue hooks
- more polished on-device interaction loops

Expected outcome:

- the character feels responsive and alive
- the device starts feeling like a companion, not just a menu demo

### Phase 3: Audio Layer

Goal:
Add sound as part of character expression.

Target additions:

- `SoundManager`
- simple tone-based cues first
- per-character sound signatures
- event-driven sound feedback

Expected outcome:

- boot, menu, thinking, happy, sleepy, and warning sounds
- stronger perceived personality

### Phase 4: Memory And Personality Growth

Goal:
Create continuity across sessions.

Target additions:

- interaction counters
- session persistence
- favorite character tracking
- mood persistence or drift
- return/welcome-back behavior

Expected outcome:

- the device remembers the user
- character attachment becomes stronger

### Phase 5: Portability For Stack-chan

Goal:
Prepare for migration from Cardputer prototype to Stack-chan implementation.

Target additions:

- hardware adapter boundaries
- behavior intents abstracted from rendering
- output intents for expression, sound, and later motion
- input intents abstracted from keyboard-only interaction

Expected outcome:

- easier reuse of core logic on future hardware

## What To Prioritize

Highest-value work:

1. portable behavior logic
2. mood/personality systems
3. sound hooks
4. memory/persistence
5. Stack-chan-friendly abstractions

## What To Avoid

- giant all-at-once rewrites
- Cardputer-only gimmicks that do not transfer
- overbuilding lore/naming the user does not actually like
- tight coupling between behavior logic and device-specific APIs

## Current Milestone

The repo now has a stable Cardputer enhancement baseline with these major pieces in place:

- `CharacterProfile`
- `MoodEngine`
- `BehaviorEngine`
- `CharacterDialogue`
- `SoundManager` scaffold
- `CharacterOutputRouter`
- `InputEvent`
- `CharacterCommand`
- `RobotSnapshot`
- `CharacterCore`

The current implementation has also received:

- calmer idle pacing
- character-weighted idle behavior
- visual polish across multiple skins
- menu/settings cleanup
- settings reset actions

## Current Decision

The next work should not be another large architecture push.

The agreed direction now is:

`Test the current Cardputer baseline, tune what feels off, and only then choose the next major feature area.`

Likely next feature branches:

- revisit audio later with more intentional character-aligned design
- expand behavior/dialogue only if testing shows it is needed
- start explicit Stack-chan adaptation once the Cardputer baseline feels stable

## How To Resume In A Future Chat

If context is lost, say something like:

`Read README.md, docs/ROADMAP.md, and docs/SESSION_NOTES.md, then continue from the current safe Cardputer baseline. Focus on testing, tuning, and choosing the next feature area.`

That should be enough to recover direction quickly.
