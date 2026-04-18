#include "CharacterProfile.h"

CharacterProfile CharacterProfile::forSkinIndex(int skinIndex) {
  switch (skinIndex) {
    case 0:
      return { "Luna", FaceExpression::Idle, FaceExpression::Happy, FaceExpression::Sleepy,
               3400, 1400, 58, 34, 48, 1320, 1760 };
    case 1:
      return { "Totoro", FaceExpression::Sleepy, FaceExpression::Curious, FaceExpression::Happy,
               4600, 1800, 28, 68, 34, 660, 980 };
    case 2:
      return { "Jiji", FaceExpression::Mischief, FaceExpression::Confused, FaceExpression::Happy,
               3000, 1200, 74, 22, 60, 1480, 2120 };
    case 3:
      return { "Calcifer", FaceExpression::Focused, FaceExpression::Angry, FaceExpression::Happy,
               2600, 1000, 82, 12, 52, 1880, 2460 };
    case 4:
      return { "Heen", FaceExpression::Curious, FaceExpression::Scared, FaceExpression::Sleepy,
               3900, 1500, 36, 44, 72, 1040, 1540 };
    default:
      return { "Default", FaceExpression::Idle, FaceExpression::Happy, FaceExpression::Curious,
               3400, 1400, 50, 30, 50, 1200, 1680 };
  }
}
