#include "Settings.h"

namespace {
template <typename T>
T clampValue(T value, T minimum, T maximum) {
  if (value < minimum) return minimum;
  if (value > maximum) return maximum;
  return value;
}
}

void Settings::begin() {
  prefs.begin("stackchan", false);
  activeSkin = clampValue(prefs.getInt("skin", 0), 0, SKIN_COUNT - 1);
  brightness = clampValue(prefs.getInt("bright", 80), 10, 100);
  animSpeed  = clampValue(prefs.getInt("animSpd", 100), 25, 200);
  blinkRate  = clampValue(prefs.getInt("blink", 3600), 800, 6000);
  bootCount = prefs.getULong("boots", 0);
  interactionCount = prefs.getULong("interact", 0);

  for (int i = 0; i < SKIN_COUNT; ++i) {
    char key[8];
    snprintf(key, sizeof(key), "skin%d", i);
    skinUseCounts[i] = prefs.getULong(key, 0);
  }
}

void Settings::save() {
  prefs.putInt("skin", activeSkin);
  prefs.putInt("bright", brightness);
  prefs.putInt("animSpd", animSpeed);
  prefs.putInt("blink", blinkRate);
  prefs.putULong("boots", bootCount);
  prefs.putULong("interact", interactionCount);

  for (int i = 0; i < SKIN_COUNT; ++i) {
    char key[8];
    snprintf(key, sizeof(key), "skin%d", i);
    prefs.putULong(key, skinUseCounts[i]);
  }
}

void Settings::resetDisplaySettings() {
  brightness = 80;
  animSpeed = 100;
  blinkRate = 3600;
  save();
}

void Settings::resetUsageStats() {
  bootCount = 0;
  interactionCount = 0;
  for (int i = 0; i < SKIN_COUNT; ++i) {
    skinUseCounts[i] = 0;
  }
  save();
}

void Settings::recordBoot() {
  ++bootCount;
  save();
}

void Settings::recordInteraction(int skinIndex) {
  ++interactionCount;
  if (skinIndex >= 0 && skinIndex < SKIN_COUNT) {
    ++skinUseCounts[skinIndex];
  }
  if ((interactionCount % 10UL) == 0) {
    save();
  }
}

void Settings::recordCharacterSwitch(int skinIndex) {
  activeSkin = skinIndex;
  if (skinIndex >= 0 && skinIndex < SKIN_COUNT) {
    ++skinUseCounts[skinIndex];
  }
  save();
}

int Settings::currentFavoriteSkin() const {
  int bestIndex = 0;
  unsigned long bestCount = skinUseCounts[0];
  for (int i = 1; i < SKIN_COUNT; ++i) {
    if (skinUseCounts[i] > bestCount) {
      bestCount = skinUseCounts[i];
      bestIndex = i;
    }
  }
  return bestIndex;
}
