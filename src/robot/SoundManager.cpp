#include "SoundManager.h"
#include <M5Cardputer.h>

void SoundManager::begin() {
  M5Cardputer.Speaker.begin();
  M5Cardputer.Speaker.setVolume(180);
}

void SoundManager::play(SoundCue cue, const CharacterProfile& profile) {
  switch (cue) {
    case SoundCue::Boot:
      M5Cardputer.Speaker.tone(profile.voiceTone, 80);
      delay(10);
      M5Cardputer.Speaker.tone(profile.accentTone, 120);
      break;
    case SoundCue::CharacterChanged:
      M5Cardputer.Speaker.tone(profile.accentTone, 70);
      delay(8);
      M5Cardputer.Speaker.tone(profile.voiceTone, 90);
      break;
    case SoundCue::Greeting:
      M5Cardputer.Speaker.tone(profile.voiceTone, 90);
      delay(8);
      M5Cardputer.Speaker.tone(profile.accentTone, 120);
      break;
    case SoundCue::Thinking:
      M5Cardputer.Speaker.tone(profile.voiceTone - 120, 80);
      delay(8);
      M5Cardputer.Speaker.tone(profile.voiceTone, 90);
      break;
    case SoundCue::Sleeping:
      M5Cardputer.Speaker.tone(profile.voiceTone - 280, 180);
      break;
    case SoundCue::DirectExpression:
      M5Cardputer.Speaker.tone(profile.accentTone, 60);
      break;
    case SoundCue::IdleAction:
      M5Cardputer.Speaker.tone(profile.voiceTone - 80, 40);
      break;
    case SoundCue::MenuOpen:
      M5Cardputer.Speaker.tone(1400, 45);
      delay(8);
      M5Cardputer.Speaker.tone(1900, 60);
      break;
    case SoundCue::MenuClose:
      M5Cardputer.Speaker.tone(1800, 45);
      delay(8);
      M5Cardputer.Speaker.tone(1300, 60);
      break;
  }
}
