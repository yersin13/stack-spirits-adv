#pragma once

#include <Arduino.h>
#include "../ui/FaceExpression.h"
#include "CharacterProfile.h"
#include "RobotState.h"

enum class MoodEvent {
  Boot,
  CharacterChanged,
  Greeting,
  ThinkingStarted,
  SleepingStarted,
  IdlePulse,
  DirectExpression
};

class MoodEngine {
public:
  void begin(const CharacterProfile& profile);
  void setProfile(const CharacterProfile& profile);
  void onEvent(MoodEvent event);
  void update(unsigned long now);

  FaceExpression currentIdleExpression() const;
  const char* moodLabel() const;

private:
  CharacterProfile profile = CharacterProfile::forSkinIndex(0);
  int liveliness = 50;
  int drowsiness = 30;
  int curiosity = 50;
  unsigned long lastDriftAt = 0;

  static int clampStat(int value);
  void applyProfileBaseline();
};
