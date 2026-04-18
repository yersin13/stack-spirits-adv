#include "TotoroSkin.h"
#include "../sprites/totoro.h"

namespace {
  // Head / body
  constexpr int HEAD_X = 48,  HEAD_Y = 18, HEAD_W = 144, HEAD_H = 100, HEAD_R = 36;
  // Ears (small round bumps on top)
  constexpr int EAR_L_X = 78,  EAR_L_Y = 14, EAR_R_X = 150, EAR_R_Y = 14, EAR_R = 14;
  // Eyes
  constexpr int EYE_L_X = 72,  EYE_R_X = 130, EYE_Y = 44, EYE_W = 38, EYE_H = 30, EYE_R = 14;
  // Nose
  constexpr int NOSE_X = 112, NOSE_Y = 76, NOSE_W = 16, NOSE_H = 8, NOSE_R = 4;
  // Belly light patch
  constexpr int BELLY_X = 70, BELLY_Y = 82, BELLY_W = 100, BELLY_H = 30, BELLY_R = 12;
  // Status
  constexpr int STATUS_Y = 122;
}

uint16_t TotoroSkin::bgColor()        { return c->color565( 26,  46,  18); }
uint16_t TotoroSkin::bodyColor()      { return c->color565(130, 140, 150); }
uint16_t TotoroSkin::bellyColor()     { return c->color565(220, 225, 215); }
uint16_t TotoroSkin::eyeWhiteColor()  { return c->color565(240, 242, 238); }
uint16_t TotoroSkin::pupilColor()     { return c->color565( 20,  24,  30); }
uint16_t TotoroSkin::noseColor()      { return c->color565( 60,  40,  50); }
uint16_t TotoroSkin::accentColor()    { return c->color565(180, 220, 100); }
uint16_t TotoroSkin::textColor()      { return c->color565(200, 220, 180); }

void TotoroSkin::drawFace(M5Canvas& canvas, FaceExpression expr,
                          bool blinking, int gazeX, int gazeY,
                          bool purrPhase, const String& status) {
  c = &canvas; expr_ = expr; blinking_ = blinking;
  gazeX_ = gazeX; gazeY_ = gazeY; purrPhase_ = purrPhase;

#ifdef HAS_TOTORO_SPRITE
  c->pushImage(0, 0, 240, 135, totoro_bitmap);
#else
  c->fillSprite(bgColor());
  drawBody();
  drawEars();
  drawBelly();
  drawEyes();
  drawNose();
  drawMouth();
  drawWhiskers();
#endif

  drawAccent();
  drawStatus(status);
}

void TotoroSkin::drawBody() {
  int y = HEAD_Y + (purrPhase_ ? 0 : 1);
  c->fillRoundRect(HEAD_X, y, HEAD_W, HEAD_H, HEAD_R, bodyColor());
}

void TotoroSkin::drawEars() {
  c->fillCircle(EAR_L_X, EAR_L_Y, EAR_R, bodyColor());
  c->fillCircle(EAR_R_X, EAR_R_Y, EAR_R, bodyColor());
  // inner ear tip
  c->fillCircle(EAR_L_X, EAR_L_Y - 4, 6, c->color565(100, 108, 116));
  c->fillCircle(EAR_R_X, EAR_R_Y - 4, 6, c->color565(100, 108, 116));
}

void TotoroSkin::drawBelly() {
  c->fillRoundRect(BELLY_X, BELLY_Y, BELLY_W, BELLY_H, BELLY_R, bellyColor());
  // chevron marks (>>) in belly
  uint16_t mark = c->color565(150, 160, 145);
  int cx = 120, cy = 91;
  c->drawLine(cx - 14, cy - 5, cx - 8, cy, mark);
  c->drawLine(cx - 8,  cy,     cx - 14, cy + 5, mark);
  c->drawLine(cx - 6,  cy - 5, cx,      cy, mark);
  c->drawLine(cx,      cy,     cx - 6,  cy + 5, mark);
  c->drawLine(cx + 2,  cy - 5, cx + 8,  cy, mark);
  c->drawLine(cx + 8,  cy,     cx + 2,  cy + 5, mark);
}

void TotoroSkin::drawEyes() {
  int lx = EYE_L_X + gazeX_;
  int rx = EYE_R_X + gazeX_;
  int y  = EYE_Y   + gazeY_;
  int w  = EYE_W, h = EYE_H, r = EYE_R;

  switch (expr_) {
    case FaceExpression::Happy:    h = 12; y += 6; r = 6; break;
    case FaceExpression::Sleepy:   h = 4;  y += 12; r = 2; break;
    case FaceExpression::Surprised:h = 34; y -= 4; r = 16; break;
    case FaceExpression::Scared:   h = 30; y -= 2; r = 14; break;
    case FaceExpression::Sad:      h = 12; y += 6; r = 6; break;
    case FaceExpression::Angry:    h = 14; y += 4; r = 6; break;
    default: break;
  }

  if (blinking_) { h = 3; y += 12; r = 2; }

  c->fillRoundRect(lx, y, w, h, r, eyeWhiteColor());
  c->fillRoundRect(rx, y, w, h, r, eyeWhiteColor());

  if (!blinking_ && expr_ != FaceExpression::Sleepy) {
    int pr = (h > 10) ? 9 : 4;
    c->fillCircle(lx + w/2, y + h/2, pr, pupilColor());
    c->fillCircle(rx + w/2, y + h/2, pr, pupilColor());
    // shine
    c->fillCircle(lx + w/2 - 3, y + h/2 - 3, 2, eyeWhiteColor());
    c->fillCircle(rx + w/2 - 3, y + h/2 - 3, 2, eyeWhiteColor());
  }

  if (expr_ == FaceExpression::Angry) {
    c->drawLine(lx, y, lx + w, y + 6, pupilColor());
    c->drawLine(rx + w, y, rx, y + 6, pupilColor());
  } else if (expr_ == FaceExpression::Sad) {
    c->drawLine(lx, y + 4, lx + w, y, pupilColor());
    c->drawLine(rx, y, rx + w, y + 4, pupilColor());
  }
}

void TotoroSkin::drawNose() {
  c->fillRoundRect(NOSE_X, NOSE_Y, NOSE_W, NOSE_H, NOSE_R, noseColor());
}

void TotoroSkin::drawMouth() {
  int cx = 120;
  switch (expr_) {
    case FaceExpression::Happy:
      c->drawLine(cx - 14, 86, cx - 6, 92, pupilColor());
      c->drawLine(cx + 14, 86, cx + 6, 92, pupilColor());
      break;
    case FaceExpression::Sad:
      c->drawLine(cx - 12, 90, cx,     94, pupilColor());
      c->drawLine(cx,      94, cx + 12, 90, pupilColor());
      c->drawPixel(cx, 94, pupilColor());
      break;
    case FaceExpression::Angry:
      c->drawLine(cx - 12, 92, cx - 2, 88, pupilColor());
      c->drawLine(cx + 2, 88, cx + 12, 92, pupilColor());
      c->drawFastHLine(cx - 2, 88, 5, pupilColor());
      break;
    case FaceExpression::Surprised:
      c->fillCircle(cx, 90, 6, pupilColor());
      break;
    default:
      c->drawLine(cx - 10, 88, cx + 10, 88, pupilColor());
      break;
  }
}

void TotoroSkin::drawWhiskers() {
  uint16_t wc = c->color565(180, 185, 178);
  // left whiskers
  c->drawLine( 56, 80,  88, 84, wc);
  c->drawLine( 56, 85,  88, 86, wc);
  c->drawLine( 56, 90,  88, 88, wc);
  // right whiskers
  c->drawLine(184, 80, 152, 84, wc);
  c->drawLine(184, 85, 152, 86, wc);
  c->drawLine(184, 90, 152, 88, wc);
}

void TotoroSkin::drawAccent() {
  c->setTextDatum(middle_center);
  c->setTextSize(1);
  c->setTextColor(accentColor(), bgColor());
  switch (expr_) {
    case FaceExpression::Sleepy:    c->drawString("Z",  185, 18); break;
    case FaceExpression::Surprised: c->drawString("!",  185, 16); break;
    case FaceExpression::Curious:   c->drawString("?",  185, 16); break;
    case FaceExpression::Confused:  c->drawString("??", 185, 16); break;
    case FaceExpression::Sad:       c->drawString("...", 185, 16); break;
    default: break;
  }
}

void TotoroSkin::drawStatus(const String& status) {
  c->fillRoundRect(58, 114, 124, 14, 7, c->color565(38, 56, 28));
  c->drawRoundRect(58, 114, 124, 14, 7, c->color565(92, 118, 74));
  c->setTextDatum(middle_center);
  c->setTextColor(textColor(), bgColor());
  c->setTextSize(1);
  c->drawString(status, 120, STATUS_Y);
}
