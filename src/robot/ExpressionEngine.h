#pragma once

#include <Arduino.h>
#include "RobotState.h"
#include "../ui/FaceExpression.h"
#include "../ui/FaceManager.h"

class ExpressionEngine {
public:
  void setState(RobotState state);
  void setOverride(FaceExpression expr, int durationMs = 0);
  void clearOverride();
  void update(FaceManager& face);

  RobotState  getState()      const { return currentState; }
  bool        hasOverride()   const { return overrideActive; }

private:
  RobotState     currentState  = RobotState::Idle;
  FaceExpression overrideExpr  = FaceExpression::Idle;
  bool           overrideActive = false;
  unsigned long  overrideUntil = 0;

  FaceExpression stateToExpression(RobotState state) const;
};
