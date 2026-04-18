#include "RobotController.h"

RobotController::RobotController(FaceManager& faceManager, ExpressionEngine& engine, Settings& appSettings)
  : face(faceManager), expressions(engine), settings(appSettings) {}

void RobotController::begin() {
  settings.recordBoot();
  mood.begin(profile);
  behavior.begin(profile);
  sound.begin();
  mood.onEvent(MoodEvent::Boot);
  expressions.setIdleExpression(mood.currentIdleExpression());
  changeState(RobotState::Idle);
  showCharacterLine(DialogueEvent::Boot);
  sound.play(SoundCue::Boot, profile);
}

void RobotController::update() {
  const unsigned long now = millis();
  mood.update(now);
  expressions.setIdleExpression(mood.currentIdleExpression());

  if (currentState == RobotState::Idle) {
    const BehaviorAction action = behavior.update(now, mood);
    if (action.trigger) {
      mood.onEvent(MoodEvent::IdlePulse);
      expressions.setOverride(action.expression, static_cast<int>(action.durationMs));
      if (shouldShowIdleLine(action)) {
        showCharacterLine(DialogueEvent::IdleAction, &action);
      }
      if (action.playful) {
        settings.recordInteraction(settings.activeSkin);
      }
      sound.play(SoundCue::IdleAction, profile);
      Serial.print("[BEHAVIOR] ");
      Serial.println(action.status != nullptr ? action.status : "Idle pulse");
    }
  }

  if (currentState == RobotState::Happy || currentState == RobotState::Listening) {
    if (now - stateStart >= 2000) changeState(RobotState::Idle);
  }
  if (currentState == RobotState::Thinking) {
    if (now - stateStart >= 3000) changeState(RobotState::Idle);
  }
  if (currentState == RobotState::Speaking) {
    if (now - stateStart >= 4000) changeState(RobotState::Idle);
  }
}

void RobotController::triggerGreeting() { changeState(RobotState::Happy); }
void RobotController::triggerThinking() { changeState(RobotState::Thinking); }
void RobotController::triggerSleeping() {
  mood.onEvent(MoodEvent::SleepingStarted);
  expressions.setOverride(FaceExpression::Sleepy, 0);
  settings.recordInteraction(settings.activeSkin);
  showCharacterLine(DialogueEvent::Sleeping);
  sound.play(SoundCue::Sleeping, profile);
}

void RobotController::setCharacterBySkin(int skinIndex) {
  profile = CharacterProfile::forSkinIndex(skinIndex);
  settings.recordCharacterSwitch(skinIndex);
  mood.setProfile(profile);
  mood.onEvent(MoodEvent::CharacterChanged);
  behavior.setProfile(profile);
  expressions.setIdleExpression(mood.currentIdleExpression());
  showCharacterLine(DialogueEvent::CharacterChanged);
  sound.play(SoundCue::CharacterChanged, profile);

  Serial.print("[CHARACTER] ");
  Serial.print(profile.name);
  Serial.print(" mood=");
  Serial.println(mood.moodLabel());
}

void RobotController::notifyDirectExpression() {
  mood.onEvent(MoodEvent::DirectExpression);
  expressions.setIdleExpression(mood.currentIdleExpression());
  settings.recordInteraction(settings.activeSkin);
  showCharacterLine(DialogueEvent::DirectExpression);
  sound.play(SoundCue::DirectExpression, profile);
}

void RobotController::notifyMenuOpened() {
  sound.play(SoundCue::MenuOpen, profile);
}

void RobotController::notifyMenuClosed() {
  sound.play(SoundCue::MenuClose, profile);
}

void RobotController::changeState(RobotState newState) {
  currentState = newState;
  stateStart   = millis();

  Serial.print("[STATE] ");
  Serial.println(stateToString(currentState));

  face.showStatusText(stateToString(currentState));
  expressions.setState(currentState);

  switch (currentState) {
    case RobotState::Happy:
      mood.onEvent(MoodEvent::Greeting);
      settings.recordInteraction(settings.activeSkin);
      showCharacterLine(DialogueEvent::Greeting);
      sound.play(SoundCue::Greeting, profile);
      Serial.println("[MOTION] nod");
      Serial.println("[AUDIO] Hello!");
      break;
    case RobotState::Thinking:
      mood.onEvent(MoodEvent::ThinkingStarted);
      settings.recordInteraction(settings.activeSkin);
      showCharacterLine(DialogueEvent::Thinking);
      sound.play(SoundCue::Thinking, profile);
      Serial.println("[MOTION] look up");
      break;
    default: break;
  }

  expressions.setIdleExpression(mood.currentIdleExpression());
}

const char* RobotController::stateToString(RobotState state) const {
  switch (state) {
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

RobotSnapshot RobotController::snapshot() const {
  RobotSnapshot data;
  data.state = currentState;
  data.stateLabel = stateToString(currentState);
  data.moodLabel = mood.moodLabel();
  data.characterName = profile.name;
  data.uptimeMs = millis();
  data.bootCount = settings.bootCount;
  data.interactionCount = settings.interactionCount;
  data.favoriteCharacter = (settings.currentFavoriteSkin() == settings.activeSkin);
  return data;
}

void RobotController::sendSimulatorState() {
  const RobotSnapshot data = snapshot();
  Serial.print("{\"state\":\"");
  Serial.print(data.stateLabel);
  Serial.print("\",\"uptime\":");
  Serial.print(data.uptimeMs);
  Serial.print(",\"mood\":\"");
  Serial.print(data.moodLabel);
  Serial.print("\",\"character\":\"");
  Serial.print(data.characterName);
  Serial.print("\",\"boots\":");
  Serial.print(data.bootCount);
  Serial.print("\",\"interactions\":");
  Serial.print(data.interactionCount);
  Serial.print(",\"favorite\":");
  Serial.print(data.favoriteCharacter ? "true" : "false");
  Serial.println("}");
}

void RobotController::showCharacterLine(DialogueEvent event, const BehaviorAction* action) {
  face.showStatusText(CharacterDialogue::lineForEvent(profile, event, mood, dialogueContext(), action));
}

bool RobotController::shouldShowIdleLine(const BehaviorAction& action) const {
  switch (action.scene) {
    case BehaviorScene::MoodPulse:
    case BehaviorScene::RestPause:
    case BehaviorScene::FavoredPulse:
      return true;
    default:
      return false;
  }
}

DialogueContext RobotController::dialogueContext() const {
  DialogueContext context;
  context.bootCount = settings.bootCount;
  context.interactionCount = settings.interactionCount;
  context.favoriteCharacter = (settings.currentFavoriteSkin() == settings.activeSkin);
  return context;
}
