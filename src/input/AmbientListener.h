#pragma once

#include <Arduino.h>

class AmbientListener {
public:
  void begin();
  bool update(unsigned long now);

private:
  bool enabled = false;
  unsigned long lastPollAt = 0;
  unsigned long lastTriggerAt = 0;

  static constexpr unsigned long POLL_INTERVAL_MS = 250;
  static constexpr unsigned long COOLDOWN_MS = 6000;
  static constexpr int SAMPLE_COUNT = 128;
  static constexpr int TRIGGER_LEVEL = 2600;
};
