#include "BehaviorEngine.h"

namespace {
int clampWeight(int value, int minimum = 0) {
  return value < minimum ? minimum : value;
}
}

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
  action.durationMs = 900 + (nextRandom() % 500);

  const int scanLeftWeight = 12 + profile.curiosity / 6;
  const int scanRightWeight = 12 + profile.curiosity / 6;
  const int lookUpWeight = 10 + profile.curiosity / 5;
  const int moodPulseWeight = 10 + profile.curiosity / 7;
  const int favoredWeight = 8 + profile.playfulness / 5;
  const int lookDownWeight = 8 + profile.sleepiness / 6;
  const int restWeight = 6 + profile.sleepiness / 4;
  const int confusedWeight = clampWeight(8 + (profile.curiosity - profile.playfulness) / 8, 3);
  const int rareWeight = clampWeight(5 + (profile.playfulness + profile.sleepiness) / 18, 3);

  const int totalWeight = scanLeftWeight + scanRightWeight + lookUpWeight +
                          moodPulseWeight + favoredWeight + lookDownWeight +
                          restWeight + confusedWeight + rareWeight;

  int choice = static_cast<int>(nextRandom() % totalWeight);

  auto consume = [&](int weight) {
    if (choice < weight) return true;
    choice -= weight;
    return false;
  };

  if (consume(scanLeftWeight)) {
    action.scene = BehaviorScene::ScanLeft;
    action.expression = FaceExpression::LookLeft;
    action.durationMs = 800 + (nextRandom() % 450);
  } else if (consume(scanRightWeight)) {
    action.scene = BehaviorScene::ScanRight;
    action.expression = FaceExpression::LookRight;
    action.durationMs = 800 + (nextRandom() % 450);
  } else if (consume(lookUpWeight)) {
    action.scene = BehaviorScene::LookUp;
    action.expression = FaceExpression::LookUp;
    action.durationMs = 850 + (nextRandom() % 450);
  } else if (consume(moodPulseWeight)) {
    action.scene = BehaviorScene::MoodPulse;
    action.expression = mood.currentIdleExpression();
    action.status = mood.moodLabel();
    action.durationMs = 650 + (nextRandom() % 450);
  } else if (consume(favoredWeight)) {
    action.scene = BehaviorScene::FavoredPulse;
    action.expression = profile.favoredExpression;
    action.durationMs = 850 + (nextRandom() % 400);
    action.playful = true;
  } else if (consume(lookDownWeight)) {
    action.scene = BehaviorScene::LookDown;
    action.expression = FaceExpression::LookDown;
    action.durationMs = 850 + (nextRandom() % 350);
  } else if (consume(restWeight)) {
    action.scene = BehaviorScene::RestPause;
    action.expression = FaceExpression::Sleepy;
    action.status = "Resting";
    action.durationMs = 1100 + (nextRandom() % 700);
  } else if (consume(confusedWeight)) {
    action.scene = BehaviorScene::RarePulse;
    action.expression = FaceExpression::Confused;
    action.durationMs = 750 + (nextRandom() % 400);
  } else {
    action.scene = BehaviorScene::RarePulse;
    action.expression = profile.rareExpression;
    action.durationMs = 800 + (nextRandom() % 550);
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
