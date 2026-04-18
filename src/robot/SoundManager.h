#pragma once

#include <Arduino.h>
#include "CharacterProfile.h"

enum class SoundCue {
  Boot,
  CharacterChanged,
  Greeting,
  Thinking,
  Sleeping,
  DirectExpression,
  IdleAction,
  MenuOpen,
  MenuClose
};

class SoundManager {
public:
  void begin();
  void play(SoundCue cue, const CharacterProfile& profile);

private:
  bool enabled = false;
};
