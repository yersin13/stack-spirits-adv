#pragma once

#include "SkinBase.h"

class TotoroSkin : public SkinBase {
public:
  void drawFace(M5Canvas& canvas, FaceExpression expr,
                bool blinking, int gazeX, int gazeY,
                bool purrPhase, const String& status) override;

  uint16_t bgColor() override;
  const char* name() override { return "Totoro"; }

private:
  M5Canvas*    c         = nullptr;
  FaceExpression expr_   = FaceExpression::Idle;
  bool         blinking_ = false;
  int          gazeX_    = 0;
  int          gazeY_    = 0;
  bool         purrPhase_= false;

  void drawBody();
  void drawEars();
  void drawEyes();
  void drawNose();
  void drawMouth();
  void drawBelly();
  void drawWhiskers();
  void drawAccent();
  void drawStatus(const String& status);

  uint16_t bodyColor();
  uint16_t bellyColor();
  uint16_t eyeWhiteColor();
  uint16_t pupilColor();
  uint16_t noseColor();
  uint16_t accentColor();
  uint16_t textColor();
};
