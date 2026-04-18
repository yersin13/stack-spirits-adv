#include "Settings.h"

void Settings::begin() {
  prefs.begin("stackchan", false);
  activeSkin = prefs.getInt("skin", 0);
  brightness = prefs.getInt("bright", 80);
  animSpeed  = prefs.getInt("animSpd", 100);
  blinkRate  = prefs.getInt("blink", 3600);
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
