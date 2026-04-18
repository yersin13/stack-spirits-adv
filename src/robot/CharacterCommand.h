#pragma once

#include <Arduino.h>

enum class CharacterCommandType {
  None,
  Greeting,
  Listening,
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
