#pragma once

#include <Arduino.h>
#include "RobotState.h"
#include "ExpressionEngine.h"
#include "CharacterProfile.h"
#include "CharacterDialogue.h"
#include "MoodEngine.h"
#include "BehaviorEngine.h"
#include "RobotSnapshot.h"
#include "SoundManager.h"
#include "../settings/Settings.h"
#include "../ui/FaceManager.h"

class RobotController {
public:
  RobotController(FaceManager& faceManager, ExpressionEngine& engine, Settings& appSettings);

  void begin();
  void update();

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
  FaceManager&     face;
  ExpressionEngine& expressions;
  Settings&        settings;
  CharacterProfile  profile = CharacterProfile::forSkinIndex(0);
  MoodEngine        mood;
  BehaviorEngine    behavior;
  SoundManager      sound;
  RobotState       currentState = RobotState::Idle;
  unsigned long    stateStart   = 0;

  void showCharacterLine(DialogueEvent event, const BehaviorAction* action = nullptr);
  bool shouldShowIdleLine(const BehaviorAction& action) const;
  DialogueContext dialogueContext() const;
};
