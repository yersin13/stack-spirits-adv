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

struct DialogueContext {
  unsigned long bootCount = 0;
  unsigned long interactionCount = 0;
  bool favoriteCharacter = false;
};

class CharacterDialogue {
public:
  static const char* lineForEvent(const CharacterProfile& profile,
                                  DialogueEvent event,
                                  const MoodEngine& mood,
                                  const DialogueContext& context,
                                  const BehaviorAction* action = nullptr);
};
