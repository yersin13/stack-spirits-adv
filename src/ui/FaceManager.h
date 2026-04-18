#pragma once

#include <M5Unified.h>

enum class FaceExpression {
  Idle,
  Happy,
  Curious,
  Sleepy,
  Surprised,
  Scared,
  Angry,
  Sad,
  Mischief,
  Confused,
  Focused,
  LookLeft,
  LookRight,
  LookUp,
  LookDown
};

class FaceManager {
public:
  FaceManager();

  void begin();
  void update();

  void showExpression(FaceExpression expr);
  void showStatusText(const char* text);

private:
  FaceExpression currentExpression = FaceExpression::Idle;
  String currentStatus = "Idle";

  M5Canvas canvas;

  unsigned long lastBlinkAt = 0;
  bool blinking = false;
  unsigned long blinkStartedAt = 0;

  unsigned long lastAnimAt = 0;
  int gazeOffsetX = 0;
  int gazeOffsetY = 0;
  bool purrPhase = false;

  bool dirty = true;
  bool canvasReady = false;

  void updateAnimationState();

  void drawFace();
  void drawPaws();
  void drawEars();
  void drawHead();
  void drawEyes();
  void drawMouth();
  void drawCheeks();
  void drawBrows();
  void drawStateAccent();
  void drawStatus();
  void drawPurrMarks();

  uint16_t bgColor();
  uint16_t furColor();
  uint16_t furLightColor();
  uint16_t earInnerColor();
  uint16_t eyeColor();
  uint16_t cheekColor();
  uint16_t pawColor();
  uint16_t pawOutlineColor();
  uint16_t accentColor();
  uint16_t textColor();
};