#pragma once

#include <Arduino.h>
#include "../ui/FaceExpression.h"

enum class InputEventType {
  None,
  ToggleMenu,
  NavigateUp,
  NavigateDown,
  Select,
  Back,
  QuickSkin,
  QuickExpression
};

struct InputEvent {
  InputEventType type = InputEventType::None;
  int skinIndex = -1;
  FaceExpression expression = FaceExpression::Idle;
  const char* label = nullptr;
};
