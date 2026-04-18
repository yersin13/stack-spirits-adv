#pragma once

#include <Preferences.h>

class Settings {
public:
  static constexpr int SKIN_COUNT = 5;

  void begin();
  void save();
  void resetDisplaySettings();
  void resetUsageStats();
  void recordBoot();
  void recordInteraction(int skinIndex);
  void recordCharacterSwitch(int skinIndex);
  int currentFavoriteSkin() const;

  int  activeSkin  = 0;
  int  brightness  = 80;
  int  animSpeed   = 100;
  int  blinkRate   = 3600;
  unsigned long bootCount = 0;
  unsigned long interactionCount = 0;
  unsigned long skinUseCounts[SKIN_COUNT] = { 0, 0, 0, 0, 0 };

private:
  Preferences prefs;
};
