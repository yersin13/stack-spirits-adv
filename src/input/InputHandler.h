#pragma once

#include <Arduino.h>
#include <functional>
#include "InputEvent.h"

class InputHandler {
public:
  void begin();
  void update();

  void onKey(std::function<void(char)> cb);
  void onEvent(std::function<void(const InputEvent&)> cb);
  void onLongPress(std::function<void(char)> cb);

private:
  std::function<void(char)> keyCb;
  std::function<void(const InputEvent&)> eventCb;
  std::function<void(char)> longPressCb;

  char heldKey = 0;
  unsigned long keyDownAt = 0;
  bool longFired = false;

  static constexpr unsigned long LONG_PRESS_MS = 600;
  void emitEventForKey(char key);
};
