#pragma once

#include "SkinBase.h"

class LunaSkin : public SkinBase {
public:
  void drawFace(M5Canvas& canvas, FaceExpression expr,
                bool blinking, int gazeX, int gazeY,
                bool purrPhase, const String& status) override;

  uint16_t bgColor() override { return TFT_BLACK; }
  const char* name() override { return "Luna"; }

private:
  M5Canvas* c = nullptr;
  FaceExpression expr_ = FaceExpression::Idle;
  bool blinking_ = false;
  int gazeX_ = 0;
  int gazeY_ = 0;
  bool purrPhase_ = false;

  void drawPaws();
  void drawEars();
  void drawHead();
  void drawBrows();
  void drawEyes();
  void drawMouth();
  void drawCheeks();
  void drawPurrMarks();
  void drawStateAccent();
  void drawStatus(const String& status);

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
