#include <M5Cardputer.h>
#include "ui/FaceManager.h"
#include "ui/MenuOS.h"
#include "input/InputHandler.h"
#include "robot/CharacterOutputRouter.h"
#include "robot/RobotController.h"
#include "robot/ExpressionEngine.h"
#include "settings/Settings.h"

Settings        settings;
FaceManager     face;
ExpressionEngine expressions;
CharacterOutputRouter outputs(face, expressions);
MenuOS          menu;
InputHandler    input;
RobotController robot(outputs, settings);

void setup() {
  auto cfg = M5.config();
  M5Cardputer.begin(cfg, true);

  Serial.begin(115200);
  delay(300);

  settings.begin();
  face.begin();
  menu.begin(face, settings, &robot);
  input.begin();
  robot.begin();

  expressions.setState(RobotState::Idle);

  input.onEvent([](const InputEvent& event) {
    menu.handleInputEvent(event);
  });

  Serial.println("[BOOT] Stackchan ready");
}

void loop() {
  input.update();   // reads keyboard + calls M5Cardputer.update()
  robot.update();
  expressions.update(face);
  face.update();
  menu.update();    // always draw menu last so it stays on top of face redraws
}
