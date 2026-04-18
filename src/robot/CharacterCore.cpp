#include "CharacterCore.h"

void CharacterCore::begin() {
  currentProfile = CharacterProfile::forSkinIndex(0);
  mood.begin(currentProfile);
  behavior.begin(currentProfile);
  mood.onEvent(MoodEvent::Boot);
  currentState = RobotState::Idle;
  stateStart = millis();
}

CharacterReaction CharacterCore::update(unsigned long now) {
  CharacterReaction reaction;
  mood.update(now);

  if (currentState == RobotState::Idle) {
    const BehaviorAction action = behavior.update(now, mood);
    if (action.trigger) {
      mood.onEvent(MoodEvent::IdlePulse);
      reaction.hasIntent = true;
      reaction.intent.setOverrideExpression = true;
      reaction.intent.overrideExpression = action.expression;
      reaction.intent.overrideDurationMs = static_cast<int>(action.durationMs);
      reaction.intent.playSound = true;
      reaction.intent.soundCue = SoundCue::IdleAction;
      reaction.action = action;
      reaction.hasDialogue =
        action.scene == BehaviorScene::MoodPulse ||
        action.scene == BehaviorScene::RestPause ||
        action.scene == BehaviorScene::FavoredPulse;
      reaction.dialogueEvent = DialogueEvent::IdleAction;
      reaction.recordInteraction = action.playful;
      reaction.logBehavior = true;
      reaction.logLabel = action.status != nullptr ? action.status : "Idle pulse";
      return reaction;
    }
  }

  if ((currentState == RobotState::Happy || currentState == RobotState::Listening) &&
      (now - stateStart >= 2000)) {
    return changeState(RobotState::Idle, now);
  }
  if (currentState == RobotState::Thinking && (now - stateStart >= 3000)) {
    return changeState(RobotState::Idle, now);
  }
  if (currentState == RobotState::Speaking && (now - stateStart >= 4000)) {
    return changeState(RobotState::Idle, now);
  }

  return reaction;
}

CharacterReaction CharacterCore::execute(const CharacterCommand& command) {
  const unsigned long now = millis();
  CharacterReaction reaction;

  switch (command.type) {
    case CharacterCommandType::Greeting:
      return changeState(RobotState::Happy, now);

    case CharacterCommandType::Listening:
      return changeState(RobotState::Listening, now);

    case CharacterCommandType::Thinking:
      return changeState(RobotState::Thinking, now);

    case CharacterCommandType::Sleeping:
      mood.onEvent(MoodEvent::SleepingStarted);
      reaction.hasIntent = true;
      reaction.intent.setOverrideExpression = true;
      reaction.intent.overrideExpression = FaceExpression::Sleepy;
      reaction.intent.overrideDurationMs = 0;
      reaction.intent.playSound = true;
      reaction.intent.soundCue = SoundCue::Sleeping;
      reaction.hasDialogue = true;
      reaction.dialogueEvent = DialogueEvent::Sleeping;
      reaction.recordInteraction = true;
      return reaction;

    case CharacterCommandType::DirectExpression:
      mood.onEvent(MoodEvent::DirectExpression);
      reaction.hasIntent = true;
      reaction.intent.setIdleExpression = true;
      reaction.intent.idleExpression = mood.currentIdleExpression();
      reaction.intent.playSound = true;
      reaction.intent.soundCue = SoundCue::DirectExpression;
      reaction.recordInteraction = true;
      return reaction;

    case CharacterCommandType::MenuOpened:
      reaction.hasIntent = true;
      reaction.intent.playSound = true;
      reaction.intent.soundCue = SoundCue::MenuOpen;
      return reaction;

    case CharacterCommandType::MenuClosed:
      reaction.hasIntent = true;
      reaction.intent.playSound = true;
      reaction.intent.soundCue = SoundCue::MenuClose;
      return reaction;

    case CharacterCommandType::SetCharacter:
      if (command.value >= 0) {
        currentProfile = CharacterProfile::forSkinIndex(command.value);
        mood.setProfile(currentProfile);
        mood.onEvent(MoodEvent::CharacterChanged);
        behavior.setProfile(currentProfile);
        reaction.hasIntent = true;
        reaction.intent.setIdleExpression = true;
        reaction.intent.idleExpression = mood.currentIdleExpression();
        reaction.intent.playSound = true;
        reaction.intent.soundCue = SoundCue::CharacterChanged;
        reaction.hasDialogue = true;
        reaction.dialogueEvent = DialogueEvent::CharacterChanged;
      }
      return reaction;

    case CharacterCommandType::SendState:
    case CharacterCommandType::None:
    default:
      return reaction;
  }
}

CharacterReaction CharacterCore::setState(RobotState newState) {
  return changeState(newState, millis());
}

const char* CharacterCore::stateLabel() const {
  switch (currentState) {
    case RobotState::Idle:      return "Idle";
    case RobotState::Listening: return "Listening";
    case RobotState::Thinking:  return "Thinking";
    case RobotState::Speaking:  return "Speaking";
    case RobotState::Error:     return "Error";
    case RobotState::Happy:     return "Happy";
    case RobotState::Sad:       return "Sad";
    default:                    return "Unknown";
  }
}

CharacterReaction CharacterCore::changeState(RobotState newState, unsigned long now) {
  currentState = newState;
  stateStart = now;

  CharacterReaction reaction;
  reaction.hasIntent = true;
  reaction.intent.setStatus = true;
  reaction.intent.statusText = stateLabel();

  switch (currentState) {
    case RobotState::Happy:
      mood.onEvent(MoodEvent::Greeting);
      reaction.intent.playSound = true;
      reaction.intent.soundCue = SoundCue::Greeting;
      reaction.hasDialogue = true;
      reaction.dialogueEvent = DialogueEvent::Greeting;
      reaction.recordInteraction = true;
      break;
    case RobotState::Listening:
      reaction.recordInteraction = true;
      break;
    case RobotState::Thinking:
      mood.onEvent(MoodEvent::ThinkingStarted);
      reaction.intent.playSound = true;
      reaction.intent.soundCue = SoundCue::Thinking;
      reaction.hasDialogue = true;
      reaction.dialogueEvent = DialogueEvent::Thinking;
      reaction.recordInteraction = true;
      break;
    default:
      break;
  }

  reaction.intent.setIdleExpression = true;
  reaction.intent.idleExpression = mood.currentIdleExpression();
  return reaction;
}
