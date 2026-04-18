#include "CharacterProfile.h"

CharacterProfile CharacterProfile::forSkinIndex(int skinIndex) {
  switch (skinIndex) {
    case 0:
      return { "Luna", FaceExpression::Idle, FaceExpression::Happy, FaceExpression::Sleepy,
               2600, 1000, 58, 34, 48 };
    case 1:
      return { "Totoro", FaceExpression::Sleepy, FaceExpression::Curious, FaceExpression::Happy,
               3600, 1400, 28, 68, 34 };
    case 2:
      return { "Jiji", FaceExpression::Mischief, FaceExpression::Confused, FaceExpression::Happy,
               2200, 900, 74, 22, 60 };
    case 3:
      return { "Calcifer", FaceExpression::Focused, FaceExpression::Angry, FaceExpression::Happy,
               1800, 700, 82, 12, 52 };
    case 4:
      return { "Heen", FaceExpression::Curious, FaceExpression::Scared, FaceExpression::Sleepy,
               3000, 1200, 36, 44, 72 };
    default:
      return { "Default", FaceExpression::Idle, FaceExpression::Happy, FaceExpression::Curious,
               2600, 1000, 50, 30, 50 };
  }
}
