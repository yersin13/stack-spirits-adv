#pragma once

#include <Arduino.h>
#include "../ui/FaceExpression.h"
#include "CharacterProfile.h"
#include "MoodEngine.h"

struct BehaviorAction {
  bool trigger = false;
  FaceExpression expression = FaceExpression::Idle;
  unsigned long durationMs = 0;
  const char* status = nullptr;
  bool playful = false;
};

class BehaviorEngine {
public:
  void begin(const CharacterProfile& profile);
  void setProfile(const CharacterProfile& profile);
  BehaviorAction update(unsigned long now, const MoodEngine& mood);

private:
  CharacterProfile profile = CharacterProfile::forSkinIndex(0);
  unsigned long nextIdleAt = 0;
  uint32_t entropy = 0x13572468UL;

  void scheduleNext(unsigned long now);
  uint32_t nextRandom();
};
