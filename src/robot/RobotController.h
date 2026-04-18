#pragma once

#include <Arduino.h>
#include "RobotState.h"
#include "ExpressionEngine.h"
#include "CharacterProfile.h"
#include "CharacterDialogue.h"
#include "CharacterCommand.h"
#include "MoodEngine.h"
#include "BehaviorEngine.h"
#include "CharacterOutputRouter.h"
#include "RobotSnapshot.h"
#include "../settings/Settings.h"

class RobotController {
public:
  RobotController(CharacterOutputRouter& outputRouter, Settings& appSettings);

  void begin();
  void update();

  void execute(const CharacterCommand& command);
  void triggerGreeting();
  void triggerThinking();
  void triggerSleeping();
  void setCharacterBySkin(int skinIndex);
  void notifyDirectExpression();
  void notifyMenuOpened();
  void notifyMenuClosed();

  void changeState(RobotState newState);
  const char* stateToString(RobotState state) const;
  RobotSnapshot snapshot() const;
  void sendSimulatorState();

private:
  CharacterOutputRouter& output;
  Settings&        settings;
  CharacterProfile  profile = CharacterProfile::forSkinIndex(0);
  MoodEngine        mood;
  BehaviorEngine    behavior;
  RobotState       currentState = RobotState::Idle;
  unsigned long    stateStart   = 0;

  void showCharacterLine(DialogueEvent event, const BehaviorAction* action = nullptr);
  bool shouldShowIdleLine(const BehaviorAction& action) const;
  DialogueContext dialogueContext() const;
};
