#include "InputHandler.h"
#include <M5Cardputer.h>

void InputHandler::begin() {}

void InputHandler::update() {
  M5Cardputer.update();

  if (!M5Cardputer.Keyboard.isChange()) {
    if (heldKey && !longFired && millis() - keyDownAt >= LONG_PRESS_MS) {
      longFired = true;
      if (longPressCb) longPressCb(heldKey);
    }
    return;
  }

  if (M5Cardputer.Keyboard.isPressed()) {
    auto& kb = M5Cardputer.Keyboard.keysState();

    char pressed = 0;
    if (!kb.word.empty()) pressed = kb.word[0];
    else if (kb.del)      pressed = '\b';
    else if (kb.enter)    pressed = '\r';
    else if (kb.tab)      pressed = '\t';
    else if (kb.opt)      pressed = '`';   // backtick = menu toggle on Cardputer

    if (pressed && pressed != heldKey) {
      heldKey    = pressed;
      keyDownAt  = millis();
      longFired  = false;
      if (keyCb) keyCb(pressed);
    }
  } else {
    heldKey = 0;
  }
}

void InputHandler::onKey(std::function<void(char)> cb)       { keyCb = cb; }
void InputHandler::onLongPress(std::function<void(char)> cb) { longPressCb = cb; }
