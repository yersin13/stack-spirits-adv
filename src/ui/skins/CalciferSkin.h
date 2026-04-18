#pragma once

#include "SkinBase.h"

class CalciferSkin : public SkinBase {
public:
  void drawFace(M5Canvas& canvas, FaceExpression expr,
                bool blinking, int gazeX, int gazeY,
                bool purrPhase, const String& status) override;

  uint16_t bgColor() override;
  const char* name() override { return "Calcifer"; }

private:
  M5Canvas*    c          = nullptr;
  FaceExpression expr_    = FaceExpression::Idle;
  bool         blinking_  = false;
  int          gazeX_     = 0;
  int          gazeY_     = 0;
  bool         purrPhase_ = false;

  void drawCoalBase();
  void drawFlames();
  void drawEyes();
  void drawMouth();
  void drawEmbers();
  void drawAccent();
  void drawStatus(const String& status);

  uint16_t coalColor();
  uint16_t flameInner();
  uint16_t flameMid();
  uint16_t flameOuter();
  uint16_t eyeGlowColor();
  uint16_t accentColor();
  uint16_t textColor();
};
