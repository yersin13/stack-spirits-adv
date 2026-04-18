#pragma once

#include <Arduino.h>
#include "BehaviorEngine.h"
#include "CharacterCommand.h"
#include "CharacterDialogue.h"
#include "CharacterOutputRouter.h"
#include "CharacterProfile.h"
#include "MoodEngine.h"
#include "RobotState.h"

struct CharacterReaction {
  bool hasIntent = false;
  CharacterOutputIntent intent;
  bool hasDialogue = false;
  DialogueEvent dialogueEvent = DialogueEvent::Boot;
  BehaviorAction action;
  bool recordInteraction = false;
  bool logBehavior = false;
  const char* logLabel = nullptr;
};

class CharacterCore {
public:
  void begin();
  CharacterReaction update(unsigned long now);
  CharacterReaction execute(const CharacterCommand& command);

  const CharacterProfile& profile() const { return currentProfile; }
  RobotState state() const { return currentState; }
  const char* stateLabel() const;
  const char* moodLabel() const { return mood.moodLabel(); }
  FaceExpression idleExpression() const { return mood.currentIdleExpression(); }
  const MoodEngine& moodEngine() const { return mood; }
  CharacterReaction setState(RobotState newState);

private:
  CharacterProfile currentProfile = CharacterProfile::forSkinIndex(0);
  MoodEngine mood;
  BehaviorEngine behavior;
  RobotState currentState = RobotState::Idle;
  unsigned long stateStart = 0;

  CharacterReaction changeState(RobotState newState, unsigned long now);
};
