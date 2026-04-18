#pragma once

#include <Arduino.h>
#include "RobotState.h"
#include "ExpressionEngine.h"
#include "CharacterProfile.h"
#include "MoodEngine.h"
#include "BehaviorEngine.h"
#include "../ui/FaceManager.h"

class RobotController {
public:
  RobotController(FaceManager& faceManager, ExpressionEngine& engine);

  void begin();
  void update();

  void triggerGreeting();
  void triggerThinking();
  void triggerSleeping();
  void setCharacterBySkin(int skinIndex);
  void notifyDirectExpression();

  void changeState(RobotState newState);
  const char* stateToString(RobotState state) const;
  void sendSimulatorState();

private:
  FaceManager&     face;
  ExpressionEngine& expressions;
  CharacterProfile  profile = CharacterProfile::forSkinIndex(0);
  MoodEngine        mood;
  BehaviorEngine    behavior;
  RobotState       currentState = RobotState::Idle;
  unsigned long    stateStart   = 0;
};
