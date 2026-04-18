#include "JijiSkin.h"
#include "../sprites/jiji.h"

namespace {
  constexpr int HEAD_X = 50, HEAD_Y = 22, HEAD_W = 140, HEAD_H = 88, HEAD_R = 30;
  constexpr int MUZZLE_X = 80, MUZZLE_Y = 68, MUZZLE_W = 80, MUZZLE_H = 26, MUZZLE_R = 12;
  // Ears (pointy — drawn as triangles)
  constexpr int EAR_L_X1 = 74,  EAR_L_Y1 = 28;
  constexpr int EAR_L_X2 = 92,  EAR_L_Y2 = 2;
  constexpr int EAR_L_X3 = 110, EAR_L_Y3 = 28;
  constexpr int EAR_R_X1 = 130, EAR_R_Y1 = 28;
  constexpr int EAR_R_X2 = 148, EAR_R_Y2 = 2;
  constexpr int EAR_R_X3 = 166, EAR_R_Y3 = 28;
  // Eyes — larger and rounder than Luna
  constexpr int EYE_L_X = 80, EYE_R_X = 136, EYE_Y = 50, EYE_W = 26, EYE_H = 22, EYE_R = 11;
  // Bow
  constexpr int BOW_X = 112, BOW_Y = 108;
  constexpr int STATUS_Y = 122;
}

uint16_t JijiSkin::bgColor()     { return c->color565( 10,  10,  24); }
uint16_t JijiSkin::furColor()    { return c->color565( 28,  28,  36); }
uint16_t JijiSkin::eyeColor()    { return c->color565(220, 170,  30); }
uint16_t JijiSkin::pupilColor()  { return c->color565( 10,  10,  16); }
uint16_t JijiSkin::noseColor()   { return c->color565(180,  80, 100); }
uint16_t JijiSkin::bowColor()    { return c->color565(200,  30,  50); }
uint16_t JijiSkin::accentColor() { return c->color565(220, 170,  30); }
uint16_t JijiSkin::textColor()   { return c->color565(180, 180, 200); }

void JijiSkin::drawFace(M5Canvas& canvas, FaceExpression expr,
                        bool blinking, int gazeX, int gazeY,
                        bool purrPhase, const String& status) {
  c = &canvas; expr_ = expr; blinking_ = blinking;
  gazeX_ = gazeX; gazeY_ = gazeY; purrPhase_ = purrPhase;

#ifdef HAS_JIJI_SPRITE
  c->pushImage(0, 0, 240, 135, jiji_bitmap);
#else
  c->fillSprite(bgColor());
  drawEars();
  drawHead();
  drawWhiskers();
  drawEyes();
  drawNose();
  drawMouth();
  drawBow();
#endif

  drawAccent();
  drawStatus(status);
}

void JijiSkin::drawEars() {
  c->fillTriangle(EAR_L_X1, EAR_L_Y1, EAR_L_X2, EAR_L_Y2, EAR_L_X3, EAR_L_Y3, furColor());
  c->fillTriangle(EAR_R_X1, EAR_R_Y1, EAR_R_X2, EAR_R_Y2, EAR_R_X3, EAR_R_Y3, furColor());
}

void JijiSkin::drawHead() {
  int y = HEAD_Y + (purrPhase_ ? 0 : 1);
  c->fillRoundRect(HEAD_X, y, HEAD_W, HEAD_H, HEAD_R, furColor());
  c->fillRoundRect(MUZZLE_X, MUZZLE_Y, MUZZLE_W, MUZZLE_H, MUZZLE_R,
                   c->color565(40, 40, 52));
}

void JijiSkin::drawEyes() {
  int lx = EYE_L_X + gazeX_;
  int rx = EYE_R_X + gazeX_;
  int y  = EYE_Y   + gazeY_;
  int w = EYE_W, h = EYE_H, r = EYE_R;

  switch (expr_) {
    case FaceExpression::Happy:     h = 10; y += 6; r = 5; break;
    case FaceExpression::Curious:   h = 18; w = 24; r = 9; break;
    case FaceExpression::Sleepy:    h = 3;  y += 10; r = 2; break;
    case FaceExpression::Surprised: h = 26; y -= 2; r = 12; break;
    case FaceExpression::Scared:    h = 24; y -= 1; r = 11; break;
    case FaceExpression::Angry:     h = 14; y += 2; r = 6; break;
    case FaceExpression::Sad:       h = 12; y += 4; r = 6; break;
    case FaceExpression::Mischief:  h = 12; y += 2; r = 6; break;
    default: break;
  }

  if (blinking_) { h = 2; y += 10; r = 2; }

  c->fillRoundRect(lx, y, w, h, r, eyeColor());
  c->fillRoundRect(rx, y, w, h, r, eyeColor());

  if (!blinking_ && expr_ != FaceExpression::Sleepy && h > 4) {
    int pr = h / 3;
    c->fillCircle(lx + w/2, y + h/2, pr, pupilColor());
    c->fillCircle(rx + w/2, y + h/2, pr, pupilColor());
    c->fillCircle(lx + w/2 - 2, y + h/2 - 2, 1, c->color565(255, 255, 200));
    c->fillCircle(rx + w/2 - 2, y + h/2 - 2, 1, c->color565(255, 255, 200));
  }
}

void JijiSkin::drawNose() {
  c->fillTriangle(119, 72, 123, 72, 121, 76, noseColor());
}

void JijiSkin::drawMouth() {
  int cx = 121;
  switch (expr_) {
    case FaceExpression::Happy:
      c->drawLine(cx, 77, cx - 8, 83, c->color565(160, 80, 100));
      c->drawLine(cx, 77, cx + 8, 83, c->color565(160, 80, 100));
      break;
    case FaceExpression::Sad:
      c->drawLine(cx - 8, 83, cx, 79, c->color565(160, 80, 100));
      c->drawLine(cx,     79, cx + 8, 83, c->color565(160, 80, 100));
      break;
    case FaceExpression::Angry:
      c->drawLine(cx - 7, 82, cx, 79, c->color565(160, 80, 100));
      c->drawLine(cx,     79, cx + 7, 82, c->color565(160, 80, 100));
      break;
    default:
      c->drawLine(cx - 5, 80, cx + 5, 80, c->color565(120, 60, 80));
      break;
  }
}

void JijiSkin::drawBow() {
  // two triangles forming a bow tie
  c->fillTriangle(BOW_X - 10, BOW_Y - 5, BOW_X, BOW_Y, BOW_X - 10, BOW_Y + 5, bowColor());
  c->fillTriangle(BOW_X + 10, BOW_Y - 5, BOW_X, BOW_Y, BOW_X + 10, BOW_Y + 5, bowColor());
  c->fillCircle(BOW_X, BOW_Y, 3, c->color565(230, 60, 80));
}

void JijiSkin::drawWhiskers() {
  uint16_t wc = c->color565(80, 80, 100);
  c->drawLine(50,  80, 82, 78, wc);
  c->drawLine(50,  84, 82, 82, wc);
  c->drawLine(50,  88, 82, 86, wc);
  c->drawLine(190, 80, 158, 78, wc);
  c->drawLine(190, 84, 158, 82, wc);
  c->drawLine(190, 88, 158, 86, wc);
}

void JijiSkin::drawAccent() {
  c->setTextDatum(middle_center);
  c->setTextSize(1);
  c->setTextColor(accentColor(), bgColor());
  switch (expr_) {
    case FaceExpression::Sleepy:    c->drawString("z",  182, 18); break;
    case FaceExpression::Surprised: c->drawString("!",  182, 16); break;
    case FaceExpression::Curious:   c->drawString("?",  182, 16); break;
    default: break;
  }
}

void JijiSkin::drawStatus(const String& status) {
  c->setTextDatum(middle_center);
  c->setTextColor(textColor(), bgColor());
  c->setTextSize(1);
  c->drawString(status, 120, STATUS_Y);
}
