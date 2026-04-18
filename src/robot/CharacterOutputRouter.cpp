#include "CharacterOutputRouter.h"

CharacterOutputRouter::CharacterOutputRouter(FaceManager& faceManager, ExpressionEngine& expressionEngine)
  : face(faceManager), expressions(expressionEngine) {}

void CharacterOutputRouter::begin() {
  sound.begin();
}

void CharacterOutputRouter::apply(const CharacterOutputIntent& intent, const CharacterProfile& profile) {
  if (intent.setIdleExpression) {
    expressions.setIdleExpression(intent.idleExpression);
  }

  if (intent.setOverrideExpression) {
    expressions.setOverride(intent.overrideExpression, intent.overrideDurationMs);
  }

  if (intent.setStatus && intent.statusText != nullptr) {
    face.showStatusText(intent.statusText);
  }

  if (intent.playSound) {
    sound.play(intent.soundCue, profile);
  }
}

void CharacterOutputRouter::setState(RobotState state) {
  expressions.setState(state);
}

void CharacterOutputRouter::setIdleExpression(FaceExpression expr) {
  expressions.setIdleExpression(expr);
}

void CharacterOutputRouter::setStatusText(const char* text) {
  face.showStatusText(text);
}
