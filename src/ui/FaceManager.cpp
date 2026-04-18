#include "FaceManager.h"

namespace {
FaceExpression remapExpression(FaceExpression expr) {
  // The current skin pack reads Angry/Sad opposite to the expected on-device result.
  // Remap them here so labels/state names can stay stable while visuals match intent.
  switch (expr) {
    case FaceExpression::Angry: return FaceExpression::Sad;
    case FaceExpression::Sad:   return FaceExpression::Angry;
    default:                    return expr;
  }
}
}

FaceManager::FaceManager() : canvas(&M5.Display) {}

void FaceManager::begin() {
  canvas.setColorDepth(16);
  canvasReady = canvas.createSprite(240, 135);

  lastBlinkAt = millis();
  lastAnimAt  = millis();
  dirty = true;

  if (canvasReady) {
    drawFace();
  } else {
    M5.Display.fillScreen(TFT_BLACK);
    M5.Display.setTextDatum(middle_center);
    M5.Display.setTextColor(TFT_WHITE, TFT_BLACK);
    M5.Display.drawString("Canvas failed", 120, 67);
  }
}

void FaceManager::update() {
  if (!canvasReady) return;
  updateAnimationState();
  if (dirty) drawFace();
}

void FaceManager::showExpression(FaceExpression expr) {
  expr = remapExpression(expr);
  if (currentExpression != expr) {
    currentExpression = expr;
    dirty = true;
  }
}

void FaceManager::showStatusText(const char* text) {
  String next = text;
  if (currentStatus != next) {
    currentStatus = next;
    dirty = true;
  }
}

void FaceManager::setSkin(SkinBase* skin) {
  if (skin != nullptr) {
    activeSkin = skin;
    dirty = true;
  }
}

void FaceManager::setBlinkRate(unsigned long intervalMs) {
  blinkIntervalMs = intervalMs < 800 ? 800 : intervalMs;
}

void FaceManager::setAnimationSpeedPercent(int percent) {
  if (percent < 25) percent = 25;
  animIntervalMs = 700UL * 100UL / static_cast<unsigned long>(percent);
  if (animIntervalMs < 120) animIntervalMs = 120;
}

void FaceManager::setOverlayActive(bool active) {
  overlayActive = active;
  if (overlayActive && blinking) {
    blinking = false;
    dirty = true;
  }
}

void FaceManager::updateAnimationState() {
  if (overlayActive) return;

  const unsigned long now = millis();
  bool changed = false;

  if (!blinking && now - lastBlinkAt > blinkIntervalMs) {
    blinking = true;
    blinkStartedAt = now;
    lastBlinkAt = now;
    changed = true;
  }
  if (blinking && now - blinkStartedAt > 120) {
    blinking = false;
    changed = true;
  }

  if (now - lastAnimAt > animIntervalMs) {
    lastAnimAt = now;
    purrPhase = !purrPhase;

    int newX = 0, newY = 0;

    switch (currentExpression) {
      case FaceExpression::Idle:      newX = purrPhase ? -2 : 2; newY = 0;  break;
      case FaceExpression::Happy:     newX = 0;  newY = 0;  break;
      case FaceExpression::Curious:   newX = 5;  newY = -4; break;
      case FaceExpression::Sleepy:    newX = 0;  newY = 2;  break;
      case FaceExpression::Surprised: newX = 0;  newY = -2; break;
      case FaceExpression::Scared:    newX = 0;  newY = -3; break;
      case FaceExpression::Angry:     newX = 0;  newY = 0;  break;
      case FaceExpression::Sad:       newX = -2; newY = 2;  break;
      case FaceExpression::Mischief:  newX = 5;  newY = 0;  break;
      case FaceExpression::Confused:  newX = 3;  newY = -1; break;
      case FaceExpression::Focused:   newX = 0;  newY = 0;  break;
      case FaceExpression::LookLeft:  newX = -8; newY = 0;  break;
      case FaceExpression::LookRight: newX = 8;  newY = 0;  break;
      case FaceExpression::LookUp:    newX = 0;  newY = -7; break;
      case FaceExpression::LookDown:  newX = 0;  newY = 6;  break;
    }

    if (newX != gazeOffsetX || newY != gazeOffsetY) {
      gazeOffsetX = newX;
      gazeOffsetY = newY;
      changed = true;
    }

    if (currentExpression == FaceExpression::Idle) {
      changed = true;
    }
  }

  if (changed) dirty = true;
}

void FaceManager::drawFace() {
  activeSkin->drawFace(canvas, currentExpression, blinking,
                       gazeOffsetX, gazeOffsetY, purrPhase, currentStatus);
  canvas.pushSprite(0, 0);
  dirty = false;
}
