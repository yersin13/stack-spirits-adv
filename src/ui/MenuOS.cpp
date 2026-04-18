#include "MenuOS.h"
#include "../robot/RobotController.h"

static const char* MAIN_ITEMS[]  = { "Characters", "Expressions", "Actions", "Settings" };
static const char* EXPR_ITEMS[]  = {
  "Idle", "Happy", "Curious", "Sleepy", "Surprised",
  "Scared", "Angry", "Sad", "Mischief", "Confused",
  "Focused", "LookLeft", "LookRight", "LookUp", "LookDown"
};
static const FaceExpression EXPR_VALUES[] = {
  FaceExpression::Idle,    FaceExpression::Happy,   FaceExpression::Curious,
  FaceExpression::Sleepy,  FaceExpression::Surprised,FaceExpression::Scared,
  FaceExpression::Angry,   FaceExpression::Sad,     FaceExpression::Mischief,
  FaceExpression::Confused,FaceExpression::Focused,
  FaceExpression::LookLeft,FaceExpression::LookRight,
  FaceExpression::LookUp,  FaceExpression::LookDown
};
static const char* SETTINGS_ITEMS[] = { "Brightness", "Motion", "Blink", "Reset Display", "Reset Stats" };
static const int BRIGHTNESS_VALUES[] = { 40, 60, 80, 100 };
static const int ANIM_SPEED_VALUES[] = { 50, 75, 100, 125, 150 };
static const int BLINK_RATE_VALUES[] = { 1800, 2600, 3600, 4800 };

namespace {
void executeRobotCommand(RobotController* robot, CharacterCommandType type, int value = -1) {
  if (robot == nullptr) return;
  CharacterCommand command;
  command.type = type;
  command.value = value;
  robot->execute(command);
}

void showQuickExpression(FaceManager* face, RobotController* robot, FaceExpression expr, const char* label) {
  if (face == nullptr) return;
  face->showExpression(expr);
  face->showStatusText(label);
  executeRobotCommand(robot, CharacterCommandType::DirectExpression);
}

int nextValueFromList(int current, const int* values, int count) {
  if (count <= 0) return current;
  for (int i = 0; i < count; ++i) {
    if (values[i] == current) {
      return values[(i + 1) % count];
    }
  }
  return values[0];
}

String formatBlinkRate(int blinkRateMs) {
  String value = String(blinkRateMs / 1000);
  value += ".";
  value += String((blinkRateMs % 1000) / 100);
  value += "s";
  return value;
}
}

MenuOS::MenuOS() : overlay(&M5.Display) {}

void MenuOS::begin(FaceManager& f, Settings& s, RobotController* robotController) {
  face     = &f;
  settings = &s;
  robot    = robotController;

  skins[0] = &skinLuna;
  skins[1] = &skinTotoro;
  skins[2] = &skinJiji;
  skins[3] = &skinCalcifer;
  skins[4] = &skinHeen;

  // Apply persisted skin
  applySkin(settings->activeSkin);
  face->setBlinkRate(settings->blinkRate);
  face->setAnimationSpeedPercent(settings->animSpeed);
  M5.Display.setBrightness(settings->brightness);

  // Compute overlay colors using display
  cBg       = M5.Display.color565( 12,  12,  28);
  cBorder   = M5.Display.color565( 70,  70, 130);
  cSelected = M5.Display.color565( 40,  40, 100);
  cText     = M5.Display.color565(220, 220, 240);
  cTitle    = M5.Display.color565(255, 210,  80);
  cHint     = M5.Display.color565(110, 110, 150);
  cAccent   = M5.Display.color565( 80, 200, 255);

  overlay.setColorDepth(16);
  overlayReady = overlay.createSprite(OVL_W, OVL_H);
}

void MenuOS::handleKey(char key) {
  // Quick shortcuts always available
  if (key >= '1' && key <= '5') {
    demoActive = false;
    applySkin(key - '1');
    return;
  }

  if (state == MenuState::Closed) {
    // Direct emotion shortcuts while the menu is closed.
    // This avoids the older demo-cycle behavior and keeps each key stable.
    demoActive = false;
    switch (key) {
      case 'i': case 'I': showQuickExpression(face, robot, FaceExpression::Idle, "Idle"); return;
      case 'h': case 'H': showQuickExpression(face, robot, FaceExpression::Happy, "Happy"); return;
      case 'c': case 'C': showQuickExpression(face, robot, FaceExpression::Curious, "Curious"); return;
      case 's': case 'S': showQuickExpression(face, robot, FaceExpression::Surprised, "Surprised"); return;
      case 'e': case 'E':
      case 'y': case 'Y': showQuickExpression(face, robot, FaceExpression::Sleepy, "Sleepy"); return;
      case 'r': case 'R': showQuickExpression(face, robot, FaceExpression::Scared, "Scared"); return;
      case 'a': case 'A': showQuickExpression(face, robot, FaceExpression::Angry, "Angry"); return;
      case 'd': case 'D': showQuickExpression(face, robot, FaceExpression::Sad, "Sad"); return;
      case 'm': case 'M': showQuickExpression(face, robot, FaceExpression::Mischief, "Mischief"); return;
      case 'n': case 'N': showQuickExpression(face, robot, FaceExpression::Confused, "Confused"); return;
      case 'f': case 'F': showQuickExpression(face, robot, FaceExpression::Focused, "Focused"); return;
      case '`': case '\t': open(); return;
      default:             return;
    }
  }

  // Menu is open
  switch (key) {
    case '`': case '\t':  close();       break;
    case '\b':            back();        break;
    case '\r':
    case '\n':
    case ' ':             select();      break;
    case ';':             navigateUp();  break;
    case '.':             navigateDown();break;
    case 'w': case 'W':  navigateUp();  break;
    case 'x': case 'X':  navigateDown();break;
  }
}

void MenuOS::handleInputEvent(const InputEvent& event) {
  switch (event.type) {
    case InputEventType::QuickSkin:
      demoActive = false;
      applySkin(event.skinIndex);
      return;

    case InputEventType::QuickExpression:
      if (state == MenuState::Closed && event.label != nullptr) {
        showQuickExpression(face, robot, event.expression, event.label);
      }
      return;

    case InputEventType::ToggleMenu:
      if (state == MenuState::Closed) open();
      else close();
      return;

    case InputEventType::Back:
      if (state != MenuState::Closed) back();
      return;

    case InputEventType::Select:
      if (state != MenuState::Closed) select();
      return;

    case InputEventType::NavigateUp:
      if (state != MenuState::Closed) navigateUp();
      return;

    case InputEventType::NavigateDown:
      if (state != MenuState::Closed) navigateDown();
      return;

    case InputEventType::None:
    default:
      return;
  }
}

void MenuOS::update() {
  if (demoActive && state == MenuState::Closed) {
    const unsigned long now = millis();
    if (now - lastDemoAt >= 1200) {
      lastDemoAt = now;
      applyExpression(demoStep % EXPR_COUNT);
      demoStep++;
    }
  }

  if (state == MenuState::Closed) return;
  if (!overlayReady) return;
  drawOverlay();
}

void MenuOS::open() {
  state = MenuState::Main;
  selectedIdx = 0;
  dirty = true;
  demoActive = false;
  face->setOverlayActive(true);
  executeRobotCommand(robot, CharacterCommandType::MenuOpened);
  face->showStatusText("Menu");
}

void MenuOS::close() {
  state = MenuState::Closed;
  face->setOverlayActive(false);
  executeRobotCommand(robot, CharacterCommandType::MenuClosed);
  face->showStatusText(skins[settings->activeSkin]->name());
  face->setDirty();
}

void MenuOS::navigateUp() {
  int sz = currentMenuSize();
  if (sz <= 0) return;
  selectedIdx = (selectedIdx - 1 + sz) % sz;
  dirty = true;
}

void MenuOS::navigateDown() {
  int sz = currentMenuSize();
  if (sz <= 0) return;
  selectedIdx = (selectedIdx + 1) % sz;
  dirty = true;
}

void MenuOS::select() {
  switch (state) {
    case MenuState::Main:
      switch (selectedIdx) {
        case 0: state = MenuState::Spirits;     selectedIdx = settings->activeSkin; break;
        case 1: state = MenuState::Expressions; selectedIdx = 0; break;
        case 2: state = MenuState::Robot;       selectedIdx = 0; break;
        case 3: state = MenuState::SettingsMenu;selectedIdx = 0; break;
      }
      break;

    case MenuState::Spirits:
      demoActive = false;
      applySkin(selectedIdx);
      close();
      break;

    case MenuState::Expressions:
      demoActive = false;
      applyExpression(selectedIdx);
      close();
      break;

    case MenuState::Robot:
      if (robot == nullptr) break;
      switch (selectedIdx) {
        case 0:
          demoActive = true;
          demoStep = 0;
          lastDemoAt = 0;
          applyExpression(demoStep);
          demoStep = 1;
          face->showStatusText("Preview");
          close();
          break;
        case 1:
          demoActive = false;
          executeRobotCommand(robot, CharacterCommandType::Thinking);
          face->showStatusText("Thinking");
          close();
          break;
        case 2:
          demoActive = false;
          executeRobotCommand(robot, CharacterCommandType::Sleeping);
          face->showStatusText("Resting");
          close();
          break;
        case 3:
          demoActive = false;
          executeRobotCommand(robot, CharacterCommandType::SendState);
          face->showStatusText("State Sent");
          close();
          break;
      }
      break;

    case MenuState::SettingsMenu:
      if (selectedIdx == 0) {
        settings->brightness = nextValueFromList(
          settings->brightness,
          BRIGHTNESS_VALUES,
          sizeof(BRIGHTNESS_VALUES) / sizeof(BRIGHTNESS_VALUES[0])
        );
        M5.Display.setBrightness(settings->brightness);
        face->showStatusText((String("Brightness ") + settings->brightness).c_str());
      } else if (selectedIdx == 1) {
        settings->animSpeed = nextValueFromList(
          settings->animSpeed,
          ANIM_SPEED_VALUES,
          sizeof(ANIM_SPEED_VALUES) / sizeof(ANIM_SPEED_VALUES[0])
        );
        face->setAnimationSpeedPercent(settings->animSpeed);
        face->showStatusText((String("Motion ") + settings->animSpeed + "%").c_str());
      } else if (selectedIdx == 2) {
        settings->blinkRate = nextValueFromList(
          settings->blinkRate,
          BLINK_RATE_VALUES,
          sizeof(BLINK_RATE_VALUES) / sizeof(BLINK_RATE_VALUES[0])
        );
        face->setBlinkRate(settings->blinkRate);
        face->showStatusText((String("Blink ") + formatBlinkRate(settings->blinkRate)).c_str());
      } else if (selectedIdx == 3) {
        settings->resetDisplaySettings();
        M5.Display.setBrightness(settings->brightness);
        face->setAnimationSpeedPercent(settings->animSpeed);
        face->setBlinkRate(settings->blinkRate);
        face->showStatusText("Display reset");
      } else if (selectedIdx == 4) {
        settings->resetUsageStats();
        face->showStatusText("Stats cleared");
      }
      if (selectedIdx <= 2) {
        settings->save();
      }
      break;

    default: break;
  }
  dirty = true;
}

void MenuOS::back() {
  if (state == MenuState::Main) {
    close();
  } else {
    state = MenuState::Main;
    selectedIdx = 0;
  }
  dirty = true;
}

void MenuOS::applySkin(int idx) {
  if (idx < 0 || idx >= SKIN_COUNT) return;
  settings->activeSkin = idx;
  settings->save();
  face->setSkin(skins[idx]);
  face->showStatusText(skins[idx]->name());
  executeRobotCommand(robot, CharacterCommandType::SetCharacter, idx);
}

void MenuOS::applyExpression(int idx) {
  if (idx < 0 || idx >= EXPR_COUNT) return;
  face->showExpression(EXPR_VALUES[idx]);
  face->showStatusText(EXPR_ITEMS[idx]);
  executeRobotCommand(robot, CharacterCommandType::DirectExpression);
}

int MenuOS::currentMenuSize() const {
  switch (state) {
    case MenuState::Main:        return 4;
    case MenuState::Spirits:     return SKIN_COUNT;
    case MenuState::Expressions: return EXPR_COUNT;
    case MenuState::Robot:       return 4;
    case MenuState::SettingsMenu:return 5;
    default: return 0;
  }
}

const char* MenuOS::currentMenuLabel(int idx) const {
  switch (state) {
    case MenuState::Main:
      return MAIN_ITEMS[idx];
    case MenuState::Spirits:
      return skins[idx]->name();
    case MenuState::Expressions:
      return EXPR_ITEMS[idx];
    case MenuState::Robot: {
      static const char* robotItems[] = { "Preview", "Think", "Rest", "Send State" };
      return robotItems[idx];
    }
    case MenuState::SettingsMenu: {
      static String label;
      if (idx == 0) {
        label = String(SETTINGS_ITEMS[idx]) + ": " + settings->brightness;
      } else if (idx == 1) {
        label = String(SETTINGS_ITEMS[idx]) + ": " + settings->animSpeed + "%";
      } else if (idx == 2) {
        label = String(SETTINGS_ITEMS[idx]) + ": " + formatBlinkRate(settings->blinkRate);
      } else {
        label = SETTINGS_ITEMS[idx];
      }
      return label.c_str();
    }
    default: return "";
  }
}

const char* MenuOS::menuTitle() const {
  switch (state) {
    case MenuState::Main:        return "MENU";
    case MenuState::Spirits:     return "Characters";
    case MenuState::Expressions: return "Expressions";
    case MenuState::Robot:       return "Actions";
    case MenuState::SettingsMenu:return "Settings";
    default: return "";
  }
}

void MenuOS::drawOverlay() {
  overlay.fillSprite(cBg);

  // border
  overlay.drawRoundRect(0, 0, OVL_W, OVL_H, 6, cBorder);
  overlay.drawRoundRect(1, 1, OVL_W - 2, OVL_H - 2, 6, cBorder);

  // title bar
  overlay.fillRoundRect(2, 2, OVL_W - 4, 20, 4, cBorder);
  overlay.setTextDatum(middle_left);
  overlay.setTextColor(cTitle, cBorder);
  overlay.setTextSize(1);
  overlay.drawString(String(" \xab ") + menuTitle(), 6, 12);

  // close hint
  overlay.setTextDatum(middle_right);
  overlay.setTextColor(cHint, cBorder);
  overlay.drawString("[Tab]", OVL_W - 6, 12);

  // menu items (up to 6 visible, scrolling)
  const int ITEM_H    = 16;
  const int ITEMS_Y   = 26;
  const int MAX_ITEMS = 5;
  int sz   = currentMenuSize();
  int start = 0;
  if (sz > MAX_ITEMS) {
    start = selectedIdx - MAX_ITEMS / 2;
    if (start < 0) start = 0;
    if (start + MAX_ITEMS > sz) start = sz - MAX_ITEMS;
  }

  for (int i = 0; i < MAX_ITEMS && (start + i) < sz; i++) {
    int itemIdx = start + i;
    int y = ITEMS_Y + i * ITEM_H;
    bool sel = (itemIdx == selectedIdx);

    if (sel) {
      overlay.fillRoundRect(4, y, OVL_W - 8, ITEM_H - 2, 3, cSelected);
    }

    overlay.setTextDatum(middle_left);
    overlay.setTextColor(sel ? cAccent : cText, sel ? cSelected : cBg);
    overlay.setTextSize(1);

    String label = String(sel ? "> " : "  ") + currentMenuLabel(itemIdx);
    // Mark active skin in Spirits menu
    if (state == MenuState::Spirits && itemIdx == settings->activeSkin) {
      label = String(sel ? "> " : "  ") + "\xb7 " + currentMenuLabel(itemIdx);
    }
    overlay.drawString(label, 8, y + ITEM_H / 2);
  }

  // scroll indicator
  if (sz > MAX_ITEMS) {
    int barH = (OVL_H - 60) * MAX_ITEMS / sz;
    int barY = 26 + (OVL_H - 60 - barH) * selectedIdx / (sz - 1);
    overlay.fillRect(OVL_W - 6, barY, 4, barH, cBorder);
  }

  // hint bar at bottom
  overlay.drawFastHLine(4, OVL_H - 18, OVL_W - 8, cBorder);
  overlay.setTextDatum(middle_center);
  overlay.setTextColor(cHint, cBg);
  overlay.setTextSize(1);
  overlay.drawString("[;]\x18 [.]\x19 [\xb6]OK [\b]Back", OVL_W / 2, OVL_H - 9);

  overlay.pushSprite(OVL_X, OVL_Y);
}
