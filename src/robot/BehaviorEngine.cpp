#include "BehaviorEngine.h"

void BehaviorEngine::begin(const CharacterProfile& nextProfile) {
  profile = nextProfile;
  entropy ^= millis();
  scheduleNext(millis());
}

void BehaviorEngine::setProfile(const CharacterProfile& nextProfile) {
  profile = nextProfile;
  entropy ^= static_cast<uint32_t>(profile.playfulness + profile.curiosity * 3);
  scheduleNext(millis());
}

BehaviorAction BehaviorEngine::update(unsigned long now, const MoodEngine& mood) {
  if (nextIdleAt == 0 || now < nextIdleAt) return {};

  scheduleNext(now);

  BehaviorAction action;
  action.trigger = true;
  action.durationMs = 900 + (nextRandom() % 600);

  const uint32_t choice = nextRandom() % 9;
  switch (choice) {
    case 0:
      action.scene = BehaviorScene::ScanLeft;
      action.expression = FaceExpression::LookLeft;
      action.status = "Scanning";
      break;
    case 1:
      action.scene = BehaviorScene::ScanRight;
      action.expression = FaceExpression::LookRight;
      action.status = "Watching";
      break;
    case 2:
      action.scene = BehaviorScene::LookUp;
      action.expression = FaceExpression::LookUp;
      action.status = "Thinking";
      break;
    case 3:
      action.scene = BehaviorScene::MoodPulse;
      action.expression = mood.currentIdleExpression();
      action.status = mood.moodLabel();
      action.durationMs = 700 + (nextRandom() % 500);
      break;
    case 4:
      action.scene = BehaviorScene::FavoredPulse;
      action.expression = profile.favoredExpression;
      action.status = profile.name;
      action.playful = true;
      break;
    case 5:
      action.scene = BehaviorScene::LookDown;
      action.expression = FaceExpression::LookDown;
      action.status = "Settling";
      action.durationMs = 800 + (nextRandom() % 400);
      break;
    case 6:
      action.scene = BehaviorScene::RestPause;
      action.expression = FaceExpression::Sleepy;
      action.status = "Resting";
      action.durationMs = 1000 + (nextRandom() % 600);
      break;
    case 7:
      action.scene = BehaviorScene::RarePulse;
      action.expression = FaceExpression::Confused;
      action.status = "Listening";
      action.durationMs = 800 + (nextRandom() % 500);
      break;
    default:
      action.scene = BehaviorScene::RarePulse;
      action.expression = profile.rareExpression;
      action.status = "Idle";
      break;
  }

  return action;
}

void BehaviorEngine::scheduleNext(unsigned long now) {
  const unsigned long variance = profile.idleVarianceMs == 0 ? 1 : profile.idleVarianceMs;
  nextIdleAt = now + profile.idleIntervalMs + (nextRandom() % variance);
}

uint32_t BehaviorEngine::nextRandom() {
  entropy = entropy * 1664525UL + 1013904223UL;
  return entropy;
}
