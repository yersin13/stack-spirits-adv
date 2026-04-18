#include "ExpressionEngine.h"

void ExpressionEngine::setState(RobotState state) {
  if (state != currentState) {
    currentState = state;
    stateDirty   = true;
  }
}

void ExpressionEngine::setIdleExpression(FaceExpression expr) {
  if (idleExpression != expr) {
    idleExpression = expr;
    if (currentState == RobotState::Idle && !overrideActive) {
      stateDirty = true;
    }
  }
}

void ExpressionEngine::setOverride(FaceExpression expr, int durationMs) {
  overrideExpr   = expr;
  overrideActive = true;
  overrideUntil  = durationMs > 0 ? millis() + durationMs : 0;
  stateDirty     = true;
}

void ExpressionEngine::clearOverride() {
  overrideActive = false;
  stateDirty     = true;
}

void ExpressionEngine::update(FaceManager& face) {
  // Resolve what expression we want right now
  FaceExpression target;

  if (overrideActive) {
    if (overrideUntil > 0 && millis() >= overrideUntil) {
      overrideActive = false;
      stateDirty     = true;
      target = stateToExpression(currentState);
    } else {
      target = overrideExpr;
    }
  } else {
    target = stateToExpression(currentState);
  }

  // Only push to face when OUR target changes — this prevents us from
  // overriding expressions set externally (e.g. by MenuOS shortcuts)
  if (stateDirty || target != lastPushed) {
    lastPushed = target;
    stateDirty = false;
    face.showExpression(target);
  }
}

FaceExpression ExpressionEngine::stateToExpression(RobotState state) const {
  switch (state) {
    case RobotState::Idle:      return idleExpression;
    case RobotState::Listening: return FaceExpression::Curious;
    case RobotState::Thinking:  return FaceExpression::Focused;
    case RobotState::Speaking:  return FaceExpression::Happy;
    case RobotState::Error:     return FaceExpression::Scared;
    case RobotState::Happy:     return FaceExpression::Happy;
    case RobotState::Sad:       return FaceExpression::Sad;
    default:                    return FaceExpression::Idle;
  }
}
