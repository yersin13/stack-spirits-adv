#include "CharacterDialogue.h"

namespace {
const char* lunaLine(DialogueEvent event,
                     const MoodEngine& mood,
                     const DialogueContext& context,
                     const BehaviorAction* action) {
  switch (event) {
    case DialogueEvent::Boot:
      if (context.bootCount <= 1) return "Ready";
      if (context.favoriteCharacter) return "Luna";
      return "Back";
    case DialogueEvent::CharacterChanged:
      return "Luna";
    case DialogueEvent::Greeting: return "Hello";
    case DialogueEvent::Thinking: return "Thinking";
    case DialogueEvent::Sleeping: return "Resting";
    case DialogueEvent::DirectExpression: return "Updated";
    case DialogueEvent::IdleAction:
      if (action != nullptr && action->scene == BehaviorScene::RestPause) return "Resting";
      return mood.moodLabel();
  }
  return "Calm";
}

const char* totoroLine(DialogueEvent event,
                       const MoodEngine& mood,
                       const DialogueContext& context,
                       const BehaviorAction* action) {
  switch (event) {
    case DialogueEvent::Boot:
      if (context.bootCount <= 1) return "Ready";
      if (context.favoriteCharacter) return "Totoro";
      return "Back";
    case DialogueEvent::CharacterChanged:
      return "Totoro";
    case DialogueEvent::Greeting: return "Hello";
    case DialogueEvent::Thinking: return "Thinking";
    case DialogueEvent::Sleeping: return "Resting";
    case DialogueEvent::DirectExpression: return "Updated";
    case DialogueEvent::IdleAction:
      if (action != nullptr && action->scene == BehaviorScene::RestPause) return "Resting";
      return mood.moodLabel();
  }
  return "Cozy";
}

const char* jijiLine(DialogueEvent event,
                     const MoodEngine& mood,
                     const DialogueContext& context,
                     const BehaviorAction* action) {
  switch (event) {
    case DialogueEvent::Boot:
      if (context.interactionCount > 30) return "Back";
      return "Ready";
    case DialogueEvent::CharacterChanged:
      return "Jiji";
    case DialogueEvent::Greeting: return "Hello";
    case DialogueEvent::Thinking: return "Thinking";
    case DialogueEvent::Sleeping: return "Resting";
    case DialogueEvent::DirectExpression: return "Updated";
    case DialogueEvent::IdleAction:
      if (action != nullptr && action->scene == BehaviorScene::FavoredPulse) return "Alert";
      return mood.moodLabel();
  }
  return "Mischief";
}

const char* calciferLine(DialogueEvent event,
                         const MoodEngine& mood,
                         const DialogueContext& context,
                         const BehaviorAction* action) {
  switch (event) {
    case DialogueEvent::Boot:
      if (context.bootCount <= 1) return "Ready";
      if (context.interactionCount > 20) return "Back";
      return "Ready";
    case DialogueEvent::CharacterChanged:
      return "Calcifer";
    case DialogueEvent::Greeting: return "Hello";
    case DialogueEvent::Thinking: return "Thinking";
    case DialogueEvent::Sleeping: return "Resting";
    case DialogueEvent::DirectExpression: return "Updated";
    case DialogueEvent::IdleAction:
      if (action != nullptr && action->scene == BehaviorScene::FavoredPulse) return "Focused";
      return mood.moodLabel();
  }
  return "Charged";
}

const char* heenLine(DialogueEvent event,
                     const MoodEngine& mood,
                     const DialogueContext& context,
                     const BehaviorAction* action) {
  switch (event) {
    case DialogueEvent::Boot:
      if (context.bootCount <= 1) return "Ready";
      return context.favoriteCharacter ? "Heen" : "Back";
    case DialogueEvent::CharacterChanged:
      return "Heen";
    case DialogueEvent::Greeting: return "Hello";
    case DialogueEvent::Thinking: return "Thinking";
    case DialogueEvent::Sleeping: return "Resting";
    case DialogueEvent::DirectExpression: return "Updated";
    case DialogueEvent::IdleAction:
      if (action != nullptr && action->scene == BehaviorScene::LookDown) return "Resting";
      return mood.moodLabel();
  }
  return "Alert";
}

const char* fallbackLine(DialogueEvent event, const MoodEngine& mood, const DialogueContext&, const BehaviorAction*) {
  switch (event) {
    case DialogueEvent::Boot: return "Ready";
    case DialogueEvent::CharacterChanged: return "Switched";
    case DialogueEvent::Greeting: return "Hello";
    case DialogueEvent::Thinking: return "Thinking";
    case DialogueEvent::Sleeping: return "Rest mode";
    case DialogueEvent::DirectExpression: return "Updated";
    case DialogueEvent::IdleAction: return mood.moodLabel();
  }
  return mood.moodLabel();
}
}

const char* CharacterDialogue::lineForEvent(const CharacterProfile& profile,
                                            DialogueEvent event,
                                            const MoodEngine& mood,
                                            const DialogueContext& context,
                                            const BehaviorAction* action) {
  if (strcmp(profile.name, "Luna") == 0) return lunaLine(event, mood, context, action);
  if (strcmp(profile.name, "Totoro") == 0) return totoroLine(event, mood, context, action);
  if (strcmp(profile.name, "Jiji") == 0) return jijiLine(event, mood, context, action);
  if (strcmp(profile.name, "Calcifer") == 0) return calciferLine(event, mood, context, action);
  if (strcmp(profile.name, "Heen") == 0) return heenLine(event, mood, context, action);
  return fallbackLine(event, mood, context, action);
}
