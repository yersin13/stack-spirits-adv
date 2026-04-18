#include "RobotController.h"

RobotController::RobotController(FaceManager& faceManager, ExpressionEngine& engine)
  : face(faceManager), expressions(engine) {}

void RobotController::begin() {
  mood.begin(profile);
  behavior.begin(profile);
  mood.onEvent(MoodEvent::Boot);
  expressions.setIdleExpression(mood.currentIdleExpression());
  changeState(RobotState::Idle);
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
      if (action.status != nullptr) {
        face.showStatusText(action.status);
      }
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
  face.showStatusText("Sleepy");
}

void RobotController::setCharacterBySkin(int skinIndex) {
  profile = CharacterProfile::forSkinIndex(skinIndex);
  mood.setProfile(profile);
  mood.onEvent(MoodEvent::CharacterChanged);
  behavior.setProfile(profile);
  expressions.setIdleExpression(mood.currentIdleExpression());

  Serial.print("[CHARACTER] ");
  Serial.print(profile.name);
  Serial.print(" mood=");
  Serial.println(mood.moodLabel());
}

void RobotController::notifyDirectExpression() {
  mood.onEvent(MoodEvent::DirectExpression);
  expressions.setIdleExpression(mood.currentIdleExpression());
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
      Serial.println("[MOTION] nod");
      Serial.println("[AUDIO] Hello!");
      break;
    case RobotState::Thinking:
      mood.onEvent(MoodEvent::ThinkingStarted);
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

void RobotController::sendSimulatorState() {
  Serial.print("{\"state\":\"");
  Serial.print(stateToString(currentState));
  Serial.print("\",\"uptime\":");
  Serial.print(millis());
  Serial.println("}");
}
