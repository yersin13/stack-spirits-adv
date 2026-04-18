#pragma once

#include <Preferences.h>

class Settings {
public:
  void begin();
  void save();

  int  activeSkin  = 0;
  int  brightness  = 80;
  int  animSpeed   = 100;
  int  blinkRate   = 3600;

private:
  Preferences prefs;
};
