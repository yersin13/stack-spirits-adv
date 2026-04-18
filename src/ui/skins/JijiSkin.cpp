#include "JijiSkin.h"
#include "../sprites/jiji.h"

namespace {
  constexpr int HEAD_X = 50, HEAD_Y = 22, HEAD_W = 140, HEAD_H = 88, HEAD_R = 30;
  constexpr int MUZZLE_X = 80, MUZZLE_Y = 68, MUZZLE_W = 80, MUZZLE_H = 26, MUZZLE_R = 12;
  // Ears (pointy, drawn as triangles)
  constexpr int EAR_L_X1 = 74,  EAR_L_Y1 = 28;
  constexpr int EAR_L_X2 = 92,  EAR_L_Y2 = 2;
  constexpr int EAR_L_X3 = 110, EAR_L_Y3 = 28;
  constexpr int EAR_R_X1 = 130, EAR_R_Y1 = 28;
  constexpr int EAR_R_X2 = 148, EAR_R_Y2 = 2;
  constexpr int EAR_R_X3 = 166, EAR_R_Y3 = 28;
  // Eyes: larger and rounder than Luna
  constexpr int EYE_L_X = 80, EYE_R_X = 136, EYE_Y = 50, EYE_W = 26, EYE_H = 22, EYE_R = 11;
  // Bow
  constexpr int BOW_X = 112, BOW_Y = 108;
  constexpr int STATUS_Y = 122;
}

uint16_t JijiSkin::bgColor()              { return c->color565(10, 10, 24); }
uint16_t JijiSkin::furColor()             { return c->color565(26, 26, 34); }
uint16_t JijiSkin::furShadowColor()       { return c->color565(14, 14, 20); }
uint16_t JijiSkin::furHighlightColor()    { return c->color565(56, 56, 70); }
uint16_t JijiSkin::muzzleColor()          { return c->color565(38, 38, 50); }
uint16_t JijiSkin::eyeColor()             { return c->color565(220, 170, 30); }
uint16_t JijiSkin::irisColor()            { return c->color565(248, 208, 84); }
uint16_t JijiSkin::pupilColor()           { return c->color565(10, 10, 16); }
uint16_t JijiSkin::noseColor()            { return c->color565(180, 80, 100); }
uint16_t JijiSkin::bowColor()             { return c->color565(200, 30, 50); }
uint16_t JijiSkin::accentColor()          { return c->color565(220, 170, 30); }
uint16_t JijiSkin::textColor()            { return c->color565(180, 180, 200); }
uint16_t JijiSkin::whiskerColor()         { return c->color565(104, 104, 124); }

void JijiSkin::drawFace(M5Canvas& canvas, FaceExpression expr,
                        bool blinking, int gazeX, int gazeY,
                        bool purrPhase, const String& status) {
  c = &canvas;
  expr_ = expr;
  blinking_ = blinking;
  gazeX_ = gazeX;
  gazeY_ = gazeY;
  purrPhase_ = purrPhase;

#ifdef HAS_JIJI_SPRITE
  c->pushImage(0, 0, 240, 135, jiji_bitmap);
#else
  drawBackdrop();
  drawEars();
  drawHead();
  drawChestFluff();
  drawWhiskers();
  drawEyes();
  drawNose();
  drawMouth();
  drawBow();
#endif

  drawAccent();
  drawStatus(status);
}

void JijiSkin::drawBackdrop() {
  c->fillSprite(bgColor());

  for (int y = 0; y < 44; y += 4) {
    const int shade = 18 + y / 2;
    c->drawFastHLine(0, y, 240, c->color565(shade, shade, 32 + y / 3));
  }

  c->fillRoundRect(28, 96, 184, 18, 9, furShadowColor());
  c->drawFastHLine(0, 110, 240, c->color565(40, 40, 64));
  c->drawFastHLine(0, 111, 240, c->color565(26, 26, 44));
}

void JijiSkin::drawEars() {
  c->fillTriangle(EAR_L_X1, EAR_L_Y1 + 4, EAR_L_X2, EAR_L_Y2 + 8, EAR_L_X3, EAR_L_Y3 + 4,
                  furShadowColor());
  c->fillTriangle(EAR_R_X1, EAR_R_Y1 + 4, EAR_R_X2, EAR_R_Y2 + 8, EAR_R_X3, EAR_R_Y3 + 4,
                  furShadowColor());
  c->fillTriangle(EAR_L_X1, EAR_L_Y1, EAR_L_X2, EAR_L_Y2, EAR_L_X3, EAR_L_Y3, furColor());
  c->fillTriangle(EAR_R_X1, EAR_R_Y1, EAR_R_X2, EAR_R_Y2, EAR_R_X3, EAR_R_Y3, furColor());
  c->fillTriangle(84, 26, 92, 10, 102, 26, c->color565(70, 52, 70));
  c->fillTriangle(138, 26, 148, 10, 156, 26, c->color565(70, 52, 70));
}

void JijiSkin::drawHead() {
  const int y = HEAD_Y + (purrPhase_ ? 0 : 1);
  c->fillRoundRect(HEAD_X, y + 5, HEAD_W, HEAD_H, HEAD_R, furShadowColor());
  c->fillRoundRect(HEAD_X, y, HEAD_W, HEAD_H, HEAD_R, furColor());
  c->fillRoundRect(HEAD_X + 16, y + 12, 44, 12, 6, furHighlightColor());
  c->fillRoundRect(MUZZLE_X, MUZZLE_Y, MUZZLE_W, MUZZLE_H, MUZZLE_R, muzzleColor());
  c->drawRoundRect(HEAD_X, y, HEAD_W, HEAD_H, HEAD_R, furHighlightColor());
  c->drawRoundRect(MUZZLE_X, MUZZLE_Y, MUZZLE_W, MUZZLE_H, MUZZLE_R, furHighlightColor());
}

void JijiSkin::drawChestFluff() {
  const int bob = purrPhase_ ? 0 : 1;
  c->fillTriangle(102, 102 + bob, 120, 86 + bob, 138, 102 + bob, c->color565(212, 210, 214));
  c->fillTriangle(106, 103 + bob, 120, 92 + bob, 134, 103 + bob, c->color565(248, 246, 248));
}

void JijiSkin::drawEyes() {
  int lx = EYE_L_X + gazeX_;
  int rx = EYE_R_X + gazeX_;
  int y  = EYE_Y + gazeY_;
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
    case FaceExpression::Focused:   h = 8;  y += 6; r = 4; break;
    default: break;
  }

  if (blinking_) {
    h = 2;
    y += 10;
    r = 2;
  }

  c->fillRoundRect(lx, y + 2, w, h, r, furShadowColor());
  c->fillRoundRect(rx, y + 2, w, h, r, furShadowColor());
  c->fillRoundRect(lx, y, w, h, r, eyeColor());
  c->fillRoundRect(rx, y, w, h, r, eyeColor());

  if (!blinking_ && expr_ != FaceExpression::Sleepy && h > 4) {
    const int cxL = lx + w / 2;
    const int cxR = rx + w / 2;
    const int cy  = y + h / 2;
    const int pr  = h / 3;

    if (pr > 3) {
      c->fillCircle(cxL, cy, pr + 1, irisColor());
      c->fillCircle(cxR, cy, pr + 1, irisColor());
    }

    c->fillCircle(cxL, cy, pr, pupilColor());
    c->fillCircle(cxR, cy, pr, pupilColor());

    drawEyeSparkles(lx, y, w, h);
    drawEyeSparkles(rx, y, w, h);

    if (expr_ == FaceExpression::Angry || expr_ == FaceExpression::Focused) {
      c->drawLine(lx + 2,     y - 4, lx + w - 6, y - 8, accentColor());
      c->drawLine(rx + w - 2, y - 4, rx + 6,     y - 8, accentColor());
    } else if (expr_ == FaceExpression::Sad) {
      c->drawLine(lx + 2,     y - 8, lx + w - 6, y - 4, accentColor());
      c->drawLine(rx + 6,     y - 4, rx + w - 2, y - 8, accentColor());
    } else if (expr_ == FaceExpression::Mischief) {
      c->drawLine(lx + 3,     y - 5, lx + w - 7, y - 7, accentColor());
      c->drawLine(rx + w - 3, y - 5, rx + 7,     y - 7, accentColor());
    }
  }
}

void JijiSkin::drawEyeSparkles(int x, int y, int w, int h) {
  const uint16_t shine = c->color565(255, 250, 220);
  const uint16_t cool  = c->color565(120, 150, 255);
  c->fillCircle(x + w / 3, y + h / 3, 2, shine);
  c->fillCircle(x + w / 3 + 4, y + h / 3 + 3, 1, cool);
}

void JijiSkin::drawNose() {
  c->fillTriangle(119, 72, 123, 72, 121, 76, noseColor());
  c->drawLine(121, 76, 121, 79, c->color565(140, 70, 86));
}

void JijiSkin::drawMouth() {
  const int cx = 121;
  const uint16_t mc = c->color565(160, 80, 100);
  const uint16_t soft = c->color565(120, 60, 80);

  switch (expr_) {
    case FaceExpression::Happy:
      c->drawLine(cx, 77, cx - 8, 83, mc);
      c->drawLine(cx, 77, cx + 8, 83, mc);
      c->fillCircle(cx - 8, 83, 1, mc);
      c->fillCircle(cx + 8, 83, 1, mc);
      break;
    case FaceExpression::Sad:
      c->drawLine(cx - 8, 83, cx, 79, mc);
      c->drawLine(cx, 79, cx + 8, 83, mc);
      c->fillCircle(cx, 79, 1, mc);
      break;
    case FaceExpression::Angry:
      c->drawLine(cx - 7, 82, cx, 79, mc);
      c->drawLine(cx, 79, cx + 7, 82, mc);
      c->drawFastHLine(cx - 2, 78, 5, mc);
      break;
    case FaceExpression::Focused:
      c->drawFastHLine(cx - 5, 80, 10, mc);
      break;
    case FaceExpression::Surprised:
    case FaceExpression::Scared:
      c->fillCircle(cx, 82, 4, mc);
      c->fillCircle(cx, 82, 2, muzzleColor());
      break;
    case FaceExpression::Mischief:
      c->drawLine(cx - 6, 81, cx, 78, mc);
      c->drawLine(cx, 78, cx + 8, 82, mc);
      c->fillCircle(cx + 8, 82, 1, mc);
      break;
    default:
      c->drawLine(cx - 5, 80, cx + 5, 80, soft);
      c->fillCircle(cx - 5, 80, 1, soft);
      c->fillCircle(cx + 5, 80, 1, soft);
      break;
  }
}

void JijiSkin::drawBow() {
  const int bob = purrPhase_ ? 0 : 1;
  const uint16_t outline = c->color565(120, 18, 34);

  c->fillTriangle(BOW_X - 11, BOW_Y - 5 + bob, BOW_X, BOW_Y + bob, BOW_X - 11, BOW_Y + 5 + bob,
                  bowColor());
  c->fillTriangle(BOW_X + 11, BOW_Y - 5 + bob, BOW_X, BOW_Y + bob, BOW_X + 11, BOW_Y + 5 + bob,
                  bowColor());
  c->drawTriangle(BOW_X - 11, BOW_Y - 5 + bob, BOW_X, BOW_Y + bob, BOW_X - 11, BOW_Y + 5 + bob,
                  outline);
  c->drawTriangle(BOW_X + 11, BOW_Y - 5 + bob, BOW_X, BOW_Y + bob, BOW_X + 11, BOW_Y + 5 + bob,
                  outline);
  c->fillCircle(BOW_X, BOW_Y + bob, 3, c->color565(230, 60, 80));
}

void JijiSkin::drawWhiskers() {
  const int lift = (expr_ == FaceExpression::Happy || expr_ == FaceExpression::Mischief) ? -2 : 0;
  const int drop = (expr_ == FaceExpression::Sad || expr_ == FaceExpression::Sleepy) ? 2 : 0;

  c->drawLine(50, 80 + lift + drop, 82, 78 + lift, whiskerColor());
  c->drawLine(50, 84 + drop,        82, 82,        whiskerColor());
  c->drawLine(50, 88 + drop,        82, 86 - lift, whiskerColor());
  c->drawLine(190, 80 + lift + drop, 158, 78 + lift, whiskerColor());
  c->drawLine(190, 84 + drop,        158, 82,        whiskerColor());
  c->drawLine(190, 88 + drop,        158, 86 - lift, whiskerColor());
}

void JijiSkin::drawAccent() {
  c->setTextDatum(middle_center);
  c->setTextSize(1);
  c->setTextColor(accentColor(), bgColor());

  switch (expr_) {
    case FaceExpression::Sleepy:    c->drawString("z", 182, 18); break;
    case FaceExpression::Surprised: c->drawString("!", 182, 16); break;
    case FaceExpression::Curious:   c->drawString("?", 182, 16); break;
    case FaceExpression::Scared:    c->drawString("!!", 182, 16); break;
    case FaceExpression::Mischief:  c->drawString("*", 182, 16); break;
    default: break;
  }
}

void JijiSkin::drawStatus(const String& status) {
  c->setTextDatum(middle_center);
  c->setTextColor(textColor(), bgColor());
  c->setTextSize(1);
  c->drawString(status, 120, STATUS_Y);
}
