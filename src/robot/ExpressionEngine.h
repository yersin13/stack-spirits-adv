#pragma once

#include <Arduino.h>
#include "RobotState.h"
#include "../ui/FaceExpression.h"
#include "../ui/FaceManager.h"

class ExpressionEngine {
public:
  void setState(RobotState state);
  void setIdleExpression(FaceExpression expr);
  void setOverride(FaceExpression expr, int durationMs = 0);
  void clearOverride();
  void update(FaceManager& face);

  RobotState  getState()      const { return currentState; }
  bool        hasOverride()   const { return overrideActive; }

private:
  RobotState     currentState  = RobotState::Idle;
  FaceExpression idleExpression = FaceExpression::Idle;
  FaceExpression overrideExpr  = FaceExpression::Idle;
  bool           overrideActive = false;
  unsigned long  overrideUntil = 0;

  FaceExpression stateToExpression(RobotState state) const;

  // tracks what we last pushed to the face so we don't override external changes
  FaceExpression lastPushed = FaceExpression::Idle;
  bool           stateDirty = true;
};
