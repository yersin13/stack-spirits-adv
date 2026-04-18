#pragma once

#include "SkinBase.h"

class JijiSkin : public SkinBase {
public:
  void drawFace(M5Canvas& canvas, FaceExpression expr,
                bool blinking, int gazeX, int gazeY,
                bool purrPhase, const String& status) override;

  uint16_t bgColor() override;
  const char* name() override { return "Jiji"; }

private:
  M5Canvas*    c          = nullptr;
  FaceExpression expr_    = FaceExpression::Idle;
  bool         blinking_  = false;
  int          gazeX_     = 0;
  int          gazeY_     = 0;
  bool         purrPhase_ = false;

  void drawEars();
  void drawHead();
  void drawEyes();
  void drawNose();
  void drawMouth();
  void drawBow();
  void drawWhiskers();
  void drawAccent();
  void drawStatus(const String& status);

  uint16_t furColor();
  uint16_t eyeColor();
  uint16_t pupilColor();
  uint16_t noseColor();
  uint16_t bowColor();
  uint16_t accentColor();
  uint16_t textColor();
};
