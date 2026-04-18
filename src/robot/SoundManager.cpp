#include "SoundManager.h"
#include <M5Cardputer.h>

#ifndef STACK_SPIRITS_ENABLE_SOUND
#define STACK_SPIRITS_ENABLE_SOUND 1
#endif

namespace {
uint16_t clampTone(int tone) {
  if (tone < 220) return 220;
  if (tone > 2400) return 2400;
  return static_cast<uint16_t>(tone);
}
}

void SoundManager::begin() {
#if STACK_SPIRITS_ENABLE_SOUND
  enabled = true;
  M5Cardputer.Speaker.begin();
  M5Cardputer.Speaker.setVolume(72);
#else
  enabled = false;
#endif
}

void SoundManager::play(SoundCue cue, const CharacterProfile& profile) {
  if (!enabled) return;

  const uint16_t voice = clampTone(profile.voiceTone);
  const uint16_t accent = clampTone((profile.voiceTone * 3 + profile.accentTone) / 4);

  switch (cue) {
    case SoundCue::Boot:
      M5Cardputer.Speaker.tone(voice, 55);
      delay(12);
      M5Cardputer.Speaker.tone(clampTone(voice + 90), 80);
      break;
    case SoundCue::CharacterChanged:
      M5Cardputer.Speaker.tone(accent, 45);
      delay(10);
      M5Cardputer.Speaker.tone(voice, 55);
      break;
    case SoundCue::Greeting:
      M5Cardputer.Speaker.tone(voice, 45);
      delay(10);
      M5Cardputer.Speaker.tone(clampTone(voice + 70), 60);
      break;
    case SoundCue::Thinking:
      M5Cardputer.Speaker.tone(clampTone(voice - 110), 35);
      delay(18);
      M5Cardputer.Speaker.tone(voice, 35);
      break;
    case SoundCue::Sleeping:
      M5Cardputer.Speaker.tone(clampTone(voice - 220), 100);
      break;
    case SoundCue::DirectExpression:
      M5Cardputer.Speaker.tone(accent, 30);
      break;
    case SoundCue::IdleAction:
      M5Cardputer.Speaker.tone(clampTone(voice - 90), 20);
      break;
    case SoundCue::MenuOpen:
      M5Cardputer.Speaker.tone(720, 22);
      delay(10);
      M5Cardputer.Speaker.tone(860, 28);
      break;
    case SoundCue::MenuClose:
      M5Cardputer.Speaker.tone(860, 20);
      delay(10);
      M5Cardputer.Speaker.tone(720, 24);
      break;
  }
}
