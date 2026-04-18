#include "RobotController.h"

RobotController::RobotController(CharacterOutputRouter& outputRouter, Settings& appSettings)
  : output(outputRouter), settings(appSettings) {}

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
  mood.begin(profile);
  behavior.begin(profile);
  output.begin();
  mood.onEvent(MoodEvent::Boot);
  output.setIdleExpression(mood.currentIdleExpression());
  changeState(RobotState::Idle);
  showCharacterLine(DialogueEvent::Boot);
  CharacterOutputIntent intent;
  intent.playSound = true;
  intent.soundCue = SoundCue::Boot;
  output.apply(intent, profile);
}

void RobotController::update() {
  const unsigned long now = millis();
  mood.update(now);
  output.setIdleExpression(mood.currentIdleExpression());

  if (currentState == RobotState::Idle) {
    const BehaviorAction action = behavior.update(now, mood);
    if (action.trigger) {
      mood.onEvent(MoodEvent::IdlePulse);
      CharacterOutputIntent intent;
      intent.setOverrideExpression = true;
      intent.overrideExpression = action.expression;
      intent.overrideDurationMs = static_cast<int>(action.durationMs);
      output.apply(intent, profile);
      if (shouldShowIdleLine(action)) {
        showCharacterLine(DialogueEvent::IdleAction, &action);
      }
      if (action.playful) {
        settings.recordInteraction(settings.activeSkin);
      }
      CharacterOutputIntent soundIntent;
      soundIntent.playSound = true;
      soundIntent.soundCue = SoundCue::IdleAction;
      output.apply(soundIntent, profile);
      Serial.print("[BEHAVIOR] ");
      Serial.println(action.status != nullptr ? action.status : "Idle pulse");
    }
  }

  if (currentState == RobotState::Happy || currentState == RobotState::Listening) {
    if (now - stateStart >= 2000) changeState(RobotState::Idle);
  }
  if (currentState == RobotState::Thinking) {
    if (now - stateStart >= 3000) changeState(RobotState::Idle);
  }
  if (currentState == RobotState::Speaking) {
    if (now - stateStart >= 4000) changeState(RobotState::Idle);
  }
}

void RobotController::triggerGreeting() { changeState(RobotState::Happy); }
void RobotController::triggerThinking() { changeState(RobotState::Thinking); }
void RobotController::triggerSleeping() {
  mood.onEvent(MoodEvent::SleepingStarted);
  CharacterOutputIntent intent;
  intent.setOverrideExpression = true;
  intent.overrideExpression = FaceExpression::Sleepy;
  intent.overrideDurationMs = 0;
  output.apply(intent, profile);
  settings.recordInteraction(settings.activeSkin);
  showCharacterLine(DialogueEvent::Sleeping);
  CharacterOutputIntent soundIntent;
  soundIntent.playSound = true;
  soundIntent.soundCue = SoundCue::Sleeping;
  output.apply(soundIntent, profile);
}

void RobotController::setCharacterBySkin(int skinIndex) {
  profile = CharacterProfile::forSkinIndex(skinIndex);
  settings.recordCharacterSwitch(skinIndex);
  mood.setProfile(profile);
  mood.onEvent(MoodEvent::CharacterChanged);
  behavior.setProfile(profile);
  output.setIdleExpression(mood.currentIdleExpression());
  showCharacterLine(DialogueEvent::CharacterChanged);
  CharacterOutputIntent soundIntent;
  soundIntent.playSound = true;
  soundIntent.soundCue = SoundCue::CharacterChanged;
  output.apply(soundIntent, profile);

  Serial.print("[CHARACTER] ");
  Serial.print(profile.name);
  Serial.print(" mood=");
  Serial.println(mood.moodLabel());
}

void RobotController::notifyDirectExpression() {
  mood.onEvent(MoodEvent::DirectExpression);
  output.setIdleExpression(mood.currentIdleExpression());
  settings.recordInteraction(settings.activeSkin);
  showCharacterLine(DialogueEvent::DirectExpression);
  CharacterOutputIntent soundIntent;
  soundIntent.playSound = true;
  soundIntent.soundCue = SoundCue::DirectExpression;
  output.apply(soundIntent, profile);
}

void RobotController::notifyMenuOpened() {
  CharacterOutputIntent soundIntent;
  soundIntent.playSound = true;
  soundIntent.soundCue = SoundCue::MenuOpen;
  output.apply(soundIntent, profile);
}

void RobotController::notifyMenuClosed() {
  CharacterOutputIntent soundIntent;
  soundIntent.playSound = true;
  soundIntent.soundCue = SoundCue::MenuClose;
  output.apply(soundIntent, profile);
}

void RobotController::changeState(RobotState newState) {
  currentState = newState;
  stateStart   = millis();

  Serial.print("[STATE] ");
  Serial.println(stateToString(currentState));

  output.setStatusText(stateToString(currentState));
  output.setState(currentState);

  switch (currentState) {
    case RobotState::Happy:
      mood.onEvent(MoodEvent::Greeting);
      settings.recordInteraction(settings.activeSkin);
      showCharacterLine(DialogueEvent::Greeting);
      {
        CharacterOutputIntent soundIntent;
        soundIntent.playSound = true;
        soundIntent.soundCue = SoundCue::Greeting;
        output.apply(soundIntent, profile);
      }
      Serial.println("[MOTION] nod");
      Serial.println("[AUDIO] Hello!");
      break;
    case RobotState::Thinking:
      mood.onEvent(MoodEvent::ThinkingStarted);
      settings.recordInteraction(settings.activeSkin);
      showCharacterLine(DialogueEvent::Thinking);
      {
        CharacterOutputIntent soundIntent;
        soundIntent.playSound = true;
        soundIntent.soundCue = SoundCue::Thinking;
        output.apply(soundIntent, profile);
      }
      Serial.println("[MOTION] look up");
      break;
    default: break;
  }

  CharacterOutputIntent idleIntent;
  idleIntent.setIdleExpression = true;
  idleIntent.idleExpression = mood.currentIdleExpression();
  output.apply(idleIntent, profile);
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
  data.state = currentState;
  data.stateLabel = stateToString(currentState);
  data.moodLabel = mood.moodLabel();
  data.characterName = profile.name;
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

void RobotController::showCharacterLine(DialogueEvent event, const BehaviorAction* action) {
  output.setStatusText(CharacterDialogue::lineForEvent(profile, event, mood, dialogueContext(), action));
}

bool RobotController::shouldShowIdleLine(const BehaviorAction& action) const {
  switch (action.scene) {
    case BehaviorScene::MoodPulse:
    case BehaviorScene::RestPause:
    case BehaviorScene::FavoredPulse:
      return true;
    default:
      return false;
  }
}

DialogueContext RobotController::dialogueContext() const {
  DialogueContext context;
  context.bootCount = settings.bootCount;
  context.interactionCount = settings.interactionCount;
  context.favoriteCharacter = (settings.currentFavoriteSkin() == settings.activeSkin);
  return context;
}
