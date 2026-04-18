#include "FaceManager.h"

namespace {
  constexpr int SCREEN_W = 240;
  constexpr int SCREEN_H = 135;

  // Head
  constexpr int HEAD_X = 52;
  constexpr int HEAD_Y = 26;
  constexpr int HEAD_W = 136;
  constexpr int HEAD_H = 82;
  constexpr int HEAD_R = 26;

  // Ears
  constexpr int LEFT_EAR_X1 = 76;
  constexpr int LEFT_EAR_Y1 = 30;
  constexpr int LEFT_EAR_X2 = 96;
  constexpr int LEFT_EAR_Y2 = 4;
  constexpr int LEFT_EAR_X3 = 116;
  constexpr int LEFT_EAR_Y3 = 30;

  constexpr int RIGHT_EAR_X1 = 124;
  constexpr int RIGHT_EAR_Y1 = 30;
  constexpr int RIGHT_EAR_X2 = 144;
  constexpr int RIGHT_EAR_Y2 = 4;
  constexpr int RIGHT_EAR_X3 = 164;
  constexpr int RIGHT_EAR_Y3 = 30;

  // Inner ears
  constexpr int LEFT_INNER_X1 = 86;
  constexpr int LEFT_INNER_Y1 = 28;
  constexpr int LEFT_INNER_X2 = 96;
  constexpr int LEFT_INNER_Y2 = 14;
  constexpr int LEFT_INNER_X3 = 106;
  constexpr int LEFT_INNER_Y3 = 28;

  constexpr int RIGHT_INNER_X1 = 134;
  constexpr int RIGHT_INNER_Y1 = 28;
  constexpr int RIGHT_INNER_X2 = 144;
  constexpr int RIGHT_INNER_Y2 = 14;
  constexpr int RIGHT_INNER_X3 = 154;
  constexpr int RIGHT_INNER_Y3 = 28;

  // Muzzle
  constexpr int MUZZLE_X = 78;
  constexpr int MUZZLE_Y = 66;
  constexpr int MUZZLE_W = 84;
  constexpr int MUZZLE_H = 28;
  constexpr int MUZZLE_R = 14;

  // Eyes
  constexpr int LEFT_EYE_BASE_X = 82;
  constexpr int RIGHT_EYE_BASE_X = 134;
  constexpr int EYE_BASE_Y = 54;
  constexpr int EYE_W = 24;
  constexpr int EYE_H = 18;
  constexpr int EYE_R = 9;

  // Nose / mouth
  constexpr int NOSE_X = 120;
  constexpr int NOSE_Y = 74;
  constexpr int MOUTH_Y = 86;

  // Paws
  constexpr int LEFT_PAW_X = 94;
  constexpr int RIGHT_PAW_X = 146;
  constexpr int PAW_Y = 100;
  constexpr int PAW_W = 16;
  constexpr int PAW_H = 10;
  constexpr int PAW_R = 5;

  // Cheeks
  constexpr int LEFT_CHEEK_X = 78;
  constexpr int RIGHT_CHEEK_X = 162;
  constexpr int CHEEK_Y = 84;
  constexpr int CHEEK_R = 4;

  constexpr int STATUS_Y = 119;
}

FaceManager::FaceManager() : canvas(&M5.Display) {}

void FaceManager::begin() {
  canvas.setColorDepth(16);
  canvasReady = canvas.createSprite(SCREEN_W, SCREEN_H);

  lastBlinkAt = millis();
  lastAnimAt = millis();
  dirty = true;

  if (canvasReady) {
    drawFace();
  } else {
    M5.Display.fillScreen(TFT_BLACK);
    M5.Display.setTextDatum(middle_center);
    M5.Display.setTextColor(TFT_WHITE, TFT_BLACK);
    M5.Display.drawString("Canvas failed", 120, 67);
  }
}

void FaceManager::update() {
  if (!canvasReady) return;

  updateAnimationState();

  if (dirty) {
    drawFace();
  }
}

void FaceManager::updateAnimationState() {
  const unsigned long now = millis();
  bool changed = false;

  if (!blinking && now - lastBlinkAt > 3600) {
    blinking = true;
    blinkStartedAt = now;
    lastBlinkAt = now;
    changed = true;
  }

  if (blinking && now - blinkStartedAt > 120) {
    blinking = false;
    changed = true;
  }

  if (now - lastAnimAt > 700) {
    lastAnimAt = now;
    purrPhase = !purrPhase;

    int newX = 0;
    int newY = 0;

    switch (currentExpression) {
      case FaceExpression::Idle:
        newX = purrPhase ? -2 : 2;
        newY = 0;
        break;
      case FaceExpression::Happy:
        newX = 0;
        newY = 0;
        break;
      case FaceExpression::Curious:
        newX = 5;
        newY = -4;
        break;
      case FaceExpression::Sleepy:
        newX = 0;
        newY = 2;
        break;
      case FaceExpression::Surprised:
        newX = 0;
        newY = -2;
        break;
      case FaceExpression::Scared:
        newX = 0;
        newY = -3;
        break;
      case FaceExpression::Angry:
        newX = 0;
        newY = 0;
        break;
      case FaceExpression::Sad:
        newX = -2;
        newY = 2;
        break;
      case FaceExpression::Mischief:
        newX = 5;
        newY = 0;
        break;
      case FaceExpression::Confused:
        newX = 3;
        newY = -1;
        break;
      case FaceExpression::Focused:
        newX = 0;
        newY = 0;
        break;
      case FaceExpression::LookLeft:
        newX = -8;
        newY = 0;
        break;
      case FaceExpression::LookRight:
        newX = 8;
        newY = 0;
        break;
      case FaceExpression::LookUp:
        newX = 0;
        newY = -7;
        break;
      case FaceExpression::LookDown:
        newX = 0;
        newY = 6;
        break;
    }

    if (newX != gazeOffsetX || newY != gazeOffsetY) {
      gazeOffsetX = newX;
      gazeOffsetY = newY;
      changed = true;
    }

    if (currentExpression == FaceExpression::Idle) {
      changed = true;
    }
  }

  if (changed) dirty = true;
}

void FaceManager::showExpression(FaceExpression expr) {
  if (currentExpression != expr) {
    currentExpression = expr;
    dirty = true;
  }
}

void FaceManager::showStatusText(const char* text) {
  String next = text;
  if (currentStatus != next) {
    currentStatus = next;
    dirty = true;
  }
}

void FaceManager::drawFace() {
  canvas.fillSprite(TFT_BLACK);

  drawPaws();
  drawEars();
  drawHead();
  drawCheeks();
  drawBrows();
  drawEyes();
  drawMouth();
  drawPurrMarks();
  drawStateAccent();
  drawStatus();

  canvas.pushSprite(0, 0);
  dirty = false;
}

void FaceManager::drawPaws() {
  canvas.fillRoundRect(LEFT_PAW_X, PAW_Y, PAW_W, PAW_H, PAW_R, pawColor());
  canvas.drawRoundRect(LEFT_PAW_X, PAW_Y, PAW_W, PAW_H, PAW_R, pawOutlineColor());
  canvas.drawFastVLine(LEFT_PAW_X + 5, PAW_Y + 3, 4, pawOutlineColor());
  canvas.drawFastVLine(LEFT_PAW_X + 10, PAW_Y + 3, 4, pawOutlineColor());

  canvas.fillRoundRect(RIGHT_PAW_X, PAW_Y, PAW_W, PAW_H, PAW_R, pawColor());
  canvas.drawRoundRect(RIGHT_PAW_X, PAW_Y, PAW_W, PAW_H, PAW_R, pawOutlineColor());
  canvas.drawFastVLine(RIGHT_PAW_X + 5, PAW_Y + 3, 4, pawOutlineColor());
  canvas.drawFastVLine(RIGHT_PAW_X + 10, PAW_Y + 3, 4, pawOutlineColor());
}

void FaceManager::drawEars() {
  canvas.fillTriangle(
    LEFT_EAR_X1, LEFT_EAR_Y1,
    LEFT_EAR_X2, LEFT_EAR_Y2,
    LEFT_EAR_X3, LEFT_EAR_Y3,
    furColor()
  );

  canvas.fillTriangle(
    RIGHT_EAR_X1, RIGHT_EAR_Y1,
    RIGHT_EAR_X2, RIGHT_EAR_Y2,
    RIGHT_EAR_X3, RIGHT_EAR_Y3,
    furColor()
  );

  canvas.fillTriangle(
    LEFT_INNER_X1, LEFT_INNER_Y1,
    LEFT_INNER_X2, LEFT_INNER_Y2,
    LEFT_INNER_X3, LEFT_INNER_Y3,
    earInnerColor()
  );

  canvas.fillTriangle(
    RIGHT_INNER_X1, RIGHT_INNER_Y1,
    RIGHT_INNER_X2, RIGHT_INNER_Y2,
    RIGHT_INNER_X3, RIGHT_INNER_Y3,
    earInnerColor()
  );
}

void FaceManager::drawHead() {
  int y = HEAD_Y;

  if (currentExpression == FaceExpression::Idle || currentExpression == FaceExpression::Happy) {
    y += purrPhase ? 0 : 1;
  }

  canvas.fillRoundRect(HEAD_X, y, HEAD_W, HEAD_H, HEAD_R, furColor());
  canvas.fillRoundRect(MUZZLE_X, MUZZLE_Y, MUZZLE_W, MUZZLE_H, MUZZLE_R, furLightColor());
}

void FaceManager::drawBrows() {
  if (currentExpression == FaceExpression::Angry) {
    canvas.drawLine(82, 48, 98, 43, eyeColor());
    canvas.drawLine(158, 48, 142, 43, eyeColor());
  } else if (currentExpression == FaceExpression::Focused) {
    canvas.drawFastHLine(82, 46, 16, eyeColor());
    canvas.drawFastHLine(142, 46, 16, eyeColor());
  } else if (currentExpression == FaceExpression::Sad) {
    canvas.drawLine(82, 43, 98, 48, eyeColor());
    canvas.drawLine(158, 43, 142, 48, eyeColor());
  }
}

void FaceManager::drawEyes() {
  int leftX = LEFT_EYE_BASE_X + gazeOffsetX;
  int rightX = RIGHT_EYE_BASE_X + gazeOffsetX;
  int y = EYE_BASE_Y + gazeOffsetY;

  int w = EYE_W;
  int h = EYE_H;
  int r = EYE_R;

  switch (currentExpression) {
    case FaceExpression::Idle:
      break;
    case FaceExpression::Happy:
      h = 10;
      y += 4;
      r = 5;
      break;
    case FaceExpression::Curious:
      h = 14;
      w = 22;
      y -= 1;
      r = 6;
      break;
    case FaceExpression::Sleepy:
      h = 3;
      y += 8;
      r = 2;
      break;
    case FaceExpression::Surprised:
      w = 16;
      h = 22;
      y -= 2;
      r = 8;
      leftX += 4;
      rightX += 4;
      break;
    case FaceExpression::Scared:
      w = 20;
      h = 20;
      y -= 1;
      leftX += 2;
      rightX += 2;
      r = 8;
      break;
    case FaceExpression::Angry:
      h = 12;
      y += 2;
      r = 5;
      break;
    case FaceExpression::Sad:
      h = 12;
      y += 4;
      r = 6;
      break;
    case FaceExpression::Mischief:
      h = 12;
      y += 2;
      r = 6;
      break;
    case FaceExpression::Confused:
      h = 14;
      w = 22;
      r = 6;
      break;
    case FaceExpression::Focused:
      h = 8;
      y += 4;
      r = 4;
      break;
    case FaceExpression::LookLeft:
    case FaceExpression::LookRight:
    case FaceExpression::LookUp:
    case FaceExpression::LookDown:
      break;
  }

  if (blinking &&
      currentExpression != FaceExpression::Surprised &&
      currentExpression != FaceExpression::Scared) {
    h = 2;
    y += 8;
    r = 2;
  }

  if (currentExpression == FaceExpression::Angry) {
    canvas.fillRoundRect(leftX, y + 2, w, h - 2, r, eyeColor());
    canvas.fillTriangle(leftX, y + 2, leftX + 8, y, leftX + 14, y + 2, eyeColor());

    canvas.fillRoundRect(rightX, y + 2, w, h - 2, r, eyeColor());
    canvas.fillTriangle(rightX + w - 14, y + 2, rightX + w - 8, y, rightX + w, y + 2, eyeColor());
  } else if (currentExpression == FaceExpression::Confused) {
    canvas.fillRoundRect(leftX, y, w, h, r, eyeColor());
    canvas.fillRoundRect(rightX, y + 4, w, h - 4, r, eyeColor());
  } else if (currentExpression == FaceExpression::Mischief) {
    canvas.fillRoundRect(leftX, y + 2, w, h - 2, r, eyeColor());
    canvas.fillRoundRect(rightX, y, w, h, r, eyeColor());
  } else {
    canvas.fillRoundRect(leftX, y, w, h, r, eyeColor());
    canvas.fillRoundRect(rightX, y, w, h, r, eyeColor());
  }

  if (!blinking && currentExpression != FaceExpression::Sleepy) {
    canvas.fillCircle(leftX + 7, y + 5, 2, TFT_WHITE);
    canvas.fillCircle(rightX + 7, y + 5, 2, TFT_WHITE);
  }
}

void FaceManager::drawMouth() {
  canvas.fillTriangle(
    NOSE_X - 4, NOSE_Y,
    NOSE_X + 4, NOSE_Y,
    NOSE_X, NOSE_Y + 4,
    eyeColor()
  );

  switch (currentExpression) {
    case FaceExpression::Idle:
      canvas.drawLine(NOSE_X, NOSE_Y + 4, NOSE_X, NOSE_Y + 7, eyeColor());
      canvas.drawLine(NOSE_X - 5, MOUTH_Y - 1, NOSE_X - 1, MOUTH_Y - 4, eyeColor());
      canvas.drawLine(NOSE_X - 1, MOUTH_Y - 4, NOSE_X, MOUTH_Y - 2, eyeColor());
      canvas.drawLine(NOSE_X, MOUTH_Y - 2, NOSE_X + 1, MOUTH_Y - 4, eyeColor());
      canvas.drawLine(NOSE_X + 1, MOUTH_Y - 4, NOSE_X + 5, MOUTH_Y - 1, eyeColor());
      break;

    case FaceExpression::Happy:
      canvas.drawLine(NOSE_X, NOSE_Y + 4, NOSE_X, NOSE_Y + 7, eyeColor());
      canvas.drawLine(NOSE_X, NOSE_Y + 7, NOSE_X - 6, MOUTH_Y - 1, eyeColor());
      canvas.drawLine(NOSE_X, NOSE_Y + 7, NOSE_X + 6, MOUTH_Y - 1, eyeColor());
      canvas.drawLine(NOSE_X - 6, MOUTH_Y - 1, NOSE_X - 10, MOUTH_Y - 4, eyeColor());
      canvas.drawLine(NOSE_X + 6, MOUTH_Y - 1, NOSE_X + 10, MOUTH_Y - 4, eyeColor());
      break;

    case FaceExpression::Curious:
      canvas.drawLine(NOSE_X, NOSE_Y + 4, NOSE_X, NOSE_Y + 7, eyeColor());
      canvas.drawLine(NOSE_X - 4, MOUTH_Y, NOSE_X + 4, MOUTH_Y - 2, eyeColor());
      break;

    case FaceExpression::Sleepy:
      canvas.drawLine(NOSE_X, NOSE_Y + 4, NOSE_X, NOSE_Y + 7, eyeColor());
      canvas.drawLine(NOSE_X - 6, MOUTH_Y, NOSE_X + 6, MOUTH_Y, eyeColor());
      break;

    case FaceExpression::Surprised:
      canvas.fillCircle(NOSE_X, MOUTH_Y - 1, 4, eyeColor());
      break;

    case FaceExpression::Scared:
      canvas.drawLine(NOSE_X, NOSE_Y + 4, NOSE_X, NOSE_Y + 7, eyeColor());
      canvas.drawLine(NOSE_X - 5, MOUTH_Y, NOSE_X - 2, MOUTH_Y - 3, eyeColor());
      canvas.drawLine(NOSE_X - 2, MOUTH_Y - 3, NOSE_X, MOUTH_Y - 1, eyeColor());
      canvas.drawLine(NOSE_X, MOUTH_Y - 1, NOSE_X + 2, MOUTH_Y - 3, eyeColor());
      canvas.drawLine(NOSE_X + 2, MOUTH_Y - 3, NOSE_X + 5, MOUTH_Y, eyeColor());
      break;

    case FaceExpression::Angry:
      canvas.drawLine(NOSE_X, NOSE_Y + 4, NOSE_X, NOSE_Y + 7, eyeColor());
      canvas.drawLine(NOSE_X - 6, MOUTH_Y + 1, NOSE_X, MOUTH_Y - 2, eyeColor());
      canvas.drawLine(NOSE_X, MOUTH_Y - 2, NOSE_X + 6, MOUTH_Y + 1, eyeColor());
      break;

    case FaceExpression::Sad:
      canvas.drawLine(NOSE_X, NOSE_Y + 4, NOSE_X, NOSE_Y + 7, eyeColor());
      canvas.drawLine(NOSE_X - 6, MOUTH_Y - 1, NOSE_X, MOUTH_Y + 2, eyeColor());
      canvas.drawLine(NOSE_X, MOUTH_Y + 2, NOSE_X + 6, MOUTH_Y - 1, eyeColor());
      break;

    case FaceExpression::Mischief:
      canvas.drawLine(NOSE_X, NOSE_Y + 4, NOSE_X, NOSE_Y + 7, eyeColor());
      canvas.drawLine(NOSE_X - 4, MOUTH_Y, NOSE_X + 5, MOUTH_Y - 2, eyeColor());
      break;

    case FaceExpression::Confused:
      canvas.drawLine(NOSE_X, NOSE_Y + 4, NOSE_X, NOSE_Y + 7, eyeColor());
      canvas.drawLine(NOSE_X - 4, MOUTH_Y, NOSE_X + 4, MOUTH_Y - 1, eyeColor());
      break;

    case FaceExpression::Focused:
      canvas.drawLine(NOSE_X, NOSE_Y + 4, NOSE_X, NOSE_Y + 7, eyeColor());
      canvas.drawLine(NOSE_X - 5, MOUTH_Y, NOSE_X + 5, MOUTH_Y, eyeColor());
      break;

    case FaceExpression::LookLeft:
    case FaceExpression::LookRight:
    case FaceExpression::LookUp:
    case FaceExpression::LookDown:
      canvas.drawLine(NOSE_X, NOSE_Y + 4, NOSE_X, NOSE_Y + 7, eyeColor());
      canvas.drawLine(NOSE_X - 5, MOUTH_Y - 1, NOSE_X - 1, MOUTH_Y - 4, eyeColor());
      canvas.drawLine(NOSE_X - 1, MOUTH_Y - 4, NOSE_X, MOUTH_Y - 2, eyeColor());
      canvas.drawLine(NOSE_X, MOUTH_Y - 2, NOSE_X + 1, MOUTH_Y - 4, eyeColor());
      canvas.drawLine(NOSE_X + 1, MOUTH_Y - 4, NOSE_X + 5, MOUTH_Y - 1, eyeColor());
      break;
  }
}

void FaceManager::drawCheeks() {
  if (currentExpression == FaceExpression::Happy) {
    canvas.fillCircle(LEFT_CHEEK_X, CHEEK_Y, CHEEK_R, cheekColor());
    canvas.fillCircle(RIGHT_CHEEK_X, CHEEK_Y, CHEEK_R, cheekColor());
  }
}

void FaceManager::drawPurrMarks() {
  if (currentExpression == FaceExpression::Idle) {
    if (purrPhase) {
      canvas.setTextDatum(middle_center);
      canvas.setTextColor(accentColor(), bgColor());
      canvas.setTextSize(1);
      canvas.drawString("~", 64, 84);
      canvas.drawString("~", 176, 84);
    }
  }
}

void FaceManager::drawStateAccent() {
  canvas.setTextDatum(middle_center);
  canvas.setTextSize(1);
  canvas.setTextColor(accentColor(), bgColor());

  switch (currentExpression) {
    case FaceExpression::Idle:
      break;
    case FaceExpression::Happy:
      break;
    case FaceExpression::Curious:
      canvas.drawString("?", 176, 20);
      break;
    case FaceExpression::Sleepy:
      canvas.drawString("Z", 178, 18);
      break;
    case FaceExpression::Surprised:
      canvas.drawString("!", 176, 18);
      break;
    case FaceExpression::Scared:
      canvas.drawString("!", 176, 18);
      break;
    case FaceExpression::Angry:
      break;
    case FaceExpression::Sad:
      canvas.drawString("...", 176, 18);
      break;
    case FaceExpression::Mischief:
      break;
    case FaceExpression::Confused:
      canvas.drawString("??", 176, 18);
      break;
    case FaceExpression::Focused:
      break;
    case FaceExpression::LookLeft:
    case FaceExpression::LookRight:
    case FaceExpression::LookUp:
    case FaceExpression::LookDown:
      break;
  }
}

void FaceManager::drawStatus() {
  canvas.setTextDatum(middle_center);
  canvas.setTextColor(textColor(), bgColor());
  canvas.setTextSize(1);
  canvas.drawString(currentStatus, 120, STATUS_Y);
}

uint16_t FaceManager::bgColor() {
  return TFT_BLACK;
}

uint16_t FaceManager::furColor() {
  return canvas.color565(245, 248, 252);
}

uint16_t FaceManager::furLightColor() {
  return canvas.color565(255, 245, 235);
}

uint16_t FaceManager::earInnerColor() {
  return canvas.color565(244, 190, 190);
}

uint16_t FaceManager::eyeColor() {
  return canvas.color565(34, 40, 58);
}

uint16_t FaceManager::cheekColor() {
  return canvas.color565(255, 198, 198);
}

uint16_t FaceManager::pawColor() {
  return canvas.color565(236, 240, 244);
}

uint16_t FaceManager::pawOutlineColor() {
  return canvas.color565(160, 170, 185);
}

uint16_t FaceManager::accentColor() {
  return canvas.color565(255, 220, 120);
}

uint16_t FaceManager::textColor() {
  return canvas.color565(230, 230, 230);
}