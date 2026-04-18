#pragma once

#include <M5Unified.h>
#include "FaceExpression.h"
#include "skins/SkinBase.h"
#include "skins/LunaSkin.h"

class FaceManager {
public:
  FaceManager();

  void begin();
  void update();

  void showExpression(FaceExpression expr);
  void showStatusText(const char* text);

  void setSkin(SkinBase* skin);
  void setBlinkRate(unsigned long intervalMs);
  void setAnimationSpeedPercent(int percent);
  void setOverlayActive(bool active);
  SkinBase* getSkin() const { return activeSkin; }
  void setDirty() { dirty = true; }

private:
  FaceExpression currentExpression = FaceExpression::Idle;
  String currentStatus = "Idle";

  M5Canvas canvas;

  LunaSkin defaultSkin;
  SkinBase* activeSkin = &defaultSkin;

  unsigned long lastBlinkAt    = 0;
  bool blinking                = false;
  unsigned long blinkStartedAt = 0;

  unsigned long lastAnimAt = 0;
  int gazeOffsetX = 0;
  int gazeOffsetY = 0;
  bool purrPhase  = false;

  bool dirty       = true;
  bool canvasReady = false;
  unsigned long blinkIntervalMs = 3600;
  unsigned long animIntervalMs  = 700;
  bool overlayActive = false;

  void updateAnimationState();
  void drawFace();
};
