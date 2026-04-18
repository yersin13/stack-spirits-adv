#pragma once

#include <Arduino.h>

enum class CharacterCommandType {
  None,
  Greeting,
  Thinking,
  Sleeping,
  SendState,
  MenuOpened,
  MenuClosed,
  DirectExpression,
  SetCharacter
};

struct CharacterCommand {
  CharacterCommandType type = CharacterCommandType::None;
  int value = -1;
};
