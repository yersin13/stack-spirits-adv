#pragma once

#include "SkinBase.h"

class HeenSkin : public SkinBase {
public:
  void drawFace(M5Canvas& canvas, FaceExpression expr,
                bool blinking, int gazeX, int gazeY,
                bool purrPhase, const String& status) override;

  uint16_t bgColor() override;
  const char* name() override { return "Heen"; }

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
  void drawTongue();
  void drawAccent();
  void drawStatus(const String& status);

  uint16_t furColor();
  uint16_t furDarkColor();
  uint16_t muzzleColor();
  uint16_t eyeColor();
  uint16_t pupilColor();
  uint16_t noseColor();
  uint16_t tongueColor();
  uint16_t accentColor();
  uint16_t textColor();
};
