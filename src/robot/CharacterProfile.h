#pragma once

#include <Arduino.h>
#include "../ui/FaceExpression.h"

struct CharacterProfile {
  const char* name;
  FaceExpression defaultIdleExpression;
  FaceExpression favoredExpression;
  FaceExpression rareExpression;
  unsigned long idleIntervalMs;
  unsigned long idleVarianceMs;
  int playfulness;
  int sleepiness;
  int curiosity;
  uint16_t voiceTone;
  uint16_t accentTone;

  static CharacterProfile forSkinIndex(int skinIndex);
};
