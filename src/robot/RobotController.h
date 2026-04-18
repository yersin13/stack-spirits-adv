#pragma once

#include <Arduino.h>
#include "RobotState.h"
#include "ExpressionEngine.h"
#include "CharacterDialogue.h"
#include "CharacterCommand.h"
#include "CharacterCore.h"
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
  CharacterCore     core;
  RobotState       currentState = RobotState::Idle;
  unsigned long    lastStatusChangeAt = 0;

  void applyReaction(const CharacterReaction& reaction);
  void showCharacterLine(DialogueEvent event, const BehaviorAction* action = nullptr);
  DialogueContext dialogueContext() const;
  void setStatusText(const char* text);
  bool canShowIdleDialogue() const;
};
