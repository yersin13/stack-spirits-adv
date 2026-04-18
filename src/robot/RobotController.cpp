#include "RobotController.h"

RobotController::RobotController(CharacterOutputRouter& outputRouter, Settings& appSettings)
  : output(outputRouter), settings(appSettings) {}

namespace {
CharacterCommand makeCommand(CharacterCommandType type, int value = -1) {
  CharacterCommand command;
  command.type = type;
  command.value = value;
  return command;
}
}

void RobotController::execute(const CharacterCommand& command) {
  switch (command.type) {
    case CharacterCommandType::Greeting:
      triggerGreeting();
      break;
    case CharacterCommandType::Thinking:
      triggerThinking();
      break;
    case CharacterCommandType::Sleeping:
      triggerSleeping();
      break;
    case CharacterCommandType::SendState:
      sendSimulatorState();
      break;
    case CharacterCommandType::MenuOpened:
      notifyMenuOpened();
      break;
    case CharacterCommandType::MenuClosed:
      notifyMenuClosed();
      break;
    case CharacterCommandType::DirectExpression:
      notifyDirectExpression();
      break;
    case CharacterCommandType::SetCharacter:
      if (command.value >= 0) {
        setCharacterBySkin(command.value);
      }
      break;
    case CharacterCommandType::None:
    default:
      break;
  }
}

void RobotController::begin() {
  settings.recordBoot();
  core.begin();
  output.begin();
  output.setIdleExpression(core.idleExpression());
  currentState = core.state();
  output.setState(currentState);
  setStatusText(core.stateLabel());
  showCharacterLine(DialogueEvent::Boot);
  CharacterOutputIntent intent;
  intent.playSound = true;
  intent.soundCue = SoundCue::Boot;
  output.apply(intent, core.profile());
}

void RobotController::update() {
  const unsigned long now = millis();
  applyReaction(core.update(now));
  currentState = core.state();
  output.setIdleExpression(core.idleExpression());
}

void RobotController::triggerGreeting() { applyReaction(core.execute(makeCommand(CharacterCommandType::Greeting))); }
void RobotController::triggerThinking() { applyReaction(core.execute(makeCommand(CharacterCommandType::Thinking))); }
void RobotController::triggerSleeping() {
  applyReaction(core.execute(makeCommand(CharacterCommandType::Sleeping)));
}

void RobotController::setCharacterBySkin(int skinIndex) {
  settings.recordCharacterSwitch(skinIndex);
  applyReaction(core.execute(makeCommand(CharacterCommandType::SetCharacter, skinIndex)));

  Serial.print("[CHARACTER] ");
  Serial.print(core.profile().name);
  Serial.print(" mood=");
  Serial.println(core.moodLabel());
}

void RobotController::notifyDirectExpression() {
  applyReaction(core.execute(makeCommand(CharacterCommandType::DirectExpression)));
}

void RobotController::notifyMenuOpened() {
  applyReaction(core.execute(makeCommand(CharacterCommandType::MenuOpened)));
}

void RobotController::notifyMenuClosed() {
  applyReaction(core.execute(makeCommand(CharacterCommandType::MenuClosed)));
}

void RobotController::changeState(RobotState newState) {
  applyReaction(core.setState(newState));
}

const char* RobotController::stateToString(RobotState state) const {
  switch (state) {
    case RobotState::Idle:      return "Idle";
    case RobotState::Listening: return "Listening";
    case RobotState::Thinking:  return "Thinking";
    case RobotState::Speaking:  return "Speaking";
    case RobotState::Error:     return "Error";
    case RobotState::Happy:     return "Happy";
    case RobotState::Sad:       return "Sad";
    default:                    return "Unknown";
  }
}

RobotSnapshot RobotController::snapshot() const {
  RobotSnapshot data;
  data.state = core.state();
  data.stateLabel = core.stateLabel();
  data.moodLabel = core.moodLabel();
  data.characterName = core.profile().name;
  data.uptimeMs = millis();
  data.bootCount = settings.bootCount;
  data.interactionCount = settings.interactionCount;
  data.favoriteCharacter = (settings.currentFavoriteSkin() == settings.activeSkin);
  return data;
}

void RobotController::sendSimulatorState() {
  const RobotSnapshot data = snapshot();
  Serial.print("{\"state\":\"");
  Serial.print(data.stateLabel);
  Serial.print("\",\"uptime\":");
  Serial.print(data.uptimeMs);
  Serial.print(",\"mood\":\"");
  Serial.print(data.moodLabel);
  Serial.print("\",\"character\":\"");
  Serial.print(data.characterName);
  Serial.print("\",\"boots\":");
  Serial.print(data.bootCount);
  Serial.print("\",\"interactions\":");
  Serial.print(data.interactionCount);
  Serial.print(",\"favorite\":");
  Serial.print(data.favoriteCharacter ? "true" : "false");
  Serial.println("}");
}

void RobotController::applyReaction(const CharacterReaction& reaction) {
  currentState = core.state();

  if (reaction.hasIntent) {
    output.apply(reaction.intent, core.profile());
    if (reaction.intent.setStatus && reaction.intent.statusText != nullptr) {
      lastStatusChangeAt = millis();
    }
  }

  output.setState(currentState);
  output.setIdleExpression(core.idleExpression());

  if (reaction.recordInteraction) {
    settings.recordInteraction(settings.activeSkin);
  }

  if (reaction.hasDialogue &&
      (reaction.dialogueEvent != DialogueEvent::IdleAction || canShowIdleDialogue())) {
    showCharacterLine(reaction.dialogueEvent, &reaction.action);
  }

  if (reaction.logBehavior && reaction.logLabel != nullptr) {
    Serial.print("[BEHAVIOR] ");
    Serial.println(reaction.logLabel);
  }

  if (reaction.hasDialogue && reaction.dialogueEvent == DialogueEvent::Greeting) {
    Serial.println("[MOTION] nod");
    Serial.println("[AUDIO] Hello!");
  } else if (reaction.hasDialogue && reaction.dialogueEvent == DialogueEvent::Thinking) {
    Serial.println("[MOTION] look up");
  }
}

void RobotController::showCharacterLine(DialogueEvent event, const BehaviorAction* action) {
  setStatusText(CharacterDialogue::lineForEvent(core.profile(), event, core.moodEngine(), dialogueContext(), action));
}

DialogueContext RobotController::dialogueContext() const {
  DialogueContext context;
  context.bootCount = settings.bootCount;
  context.interactionCount = settings.interactionCount;
  context.favoriteCharacter = (settings.currentFavoriteSkin() == settings.activeSkin);
  return context;
}

void RobotController::setStatusText(const char* text) {
  output.setStatusText(text);
  lastStatusChangeAt = millis();
}

bool RobotController::canShowIdleDialogue() const {
  return millis() - lastStatusChangeAt >= 6000;
}
