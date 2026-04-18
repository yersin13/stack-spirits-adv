#include "MenuOS.h"

static const char* MAIN_ITEMS[]  = { "Spirits", "Expressions", "Robot", "Settings" };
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
static const char* SETTINGS_ITEMS[] = { "Brightness", "Anim Speed", "Blink Rate" };

void MenuOS::begin(FaceManager& f, Settings& s) {
  face     = &f;
  settings = &s;

  skins[0] = &skinLuna;
  skins[1] = &skinTotoro;
  skins[2] = &skinJiji;
  skins[3] = &skinCalcifer;
  skins[4] = &skinHeen;

  // Apply persisted skin
  applySkin(settings->activeSkin);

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
  if (key >= '1' && key <= '5') { applySkin(key - '1'); return; }

  if (state == MenuState::Closed) {
    // Expression shortcuts when menu is closed
    switch (key) {
      case 'h': case 'H': face->showExpression(FaceExpression::Happy);    return;
      case 'i': case 'I': face->showExpression(FaceExpression::Idle);     return;
      case 'c': case 'C': face->showExpression(FaceExpression::Curious);  return;
      case 's': case 'S': face->showExpression(FaceExpression::Surprised);return;
      case 'e': case 'E': {
        // cycle expression
        static int cycle = 0;
        face->showExpression(EXPR_VALUES[cycle % EXPR_COUNT]);
        cycle++;
        return;
      }
      case '\t': open(); return;
      default:   return;
    }
  }

  // Menu is open
  switch (key) {
    case '\t':            close();        break;
    case 0x1B: case '\b': back();         break;
    case '\r':            select();       break;
    case ';':             navigateUp();   break;
    case '.':             navigateDown(); break;
    // also allow wasd-style when fn not available
    case 'w': case 'W':  navigateUp();   break;
    case 'x': case 'X':  navigateDown(); break;
  }
}

void MenuOS::update() {
  if (state == MenuState::Closed) return;
  if (!overlayReady) return;
  drawOverlay();
}

void MenuOS::open() {
  state = MenuState::Main;
  selectedIdx = 0;
  dirty = true;
  face->showStatusText("Menu");
}

void MenuOS::close() {
  state = MenuState::Closed;
  face->showStatusText(skins[settings->activeSkin]->name());
  // Force face redraw to clear overlay
  face->showExpression(face->getSkin() == skins[settings->activeSkin]
                       ? face->getSkin() == skins[0] ? FaceExpression::Idle
                                                      : FaceExpression::Idle
                       : FaceExpression::Idle);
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
      applySkin(selectedIdx);
      back();
      break;

    case MenuState::Expressions:
      applyExpression(selectedIdx);
      break;

    case MenuState::Robot:
      // Run expression demo cycle
      if (selectedIdx == 0) {
        static int demoStep = 0;
        applyExpression(demoStep % EXPR_COUNT);
        demoStep++;
      }
      break;

    case MenuState::SettingsMenu:
      // TODO: value adjustment on subsequent presses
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
}

void MenuOS::applyExpression(int idx) {
  if (idx < 0 || idx >= EXPR_COUNT) return;
  face->showExpression(EXPR_VALUES[idx]);
  face->showStatusText(EXPR_ITEMS[idx]);
}

int MenuOS::currentMenuSize() const {
  switch (state) {
    case MenuState::Main:        return 4;
    case MenuState::Spirits:     return SKIN_COUNT;
    case MenuState::Expressions: return EXPR_COUNT;
    case MenuState::Robot:       return 2;
    case MenuState::SettingsMenu:return 3;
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
      static const char* robotItems[] = { "Run Demo", "Serial Log" };
      return robotItems[idx];
    }
    case MenuState::SettingsMenu:
      return SETTINGS_ITEMS[idx];
    default: return "";
  }
}

const char* MenuOS::menuTitle() const {
  switch (state) {
    case MenuState::Main:        return "MENU";
    case MenuState::Spirits:     return "Spirits";
    case MenuState::Expressions: return "Expressions";
    case MenuState::Robot:       return "Robot";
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
