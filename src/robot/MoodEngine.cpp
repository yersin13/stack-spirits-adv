#include "MoodEngine.h"

namespace {
int averageRounded(int a, int b) {
  return (a + b + 1) / 2;
}
}

void MoodEngine::begin(const CharacterProfile& nextProfile) {
  profile = nextProfile;
  applyProfileBaseline();
  lastDriftAt = millis();
}

void MoodEngine::setProfile(const CharacterProfile& nextProfile) {
  profile = nextProfile;
  applyProfileBaseline();
}

void MoodEngine::onEvent(MoodEvent event) {
  switch (event) {
    case MoodEvent::Boot:
      liveliness = clampStat(profile.playfulness + 6);
      curiosity = clampStat(profile.curiosity + 4);
      break;
    case MoodEvent::CharacterChanged:
      applyProfileBaseline();
      liveliness = clampStat(liveliness + 4);
      curiosity = clampStat(curiosity + 10);
      break;
    case MoodEvent::Greeting:
      liveliness = clampStat(liveliness + 12);
      drowsiness = clampStat(drowsiness - 10);
      break;
    case MoodEvent::ThinkingStarted:
      curiosity = clampStat(curiosity + 14);
      liveliness = clampStat(liveliness - 4);
      break;
    case MoodEvent::SleepingStarted:
      drowsiness = clampStat(drowsiness + 18);
      liveliness = clampStat(liveliness - 8);
      break;
    case MoodEvent::IdlePulse:
      curiosity = clampStat(curiosity + 2);
      drowsiness = clampStat(drowsiness + 1);
      break;
    case MoodEvent::DirectExpression:
      liveliness = clampStat(liveliness + 5);
      curiosity = clampStat(curiosity + 6);
      drowsiness = clampStat(drowsiness - 3);
      break;
  }
}

void MoodEngine::update(unsigned long now) {
  if (lastDriftAt == 0) {
    lastDriftAt = now;
    return;
  }

  if (now - lastDriftAt < 5000) return;
  lastDriftAt = now;

  liveliness = averageRounded(liveliness, profile.playfulness);
  drowsiness = averageRounded(drowsiness, profile.sleepiness);
  curiosity = averageRounded(curiosity, profile.curiosity);
}

FaceExpression MoodEngine::currentIdleExpression() const {
  if (drowsiness >= 70) return FaceExpression::Sleepy;
  if (curiosity >= 68) return FaceExpression::Curious;
  if (liveliness >= 72) return profile.favoredExpression;
  if (liveliness <= 28) return profile.rareExpression;
  return profile.defaultIdleExpression;
}

const char* MoodEngine::moodLabel() const {
  if (drowsiness >= 70) return "Drowsy";
  if (curiosity >= 68) return "Curious";
  if (liveliness >= 72) return "Playful";
  if (liveliness <= 28) return "Quiet";
  return "Calm";
}

int MoodEngine::clampStat(int value) {
  if (value < 0) return 0;
  if (value > 100) return 100;
  return value;
}

void MoodEngine::applyProfileBaseline() {
  liveliness = clampStat(profile.playfulness);
  drowsiness = clampStat(profile.sleepiness);
  curiosity = clampStat(profile.curiosity);
}
