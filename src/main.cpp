#include <M5Unified.h>
#include "ui/FaceManager.h"
#include "robot/RobotController.h"

FaceManager face;
RobotController robot(face);

void setup() {
  auto cfg = M5.config();
  M5.begin(cfg);

  Serial.begin(115200);
  delay(500);

  face.begin();
  robot.begin();
}

void loop() {
  M5.update();

  face.update();
  robot.update();

  static unsigned long lastStateChange = 0;
  static int demoStep = 0;

  if (millis() - lastStateChange >= 2600) {
    lastStateChange = millis();

    switch (demoStep) {
      case 0:
        face.showExpression(FaceExpression::Idle);
        face.showStatusText("Idle");
        break;
      case 1:
        face.showExpression(FaceExpression::Happy);
        face.showStatusText("Happy");
        break;
      case 2:
        face.showExpression(FaceExpression::Curious);
        face.showStatusText("Curious");
        break;
      case 3:
        face.showExpression(FaceExpression::Sleepy);
        face.showStatusText("Sleepy");
        break;
      case 4:
        face.showExpression(FaceExpression::Surprised);
        face.showStatusText("Surprised");
        break;
      case 5:
        face.showExpression(FaceExpression::Scared);
        face.showStatusText("Scared");
        break;
      case 6:
        face.showExpression(FaceExpression::Angry);
        face.showStatusText("Angry");
        break;
      case 7:
        face.showExpression(FaceExpression::Sad);
        face.showStatusText("Sad");
        break;
      case 8:
        face.showExpression(FaceExpression::Mischief);
        face.showStatusText("Mischief");
        break;
      case 9:
        face.showExpression(FaceExpression::Confused);
        face.showStatusText("Confused");
        break;
      case 10:
        face.showExpression(FaceExpression::Focused);
        face.showStatusText("Focused");
        break;
      case 11:
        face.showExpression(FaceExpression::LookLeft);
        face.showStatusText("Look Left");
        break;
      case 12:
        face.showExpression(FaceExpression::LookRight);
        face.showStatusText("Look Right");
        break;
      case 13:
        face.showExpression(FaceExpression::LookUp);
        face.showStatusText("Look Up");
        break;
      case 14:
        face.showExpression(FaceExpression::LookDown);
        face.showStatusText("Look Down");
        break;
    }

    demoStep = (demoStep + 1) % 15;
  }
}