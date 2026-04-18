#pragma once

#include <M5Unified.h>
#include "../FaceExpression.h"

class SkinBase {
public:
  virtual ~SkinBase() = default;

  virtual void drawFace(M5Canvas& canvas, FaceExpression expr,
                        bool blinking, int gazeX, int gazeY,
                        bool purrPhase, const String& status) = 0;

  virtual uint16_t bgColor() = 0;
  virtual const char* name() = 0;
};
