#include "AmbientListener.h"
#include <M5Cardputer.h>

#ifndef STACK_SPIRITS_ENABLE_MIC_REACTIVE
#define STACK_SPIRITS_ENABLE_MIC_REACTIVE 1
#endif

void AmbientListener::begin() {
#if STACK_SPIRITS_ENABLE_MIC_REACTIVE
  auto cfg = M5Cardputer.Mic.config();
  cfg.sample_rate = 16000;
  cfg.over_sampling = 4;
  cfg.magnification = 4;
  cfg.noise_filter_level = 8;
  M5Cardputer.Mic.config(cfg);
  enabled = M5Cardputer.Mic.begin();
#else
  enabled = false;
#endif
}

bool AmbientListener::update(unsigned long now) {
  if (!enabled) return false;
  if (now - lastPollAt < POLL_INTERVAL_MS) return false;
  lastPollAt = now;

  if (now - lastTriggerAt < COOLDOWN_MS) return false;

  int16_t samples[SAMPLE_COUNT];
  if (!M5Cardputer.Mic.record(samples, SAMPLE_COUNT, 16000, false)) {
    return false;
  }

  uint32_t sum = 0;
  for (int i = 0; i < SAMPLE_COUNT; ++i) {
    sum += static_cast<uint32_t>(abs(samples[i]));
  }

  const uint32_t average = sum / SAMPLE_COUNT;
  if (average >= static_cast<uint32_t>(TRIGGER_LEVEL)) {
    lastTriggerAt = now;
    return true;
  }

  return false;
}
