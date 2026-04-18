#pragma once

#include "../ui/FaceManager.h"
#include "ExpressionEngine.h"
#include "CharacterProfile.h"
#include "RobotState.h"
#include "SoundManager.h"

struct CharacterOutputIntent {
  bool setStatus = false;
  const char* statusText = nullptr;
  bool setIdleExpression = false;
  FaceExpression idleExpression = FaceExpression::Idle;
  bool setOverrideExpression = false;
  FaceExpression overrideExpression = FaceExpression::Idle;
  int overrideDurationMs = 0;
  bool playSound = false;
  SoundCue soundCue = SoundCue::Boot;
};

class CharacterOutputRouter {
public:
  CharacterOutputRouter(FaceManager& faceManager, ExpressionEngine& expressionEngine);

  void begin();
  void apply(const CharacterOutputIntent& intent, const CharacterProfile& profile);
  void setState(RobotState state);
  void setIdleExpression(FaceExpression expr);
  void setStatusText(const char* text);

private:
  FaceManager& face;
  ExpressionEngine& expressions;
  SoundManager sound;
};
