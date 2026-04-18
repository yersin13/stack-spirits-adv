#include "CalciferSkin.h"

uint16_t CalciferSkin::bgColor()       { return c->color565( 13,   8,   0); }
uint16_t CalciferSkin::coalColor()     { return c->color565( 38,  28,  18); }
uint16_t CalciferSkin::flameOuter()    { return c->color565(200,  60,   0); }
uint16_t CalciferSkin::flameMid()      { return c->color565(240, 140,   0); }
uint16_t CalciferSkin::flameInner()    { return c->color565(255, 230,  80); }
uint16_t CalciferSkin::eyeGlowColor()  { return c->color565(255, 200,  20); }
uint16_t CalciferSkin::accentColor()   { return c->color565(255, 160,   0); }
uint16_t CalciferSkin::textColor()     { return c->color565(220, 130,  40); }

void CalciferSkin::drawFace(M5Canvas& canvas, FaceExpression expr,
                            bool blinking, int gazeX, int gazeY,
                            bool purrPhase, const String& status) {
  c = &canvas; expr_ = expr; blinking_ = blinking;
  gazeX_ = gazeX; gazeY_ = gazeY; purrPhase_ = purrPhase;

  c->fillSprite(bgColor());
  drawCoalBase();
  drawFlames();
  drawEyes();
  drawMouth();
  drawEmbers();
  drawAccent();
  drawStatus(status);
}

void CalciferSkin::drawCoalBase() {
  // dark coal oval at the bottom
  c->fillEllipse(120, 98, 70, 30, coalColor());
  c->fillEllipse(120, 96, 58, 22, c->color565(50, 36, 22));
}

void CalciferSkin::drawFlames() {
  // animated flicker: purrPhase_ shifts flame height ±4px
  int flicker = purrPhase_ ? 0 : 4;

  // outer flame (dark red/orange) — wide base
  c->fillTriangle( 60, 88,  90, 20 - flicker, 120, 72, flameOuter());
  c->fillTriangle( 80, 88, 120, 14 - flicker, 155, 80, flameOuter());
  c->fillTriangle(120, 80, 155, 18 - flicker, 180, 88, flameOuter());
  c->fillTriangle( 60, 88, 120, 72, 180, 88, flameOuter());

  // mid flame (orange)
  c->fillTriangle( 78, 86,  98, 30 - flicker, 128, 76, flameMid());
  c->fillTriangle( 98, 86, 128, 24 - flicker, 158, 78, flameMid());
  c->fillTriangle( 78, 86, 128, 76, 158, 78, flameMid());

  // inner flame (bright yellow, narrow)
  c->fillTriangle( 96, 84, 116, 42 - flicker, 138, 78, flameInner());
  c->fillTriangle( 96, 84, 138, 78, 148, 84, flameInner());

  // base fill to blend flames into coal
  c->fillRect(60, 82, 120, 14, flameOuter());
  c->fillEllipse(120, 86, 60, 18, flameMid());
}

void CalciferSkin::drawEyes() {
  int lx = 88  + gazeX_;
  int rx = 140 + gazeX_;
  int y  = 60  + gazeY_;
  int r  = 10;

  switch (expr_) {
    case FaceExpression::Surprised:
    case FaceExpression::Scared:   r = 14; y -= 4; break;
    case FaceExpression::Happy:    r = 7;  y += 4; break;
    case FaceExpression::Angry:    r = 8;  y += 2; break;
    case FaceExpression::Sleepy:   r = 4;  y += 8; break;
    case FaceExpression::Focused:  r = 7;  y += 3; break;
    default: break;
  }

  if (blinking_) { r = 2; y += 10; }

  // glow halo
  c->fillCircle(lx, y, r + 4, c->color565(100, 50, 0));
  c->fillCircle(rx, y, r + 4, c->color565(100, 50, 0));
  // eye
  c->fillCircle(lx, y, r, eyeGlowColor());
  c->fillCircle(rx, y, r, eyeGlowColor());
  // pupil (dark slit)
  if (!blinking_) {
    c->fillEllipse(lx, y, r/3, r - 2, c->color565(20, 10, 0));
    c->fillEllipse(rx, y, r/3, r - 2, c->color565(20, 10, 0));
  }

  if (expr_ == FaceExpression::Angry) {
    c->drawLine(lx - r, y - r/2, lx + r, y - r + 2, c->color565(200, 60, 0));
    c->drawLine(rx + r, y - r/2, rx - r, y - r + 2, c->color565(200, 60, 0));
  } else if (expr_ == FaceExpression::Focused) {
    c->drawFastHLine(lx - r + 2, y - r - 1, r * 2 - 3, c->color565(255, 180, 40));
    c->drawFastHLine(rx - r + 2, y - r - 1, r * 2 - 3, c->color565(255, 180, 40));
  }
}

void CalciferSkin::drawMouth() {
  int cx = 120, my = 84;
  switch (expr_) {
    case FaceExpression::Happy:
      c->fillEllipse(cx, my, 16, 8, c->color565(180, 60, 0));
      c->fillEllipse(cx, my + 4, 12, 5, flameInner());
      break;
    case FaceExpression::Sad:
      c->drawLine(cx - 10, my + 2, cx, my - 2, c->color565(160, 60, 0));
      c->drawLine(cx, my - 2, cx + 10, my + 2, c->color565(160, 60, 0));
      break;
    case FaceExpression::Focused:
      c->drawFastHLine(cx - 10, my + 1, 21, c->color565(190, 90, 0));
      c->drawFastHLine(cx - 6, my + 4, 13, flameInner());
      break;
    case FaceExpression::Surprised:
      c->fillCircle(cx, my + 2, 8, c->color565(160, 50, 0));
      c->fillCircle(cx, my + 4, 5, flameInner());
      break;
    default:
      // jagged open mouth
      c->drawLine(cx - 12, my, cx - 6, my + 4, c->color565(160, 60, 0));
      c->drawLine(cx - 6, my + 4, cx, my, c->color565(160, 60, 0));
      c->drawLine(cx, my, cx + 6, my + 4, c->color565(160, 60, 0));
      c->drawLine(cx + 6, my + 4, cx + 12, my, c->color565(160, 60, 0));
      break;
  }
}

void CalciferSkin::drawEmbers() {
  // small scattered ember dots, phase-animated
  uint16_t ec = c->color565(255, 180, 0);
  if (purrPhase_) {
    c->fillCircle( 52, 55, 2, ec);
    c->fillCircle(185, 48, 2, ec);
    c->fillCircle( 44, 72, 2, ec);
    c->fillCircle(196, 66, 2, ec);
  } else {
    c->fillCircle( 48, 48, 2, ec);
    c->fillCircle(190, 60, 2, ec);
    c->fillCircle( 56, 68, 2, ec);
    c->fillCircle(182, 44, 2, ec);
  }
}

void CalciferSkin::drawAccent() {
  c->setTextDatum(middle_center);
  c->setTextSize(1);
  c->setTextColor(accentColor(), bgColor());
  switch (expr_) {
    case FaceExpression::Surprised: c->drawString("!",  185, 16); break;
    case FaceExpression::Angry:     c->drawString("##", 185, 16); break;
    case FaceExpression::Focused:   c->drawString("=",  185, 16); break;
    default: break;
  }
}

void CalciferSkin::drawStatus(const String& status) {
  c->fillRoundRect(52, 118, 136, 14, 7, c->color565(42, 20, 4));
  c->drawRoundRect(52, 118, 136, 14, 7, c->color565(104, 52, 8));
  c->setTextDatum(middle_center);
  c->setTextColor(textColor(), bgColor());
  c->setTextSize(1);
  c->drawString(status, 120, 126);
}
