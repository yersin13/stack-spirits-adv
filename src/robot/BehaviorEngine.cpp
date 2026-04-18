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

  const uint32_t choice = nextRandom() % 6;
  switch (choice) {
    case 0:
      action.expression = FaceExpression::LookLeft;
      action.status = "Scanning";
      break;
    case 1:
      action.expression = FaceExpression::LookRight;
      action.status = "Watching";
      break;
    case 2:
      action.expression = FaceExpression::LookUp;
      action.status = "Thinking";
      break;
    case 3:
      action.expression = mood.currentIdleExpression();
      action.status = mood.moodLabel();
      action.durationMs = 700 + (nextRandom() % 500);
      break;
    case 4:
      action.expression = profile.favoredExpression;
      action.status = profile.name;
      action.playful = true;
      break;
    default:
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
