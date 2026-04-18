#include "Settings.h"

void Settings::begin() {
  prefs.begin("stackchan", false);
  activeSkin = prefs.getInt("skin",      0);
  brightness = prefs.getInt("bright",   80);
  animSpeed  = prefs.getInt("animSpd", 100);
  blinkRate  = prefs.getInt("blink",  3600);
}

void Settings::save() {
  prefs.putInt("skin",    activeSkin);
  prefs.putInt("bright",  brightness);
  prefs.putInt("animSpd", animSpeed);
  prefs.putInt("blink",   blinkRate);
}
