#include "HeenSkin.h"

namespace {
  constexpr int HEAD_X = 54, HEAD_Y = 24, HEAD_W = 132, HEAD_H = 80, HEAD_R = 28;
  constexpr int MUZZLE_X = 78, MUZZLE_Y = 66, MUZZLE_W = 84, MUZZLE_H = 28, MUZZLE_R = 14;
  // Floppy ears hang DOWN from sides
  constexpr int EAR_L_X = 34, EAR_L_Y = 32, EAR_W = 26, EAR_H = 60, EAR_R = 12;
  constexpr int EAR_R_X = 180, EAR_R_Y = 32;
  // Eyes — wide, droopy
  constexpr int EYE_L_X = 78, EYE_R_X = 132, EYE_Y = 46, EYE_W = 28, EYE_H = 16, EYE_R = 8;
  constexpr int STATUS_Y = 120;
}

uint16_t HeenSkin::bgColor()      { return c->color565(216, 207, 184); }
uint16_t HeenSkin::furColor()     { return c->color565(190, 165, 120); }
uint16_t HeenSkin::furDarkColor() { return c->color565(155, 130,  90); }
uint16_t HeenSkin::muzzleColor()  { return c->color565(220, 200, 160); }
uint16_t HeenSkin::eyeColor()     { return c->color565(175, 135,  65); }
uint16_t HeenSkin::pupilColor()   { return c->color565( 40,  28,  16); }
uint16_t HeenSkin::noseColor()    { return c->color565( 80,  55,  50); }
uint16_t HeenSkin::tongueColor()  { return c->color565(220,  90, 100); }
uint16_t HeenSkin::accentColor()  { return c->color565( 90,  70,  40); }
uint16_t HeenSkin::textColor()    { return c->color565( 60,  45,  25); }

void HeenSkin::drawFace(M5Canvas& canvas, FaceExpression expr,
                        bool blinking, int gazeX, int gazeY,
                        bool purrPhase, const String& status) {
  c = &canvas; expr_ = expr; blinking_ = blinking;
  gazeX_ = gazeX; gazeY_ = gazeY; purrPhase_ = purrPhase;

  c->fillSprite(bgColor());
  drawEars();
  drawHead();
  drawEyes();
  drawNose();
  drawMouth();
  if (expr_ == FaceExpression::Happy) {
    drawTongue();
  }
  drawAccent();
  drawStatus(status);
}

void HeenSkin::drawEars() {
  // long droopy ears
  c->fillRoundRect(EAR_L_X, EAR_L_Y, EAR_W, EAR_H, EAR_R, furColor());
  c->fillRoundRect(EAR_R_X, EAR_R_Y, EAR_W, EAR_H, EAR_R, furColor());
  // inner ear shading
  c->fillRoundRect(EAR_L_X + 5, EAR_L_Y + 8, EAR_W - 10, EAR_H - 16, 6, furDarkColor());
  c->fillRoundRect(EAR_R_X + 5, EAR_R_Y + 8, EAR_W - 10, EAR_H - 16, 6, furDarkColor());
}

void HeenSkin::drawHead() {
  int y = HEAD_Y + (purrPhase_ ? 0 : 1);
  c->fillRoundRect(HEAD_X, y, HEAD_W, HEAD_H, HEAD_R, furColor());
  c->fillRoundRect(MUZZLE_X, MUZZLE_Y, MUZZLE_W, MUZZLE_H, MUZZLE_R, muzzleColor());
}

void HeenSkin::drawEyes() {
  int lx = EYE_L_X + gazeX_;
  int rx = EYE_R_X + gazeX_;
  int y  = EYE_Y   + gazeY_;
  int w = EYE_W, h = EYE_H, r = EYE_R;

  switch (expr_) {
    case FaceExpression::Happy:   h = 8;  y += 4; r = 4; break;
    case FaceExpression::Sleepy:  h = 3;  y += 8; r = 2; break;
    case FaceExpression::Sad:     h = 10; y += 2; r = 5; break;
    case FaceExpression::Angry:   h = 10; y += 2; r = 4; break;
    case FaceExpression::Focused: h = 8;  y += 2; r = 4; break;
    default: break;
  }

  if (blinking_) { h = 2; y += 8; r = 2; }

  // droopy eyelid line above each eye
  if (!blinking_ && expr_ != FaceExpression::Surprised) {
    c->drawLine(lx, y - 2, lx + w, y - 2, furDarkColor());
    c->drawLine(lx, y - 1, lx + w, y - 1, furDarkColor());
    c->drawLine(rx, y - 2, rx + w, y - 2, furDarkColor());
    c->drawLine(rx, y - 1, rx + w, y - 1, furDarkColor());
  }

  c->fillRoundRect(lx, y, w, h, r, eyeColor());
  c->fillRoundRect(rx, y, w, h, r, eyeColor());

  if (!blinking_ && h > 5) {
    int pr = h / 3 + 1;
    c->fillCircle(lx + w/2, y + h/2, pr, pupilColor());
    c->fillCircle(rx + w/2, y + h/2, pr, pupilColor());
    c->fillCircle(lx + w/2 - 2, y + h/2 - 2, 1, c->color565(220, 200, 160));
    c->fillCircle(rx + w/2 - 2, y + h/2 - 2, 1, c->color565(220, 200, 160));
  }

  if (expr_ == FaceExpression::Sad) {
    c->drawLine(lx, y, lx + w, y + 3, furDarkColor());
    c->drawLine(rx, y + 3, rx + w, y, furDarkColor());
  } else if (expr_ == FaceExpression::Angry) {
    c->drawLine(lx, y + 2, lx + w, y - 2, furDarkColor());
    c->drawLine(rx + w, y + 2, rx, y - 2, furDarkColor());
  }
}

void HeenSkin::drawNose() {
  c->fillEllipse(120, 73, 8, 5, noseColor());
  c->fillCircle(118, 72, 2, c->color565(120, 90, 80));
}

void HeenSkin::drawMouth() {
  int cx = 120;
  switch (expr_) {
    case FaceExpression::Happy:
      c->drawLine(cx, 78, cx - 10, 84, noseColor());
      c->drawLine(cx, 78, cx + 10, 84, noseColor());
      break;
    case FaceExpression::Sad:
      c->drawLine(cx - 10, 83, cx, 79, noseColor());
      c->drawLine(cx,      79, cx + 10, 83, noseColor());
      c->drawPixel(cx, 79, noseColor());
      break;
    case FaceExpression::Angry:
      c->drawLine(cx - 8, 82, cx - 1, 80, noseColor());
      c->drawLine(cx + 1, 80, cx + 8, 82, noseColor());
      c->drawFastHLine(cx - 1, 80, 3, noseColor());
      break;
    default:
      c->drawLine(cx - 6, 81, cx + 6, 81, noseColor());
      break;
  }
}

void HeenSkin::drawTongue() {
  c->fillEllipse(120, 88, 10, 7, tongueColor());
  c->drawLine(120, 84, 120, 92, c->color565(190, 70, 85));
}

void HeenSkin::drawAccent() {
  c->setTextDatum(middle_center);
  c->setTextSize(1);
  c->setTextColor(accentColor(), bgColor());
  switch (expr_) {
    case FaceExpression::Sleepy:   c->drawString("z",   182, 18); break;
    case FaceExpression::Sad:      c->drawString("...", 182, 16); break;
    case FaceExpression::Surprised:c->drawString("!",   182, 16); break;
    default: break;
  }
}

void HeenSkin::drawStatus(const String& status) {
  c->fillRoundRect(58, 112, 124, 14, 7, c->color565(196, 182, 150));
  c->drawRoundRect(58, 112, 124, 14, 7, c->color565(132, 110, 78));
  c->setTextDatum(middle_center);
  c->setTextColor(textColor(), bgColor());
  c->setTextSize(1);
  c->drawString(status, 120, STATUS_Y);
}
