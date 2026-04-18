#include "RobotController.h"

RobotController::RobotController(FaceManager& faceManager, ExpressionEngine& engine)
  : face(faceManager), expressions(engine) {}

void RobotController::begin() {
  changeState(RobotState::Idle);
}

void RobotController::update() {
  const unsigned long now = millis();

  if (currentState == RobotState::Idle) {
    if (now - lastIdleAnim >= 3000) {
      lastIdleAnim = now;
      Serial.println("[MOTION] small glance");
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
  expressions.setOverride(FaceExpression::Sleepy, 0);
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
      Serial.println("[MOTION] nod");
      Serial.println("[AUDIO] Hello!");
      break;
    case RobotState::Thinking:
      Serial.println("[MOTION] look up");
      break;
    default: break;
  }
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
