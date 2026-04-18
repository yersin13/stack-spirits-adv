#pragma once

#include "RobotState.h"

struct RobotSnapshot {
  RobotState state = RobotState::Idle;
  const char* stateLabel = "Idle";
  const char* moodLabel = "Calm";
  const char* characterName = "Default";
  unsigned long uptimeMs = 0;
  unsigned long bootCount = 0;
  unsigned long interactionCount = 0;
  bool favoriteCharacter = false;
};
