#pragma once

#include <Arduino.h>
#include "RobotState.h"
#include "../ui/FaceManager.h"

class RobotController {
public:
  RobotController(FaceManager& faceManager);

  void begin();
  void update();

  void triggerGreeting();
  void triggerThinking();
  void triggerSleeping();

  void changeState(RobotState newState);
  const char* stateToString(RobotState state);
  const char* currentExpressionToString() const;
  void sendSimulatorState();

private:
  FaceManager& face;
  RobotState currentState = RobotState::Idle;
  unsigned long stateStart = 0;
  unsigned long lastIdleAction = 0;
};