#pragma once

#include <M5Unified.h>
#include "FaceManager.h"
#include "skins/LunaSkin.h"
#include "skins/TotoroSkin.h"
#include "skins/JijiSkin.h"
#include "skins/CalciferSkin.h"
#include "skins/HeenSkin.h"
#include "../input/InputEvent.h"
#include "../settings/Settings.h"

class RobotController;

enum class MenuState {
  Closed,
  Main,
  Spirits,
  Expressions,
  Robot,
  SettingsMenu
};

class MenuOS {
public:
  MenuOS();
  void begin(FaceManager& face, Settings& settings, RobotController* robotController = nullptr);
  void handleKey(char key);
  void handleInputEvent(const InputEvent& event);
  void update();
  bool isOpen() const { return state != MenuState::Closed; }

private:
  FaceManager* face     = nullptr;
  Settings*    settings = nullptr;
  RobotController* robot = nullptr;
  MenuState    state    = MenuState::Closed;
  int          selectedIdx = 0;
  bool         dirty    = true;
  bool         demoActive = false;
  int          demoStep = 0;
  unsigned long lastDemoAt = 0;

  M5Canvas overlay;
  bool     overlayReady = false;

  // All skin instances live here
  LunaSkin     skinLuna;
  TotoroSkin   skinTotoro;
  JijiSkin     skinJiji;
  CalciferSkin skinCalcifer;
  HeenSkin     skinHeen;
  SkinBase*    skins[5];
  static constexpr int SKIN_COUNT = 5;

  static constexpr int EXPR_COUNT = 15;

  void open();
  void close();
  void navigateUp();
  void navigateDown();
  void select();
  void back();

  void applySkin(int idx);
  void applyExpression(int idx);

  int  currentMenuSize() const;
  const char* currentMenuLabel(int idx) const;
  const char* menuTitle() const;

  void drawOverlay();
  void drawMenuItems();

  // overlay dimensions
  static constexpr int OVL_X = 20,  OVL_Y = 10;
  static constexpr int OVL_W = 200, OVL_H = 115;

  // colors (computed in begin)
  uint16_t cBg, cBorder, cSelected, cText, cTitle, cHint, cAccent;
};
