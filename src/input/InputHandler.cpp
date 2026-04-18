#include "InputHandler.h"
#include <M5Cardputer.h>

namespace {
InputEvent mapKeyToEvent(char key) {
  InputEvent event;

  if (key >= '1' && key <= '5') {
    event.type = InputEventType::QuickSkin;
    event.skinIndex = key - '1';
    return event;
  }

  switch (key) {
    case '`':
    case '\t':
      event.type = InputEventType::ToggleMenu;
      return event;
    case '\b':
      event.type = InputEventType::Back;
      return event;
    case '\r':
    case '\n':
    case ' ':
      event.type = InputEventType::Select;
      return event;
    case ';':
    case 'w':
    case 'W':
      event.type = InputEventType::NavigateUp;
      return event;
    case '.':
    case 'x':
    case 'X':
      event.type = InputEventType::NavigateDown;
      return event;
    case 'i':
    case 'I':
      event.type = InputEventType::QuickExpression;
      event.expression = FaceExpression::Idle;
      event.label = "Idle";
      return event;
    case 'h':
    case 'H':
      event.type = InputEventType::QuickExpression;
      event.expression = FaceExpression::Happy;
      event.label = "Happy";
      return event;
    case 'c':
    case 'C':
      event.type = InputEventType::QuickExpression;
      event.expression = FaceExpression::Curious;
      event.label = "Curious";
      return event;
    case 's':
    case 'S':
      event.type = InputEventType::QuickExpression;
      event.expression = FaceExpression::Surprised;
      event.label = "Surprised";
      return event;
    case 'e':
    case 'E':
    case 'y':
    case 'Y':
      event.type = InputEventType::QuickExpression;
      event.expression = FaceExpression::Sleepy;
      event.label = "Sleepy";
      return event;
    case 'r':
    case 'R':
      event.type = InputEventType::QuickExpression;
      event.expression = FaceExpression::Scared;
      event.label = "Scared";
      return event;
    case 'a':
    case 'A':
      event.type = InputEventType::QuickExpression;
      event.expression = FaceExpression::Angry;
      event.label = "Angry";
      return event;
    case 'd':
    case 'D':
      event.type = InputEventType::QuickExpression;
      event.expression = FaceExpression::Sad;
      event.label = "Sad";
      return event;
    case 'm':
    case 'M':
      event.type = InputEventType::QuickExpression;
      event.expression = FaceExpression::Mischief;
      event.label = "Mischief";
      return event;
    case 'n':
    case 'N':
      event.type = InputEventType::QuickExpression;
      event.expression = FaceExpression::Confused;
      event.label = "Confused";
      return event;
    case 'f':
    case 'F':
      event.type = InputEventType::QuickExpression;
      event.expression = FaceExpression::Focused;
      event.label = "Focused";
      return event;
    default:
      return event;
  }
}
}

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
      emitEventForKey(pressed);
    }
  } else {
    heldKey = 0;
  }
}

void InputHandler::onKey(std::function<void(char)> cb)       { keyCb = cb; }
void InputHandler::onEvent(std::function<void(const InputEvent&)> cb) { eventCb = cb; }
void InputHandler::onLongPress(std::function<void(char)> cb) { longPressCb = cb; }

void InputHandler::emitEventForKey(char key) {
  if (!eventCb) return;
  InputEvent event = mapKeyToEvent(key);
  if (event.type != InputEventType::None) {
    eventCb(event);
  }
}
