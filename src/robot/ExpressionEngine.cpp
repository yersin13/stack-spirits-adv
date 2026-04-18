#include "ExpressionEngine.h"

void ExpressionEngine::setState(RobotState state) {
  currentState = state;
}

void ExpressionEngine::setOverride(FaceExpression expr, int durationMs) {
  overrideExpr   = expr;
  overrideActive = true;
  overrideUntil  = durationMs > 0 ? millis() + durationMs : 0;
}

void ExpressionEngine::clearOverride() {
  overrideActive = false;
}

void ExpressionEngine::update(FaceManager& face) {
  if (overrideActive) {
    if (overrideUntil > 0 && millis() >= overrideUntil) {
      overrideActive = false;
    } else {
      face.showExpression(overrideExpr);
      return;
    }
  }
  face.showExpression(stateToExpression(currentState));
}

FaceExpression ExpressionEngine::stateToExpression(RobotState state) const {
  switch (state) {
    case RobotState::Idle:      return FaceExpression::Idle;
    case RobotState::Listening: return FaceExpression::Curious;
    case RobotState::Thinking:  return FaceExpression::Focused;
    case RobotState::Speaking:  return FaceExpression::Happy;
    case RobotState::Error:     return FaceExpression::Scared;
    case RobotState::Happy:     return FaceExpression::Happy;
    case RobotState::Sad:       return FaceExpression::Sad;
    default:                    return FaceExpression::Idle;
  }
}
