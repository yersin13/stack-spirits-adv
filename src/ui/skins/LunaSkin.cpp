#include "LunaSkin.h"

namespace {
  constexpr int SCREEN_W = 240;
  constexpr int SCREEN_H = 135;

  constexpr int HEAD_X = 52;
  constexpr int HEAD_Y = 26;
  constexpr int HEAD_W = 136;
  constexpr int HEAD_H = 82;
  constexpr int HEAD_R = 26;

  constexpr int LEFT_EAR_X1 = 76,  LEFT_EAR_Y1 = 30;
  constexpr int LEFT_EAR_X2 = 96,  LEFT_EAR_Y2 = 4;
  constexpr int LEFT_EAR_X3 = 116, LEFT_EAR_Y3 = 30;

  constexpr int RIGHT_EAR_X1 = 124, RIGHT_EAR_Y1 = 30;
  constexpr int RIGHT_EAR_X2 = 144, RIGHT_EAR_Y2 = 4;
  constexpr int RIGHT_EAR_X3 = 164, RIGHT_EAR_Y3 = 30;

  constexpr int LEFT_INNER_X1 = 86,  LEFT_INNER_Y1 = 28;
  constexpr int LEFT_INNER_X2 = 96,  LEFT_INNER_Y2 = 14;
  constexpr int LEFT_INNER_X3 = 106, LEFT_INNER_Y3 = 28;

  constexpr int RIGHT_INNER_X1 = 134, RIGHT_INNER_Y1 = 28;
  constexpr int RIGHT_INNER_X2 = 144, RIGHT_INNER_Y2 = 14;
  constexpr int RIGHT_INNER_X3 = 154, RIGHT_INNER_Y3 = 28;

  constexpr int MUZZLE_X = 78,  MUZZLE_Y = 66;
  constexpr int MUZZLE_W = 84,  MUZZLE_H = 28;
  constexpr int MUZZLE_R = 14;

  constexpr int LEFT_EYE_BASE_X  = 82;
  constexpr int RIGHT_EYE_BASE_X = 134;
  constexpr int EYE_BASE_Y = 54;
  constexpr int EYE_W = 24, EYE_H = 18, EYE_R = 9;

  constexpr int NOSE_X  = 120;
  constexpr int NOSE_Y  = 74;
  constexpr int MOUTH_Y = 86;

  constexpr int LEFT_PAW_X  = 94;
  constexpr int RIGHT_PAW_X = 146;
  constexpr int PAW_Y = 100, PAW_W = 16, PAW_H = 10, PAW_R = 5;

  constexpr int LEFT_CHEEK_X  = 78;
  constexpr int RIGHT_CHEEK_X = 162;
  constexpr int CHEEK_Y = 84, CHEEK_R = 4;

  constexpr int STATUS_Y = 119;
}

void LunaSkin::drawFace(M5Canvas& canvas, FaceExpression expr,
                        bool blinking, int gazeX, int gazeY,
                        bool purrPhase, const String& status) {
  c        = &canvas;
  expr_    = expr;
  blinking_ = blinking;
  gazeX_   = gazeX;
  gazeY_   = gazeY;
  purrPhase_ = purrPhase;

  c->fillSprite(bgColor());

  drawPaws();
  drawEars();
  drawHead();
  drawCheeks();
  drawBrows();
  drawEyes();
  drawMouth();
  drawPurrMarks();
  drawStateAccent();
  drawStatus(status);
}

void LunaSkin::drawPaws() {
  c->fillRoundRect(LEFT_PAW_X, PAW_Y, PAW_W, PAW_H, PAW_R, pawColor());
  c->drawRoundRect(LEFT_PAW_X, PAW_Y, PAW_W, PAW_H, PAW_R, pawOutlineColor());
  c->drawFastVLine(LEFT_PAW_X + 5,  PAW_Y + 3, 4, pawOutlineColor());
  c->drawFastVLine(LEFT_PAW_X + 10, PAW_Y + 3, 4, pawOutlineColor());

  c->fillRoundRect(RIGHT_PAW_X, PAW_Y, PAW_W, PAW_H, PAW_R, pawColor());
  c->drawRoundRect(RIGHT_PAW_X, PAW_Y, PAW_W, PAW_H, PAW_R, pawOutlineColor());
  c->drawFastVLine(RIGHT_PAW_X + 5,  PAW_Y + 3, 4, pawOutlineColor());
  c->drawFastVLine(RIGHT_PAW_X + 10, PAW_Y + 3, 4, pawOutlineColor());
}

void LunaSkin::drawEars() {
  c->fillTriangle(LEFT_EAR_X1, LEFT_EAR_Y1, LEFT_EAR_X2, LEFT_EAR_Y2,
                  LEFT_EAR_X3, LEFT_EAR_Y3, furColor());
  c->fillTriangle(RIGHT_EAR_X1, RIGHT_EAR_Y1, RIGHT_EAR_X2, RIGHT_EAR_Y2,
                  RIGHT_EAR_X3, RIGHT_EAR_Y3, furColor());
  c->fillTriangle(LEFT_INNER_X1, LEFT_INNER_Y1, LEFT_INNER_X2, LEFT_INNER_Y2,
                  LEFT_INNER_X3, LEFT_INNER_Y3, earInnerColor());
  c->fillTriangle(RIGHT_INNER_X1, RIGHT_INNER_Y1, RIGHT_INNER_X2, RIGHT_INNER_Y2,
                  RIGHT_INNER_X3, RIGHT_INNER_Y3, earInnerColor());
}

void LunaSkin::drawHead() {
  int y = HEAD_Y;
  if (expr_ == FaceExpression::Idle || expr_ == FaceExpression::Happy) {
    y += purrPhase_ ? 0 : 1;
  }
  c->fillRoundRect(HEAD_X, y, HEAD_W, HEAD_H, HEAD_R, furColor());
  c->fillRoundRect(MUZZLE_X, MUZZLE_Y, MUZZLE_W, MUZZLE_H, MUZZLE_R, furLightColor());
}

void LunaSkin::drawBrows() {
  if (expr_ == FaceExpression::Angry) {
    c->drawLine(82, 48, 98, 43, eyeColor());
    c->drawLine(158, 48, 142, 43, eyeColor());
  } else if (expr_ == FaceExpression::Focused) {
    c->drawFastHLine(82, 46, 16, eyeColor());
    c->drawFastHLine(142, 46, 16, eyeColor());
  } else if (expr_ == FaceExpression::Sad) {
    c->drawLine(82, 43, 98, 48, eyeColor());
    c->drawLine(158, 43, 142, 48, eyeColor());
  }
}

void LunaSkin::drawEyes() {
  int leftX = LEFT_EYE_BASE_X + gazeX_;
  int rightX = RIGHT_EYE_BASE_X + gazeX_;
  int y = EYE_BASE_Y + gazeY_;
  int w = EYE_W, h = EYE_H, r = EYE_R;
  bool allowDepth = true;

  switch (expr_) {
    case FaceExpression::Happy:     h = 10; y += 4; r = 5; break;
    case FaceExpression::Curious:   h = 14; w = 22; y -= 1; r = 6; break;
    case FaceExpression::Sleepy:    h = 3;  y += 8; r = 2; allowDepth = false; break;
    case FaceExpression::Surprised: w = 16; h = 22; y -= 2; leftX += 4; rightX += 4; r = 8; break;
    case FaceExpression::Scared:    w = 20; h = 20; y -= 1; leftX += 2; rightX += 2; r = 8; break;
    case FaceExpression::Angry:     h = 12; y += 2; r = 5; break;
    case FaceExpression::Sad:       h = 12; y += 4; r = 6; break;
    case FaceExpression::Mischief:  h = 12; y += 2; r = 6; break;
    case FaceExpression::Confused:  h = 14; w = 22; r = 6; break;
    case FaceExpression::Focused:   h = 8;  y += 4; r = 4; allowDepth = false; break;
    default: break;
  }

  if (blinking_ &&
      expr_ != FaceExpression::Surprised &&
      expr_ != FaceExpression::Scared) {
    h = 2; y += 8; r = 2;
    allowDepth = false;
  }

  auto drawEyeBody = [&](int x, int eyeY, int eyeW, int eyeH, int eyeR, bool slantLeft, bool slantRight) {
    if (slantLeft || slantRight) {
      c->fillRoundRect(x, eyeY + 2, eyeW, eyeH - 2, eyeR, eyeColor());
      if (slantLeft) {
        c->fillTriangle(x, eyeY + 2, x + 8, eyeY, x + 14, eyeY + 2, eyeColor());
      }
      if (slantRight) {
        c->fillTriangle(x + eyeW - 14, eyeY + 2, x + eyeW - 8, eyeY, x + eyeW, eyeY + 2, eyeColor());
      }
    } else {
      c->fillRoundRect(x, eyeY, eyeW, eyeH, eyeR, eyeColor());
    }
  };

  if (expr_ == FaceExpression::Angry) {
    drawEyeBody(leftX, y, w, h, r, true, false);
    drawEyeBody(rightX, y, w, h, r, false, true);
  } else if (expr_ == FaceExpression::Confused) {
    drawEyeBody(leftX, y, w, h, r, false, false);
    drawEyeBody(rightX, y + 4, w, h - 4, r, false, false);
  } else if (expr_ == FaceExpression::Mischief) {
    drawEyeBody(leftX, y + 2, w, h - 2, r, false, false);
    drawEyeBody(rightX, y, w, h, r, false, false);
  } else {
    drawEyeBody(leftX, y, w, h, r, false, false);
    drawEyeBody(rightX, y, w, h, r, false, false);
  }

  if (!allowDepth) {
    if (!blinking_ && expr_ != FaceExpression::Sleepy) {
      c->fillCircle(leftX + 7,  y + 5, 2, TFT_WHITE);
      c->fillCircle(rightX + 7, y + 5, 2, TFT_WHITE);
    }
    return;
  }

  int innerInsetX = (w >= 20) ? 2 : 1;
  int innerInsetY = (h >= 16) ? 2 : 1;
  int innerW = w - (innerInsetX * 2);
  int innerH = h - (innerInsetY * 2);
  int innerR = (r > 2) ? r - 2 : r;
  uint16_t deepColor = c->color565(10, 14, 22);
  uint16_t irisColor = c->color565(120, 170, 205);

  auto drawEyeDepth = [&](int x, int eyeY) {
    if (innerW > 4 && innerH > 4) {
      c->fillRoundRect(x + innerInsetX, eyeY + innerInsetY, innerW, innerH, innerR, deepColor);
    }

    int shineX = x + 7;
    int shineY = eyeY + 5;
    int irisX = x + w / 2;
    int irisY = eyeY + h - 4;

    if (expr_ == FaceExpression::Surprised || expr_ == FaceExpression::Scared) {
      irisY = eyeY + h - 6;
    } else if (expr_ == FaceExpression::Happy) {
      irisY = eyeY + h - 3;
    }

    if (h >= 10) {
      c->fillCircle(irisX, irisY, 3, irisColor);
    }

    c->fillCircle(shineX, shineY, 3, TFT_WHITE);
    c->fillCircle(shineX + 4, shineY + 4, 1, TFT_WHITE);
  };

  if (expr_ == FaceExpression::Confused) {
    drawEyeDepth(leftX, y);
    drawEyeDepth(rightX, y + 4);
  } else if (expr_ == FaceExpression::Mischief) {
    drawEyeDepth(leftX, y + 2);
    drawEyeDepth(rightX, y);
  } else {
    drawEyeDepth(leftX, y);
    drawEyeDepth(rightX, y);
  }
}

void LunaSkin::drawMouth() {
  c->fillTriangle(NOSE_X - 4, NOSE_Y, NOSE_X + 4, NOSE_Y, NOSE_X, NOSE_Y + 4, eyeColor());

  auto drawNoseStem = [&]() {
    c->drawLine(NOSE_X, NOSE_Y + 4, NOSE_X, NOSE_Y + 7, eyeColor());
  };

  auto drawIdleSmile = [&]() {
    c->drawLine(NOSE_X - 5, MOUTH_Y - 1, NOSE_X - 1, MOUTH_Y - 4, eyeColor());
    c->drawLine(NOSE_X - 1, MOUTH_Y - 4, NOSE_X,     MOUTH_Y - 2, eyeColor());
    c->drawLine(NOSE_X,     MOUTH_Y - 2, NOSE_X + 1, MOUTH_Y - 4, eyeColor());
    c->drawLine(NOSE_X + 1, MOUTH_Y - 4, NOSE_X + 5, MOUTH_Y - 1, eyeColor());
  };

  switch (expr_) {
    case FaceExpression::Idle:
      drawNoseStem();
      drawIdleSmile();
      break;

    case FaceExpression::Happy:
      drawNoseStem();
      c->fillRoundRect(NOSE_X - 8, MOUTH_Y - 3, 16, 10, 4, eyeColor());
      c->fillRoundRect(NOSE_X - 6, MOUTH_Y - 3, 12, 4, 3, furLightColor());
      c->fillRoundRect(NOSE_X - 5, MOUTH_Y + 1, 10, 4, 2, cheekColor());
      break;

    case FaceExpression::Curious:
      drawNoseStem();
      c->drawLine(NOSE_X - 4, MOUTH_Y, NOSE_X + 4, MOUTH_Y - 2, eyeColor());
      break;

    case FaceExpression::Sleepy:
      drawNoseStem();
      c->drawLine(NOSE_X - 6, MOUTH_Y, NOSE_X + 6, MOUTH_Y, eyeColor());
      break;

    case FaceExpression::Surprised:
      c->fillCircle(NOSE_X, MOUTH_Y - 1, 4, eyeColor());
      c->fillCircle(NOSE_X, MOUTH_Y, 2, furLightColor());
      break;

    case FaceExpression::Scared:
      drawNoseStem();
      c->drawLine(NOSE_X - 5, MOUTH_Y,     NOSE_X - 2, MOUTH_Y - 3, eyeColor());
      c->drawLine(NOSE_X - 2, MOUTH_Y - 3, NOSE_X,     MOUTH_Y - 1, eyeColor());
      c->drawLine(NOSE_X,     MOUTH_Y - 1, NOSE_X + 2, MOUTH_Y - 3, eyeColor());
      c->drawLine(NOSE_X + 2, MOUTH_Y - 3, NOSE_X + 5, MOUTH_Y,     eyeColor());
      break;

    case FaceExpression::Angry:
      drawNoseStem();
      c->drawLine(NOSE_X - 6, MOUTH_Y + 1, NOSE_X,     MOUTH_Y - 2, eyeColor());
      c->drawLine(NOSE_X,     MOUTH_Y - 2, NOSE_X + 6, MOUTH_Y + 1, eyeColor());
      break;

    case FaceExpression::Sad:
      drawNoseStem();
      c->drawLine(NOSE_X - 6, MOUTH_Y - 1, NOSE_X,     MOUTH_Y + 2, eyeColor());
      c->drawLine(NOSE_X,     MOUTH_Y + 2, NOSE_X + 6, MOUTH_Y - 1, eyeColor());
      break;

    case FaceExpression::Mischief:
      drawNoseStem();
      c->drawLine(NOSE_X - 4, MOUTH_Y, NOSE_X + 5, MOUTH_Y - 2, eyeColor());
      c->drawPixel(NOSE_X + 3, MOUTH_Y - 1, TFT_WHITE);
      break;

    case FaceExpression::Confused:
      drawNoseStem();
      c->drawLine(NOSE_X - 4, MOUTH_Y, NOSE_X + 4, MOUTH_Y - 1, eyeColor());
      break;

    case FaceExpression::Focused:
      drawNoseStem();
      c->drawLine(NOSE_X - 5, MOUTH_Y, NOSE_X + 5, MOUTH_Y, eyeColor());
      break;

    case FaceExpression::LookLeft:
    case FaceExpression::LookRight:
    case FaceExpression::LookUp:
    case FaceExpression::LookDown:
      drawNoseStem();
      drawIdleSmile();
      break;
  }
}

void LunaSkin::drawCheeks() {
  if (expr_ == FaceExpression::Happy) {
    c->fillCircle(LEFT_CHEEK_X,  CHEEK_Y, CHEEK_R, cheekColor());
    c->fillCircle(RIGHT_CHEEK_X, CHEEK_Y, CHEEK_R, cheekColor());
  }
}

void LunaSkin::drawPurrMarks() {
  if (expr_ == FaceExpression::Idle && purrPhase_) {
    c->setTextDatum(middle_center);
    c->setTextColor(accentColor(), bgColor());
    c->setTextSize(1);
    c->drawString("~", 64, 84);
    c->drawString("~", 176, 84);
  }
}

void LunaSkin::drawStateAccent() {
  c->setTextDatum(middle_center);
  c->setTextSize(1);
  c->setTextColor(accentColor(), bgColor());

  switch (expr_) {
    case FaceExpression::Curious:   c->drawString("?",  176, 20); break;
    case FaceExpression::Sleepy:    c->drawString("Z",  178, 18); break;
    case FaceExpression::Surprised: c->drawString("!",  176, 18); break;
    case FaceExpression::Scared:    c->drawString("!",  176, 18); break;
    case FaceExpression::Sad:       c->drawString("...", 176, 18); break;
    case FaceExpression::Confused:  c->drawString("??", 176, 18); break;
    default: break;
  }
}

void LunaSkin::drawStatus(const String& status) {
  c->setTextDatum(middle_center);
  c->setTextColor(textColor(), bgColor());
  c->setTextSize(1);
  c->drawString(status, 120, STATUS_Y);
}

uint16_t LunaSkin::furColor()        { return c->color565(245, 248, 252); }
uint16_t LunaSkin::furLightColor()   { return c->color565(255, 245, 235); }
uint16_t LunaSkin::earInnerColor()   { return c->color565(244, 190, 190); }
uint16_t LunaSkin::eyeColor()        { return c->color565( 34,  40,  58); }
uint16_t LunaSkin::cheekColor()      { return c->color565(255, 198, 198); }
uint16_t LunaSkin::pawColor()        { return c->color565(236, 240, 244); }
uint16_t LunaSkin::pawOutlineColor() { return c->color565(160, 170, 185); }
uint16_t LunaSkin::accentColor()     { return c->color565(255, 220, 120); }
uint16_t LunaSkin::textColor()       { return c->color565(230, 230, 230); }
