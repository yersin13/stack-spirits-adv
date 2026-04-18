#pragma once

#include <Arduino.h>
#include "RobotState.h"
#include "ExpressionEngine.h"
#include "../ui/FaceManager.h"

class RobotController {
public:
  RobotController(FaceManager& faceManager, ExpressionEngine& engine);

  void begin();
  void update();

  void triggerGreeting();
  void triggerThinking();
  void triggerSleeping();

  void changeState(RobotState newState);
  const char* stateToString(RobotState state) const;
  void sendSimulatorState();

private:
  FaceManager&     face;
  ExpressionEngine& expressions;
  RobotState       currentState = RobotState::Idle;
  unsigned long    stateStart   = 0;
  unsigned long    lastIdleAnim = 0;
};
