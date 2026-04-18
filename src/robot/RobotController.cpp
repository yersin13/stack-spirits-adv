#include "RobotController.h"

RobotController::RobotController(FaceManager& faceManager) : face(faceManager) {
}

void RobotController::begin() {
  changeState(RobotState::Idle);
}

void RobotController::update() {
  unsigned long now = millis();

  if (currentState == RobotState::Idle) {
    if (now - lastIdleAction >= 3000) {
      lastIdleAction = now;
      Serial.println("[MOTION] small glance");
    }
  }

  if (currentState == RobotState::Greeting) {
    if (now - stateStart >= 2000) {
      changeState(RobotState::Idle);
    }
  }

  if (currentState == RobotState::Thinking) {
    if (now - stateStart >= 3000) {
      changeState(RobotState::Idle);
    }
  }
}

void RobotController::triggerGreeting() {
  changeState(RobotState::Greeting);
}

void RobotController::triggerThinking() {
  changeState(RobotState::Thinking);
}

void RobotController::triggerSleeping() {
  changeState(RobotState::Sleeping);
}

void RobotController::changeState(RobotState newState) {
  currentState = newState;
  stateStart = millis();

  Serial.print("[STATE] ");
  Serial.println(stateToString(currentState));

  face.showStatusText(stateToString(currentState));

  switch (currentState) {
    case RobotState::Idle:
      face.showExpression(FaceExpression::Idle);
      break;

    case RobotState::Greeting:
      face.showExpression(FaceExpression::Happy);
      Serial.println("[MOTION] nod");
      Serial.println("[AUDIO] Hello!");
      break;

    case RobotState::Thinking:
      face.showExpression(FaceExpression::Curious);
      Serial.println("[MOTION] look up");
      break;

    case RobotState::Sleeping:
      face.showExpression(FaceExpression::Sleepy);
      Serial.println("[MOTION] slow droop");
      break;
  }
}

const char* RobotController::stateToString(RobotState state) {
  switch (state) {
    case RobotState::Idle: return "Idle";
    case RobotState::Greeting: return "Greeting";
    case RobotState::Thinking: return "Thinking";
    case RobotState::Sleeping: return "Sleeping";
    default: return "Unknown";
  }
}

const char* RobotController::currentExpressionToString() const {
  switch (currentState) {
    case RobotState::Idle: return "Idle";
    case RobotState::Greeting: return "Happy";
    case RobotState::Thinking: return "Curious";
    case RobotState::Sleeping: return "Sleepy";
    default: return "Idle";
  }
}

void RobotController::sendSimulatorState() {
  Serial.print("{");
  Serial.print("\"state\":\"");
  Serial.print(stateToString(currentState));
  Serial.print("\",");

  Serial.print("\"expression\":\"");
  Serial.print(currentExpressionToString());
  Serial.print("\",");

  Serial.print("\"statusText\":\"");
  Serial.print(stateToString(currentState));
  Serial.print("\",");

  Serial.print("\"uptime\":");
  Serial.print(millis());
  Serial.println("}");
}