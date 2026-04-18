#pragma once

#include <Arduino.h>
#include "CharacterProfile.h"
#include "MoodEngine.h"
#include "BehaviorEngine.h"

enum class DialogueEvent {
  Boot,
  CharacterChanged,
  Greeting,
  Thinking,
  Sleeping,
  DirectExpression,
  IdleAction
};

class CharacterDialogue {
public:
  static const char* lineForEvent(const CharacterProfile& profile,
                                  DialogueEvent event,
                                  const MoodEngine& mood,
                                  const BehaviorAction* action = nullptr);
};
