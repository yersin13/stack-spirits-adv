#include "CharacterDialogue.h"

namespace {
const char* lunaLine(DialogueEvent event,
                     const MoodEngine& mood,
                     const DialogueContext& context,
                     const BehaviorAction* action) {
  switch (event) {
    case DialogueEvent::Boot:
      if (context.bootCount <= 1) return "Soft reboot";
      if (context.favoriteCharacter) return "Back to Luna";
      return "Quiet return";
    case DialogueEvent::CharacterChanged:
      return context.favoriteCharacter ? "Luna again" : "Luna online";
    case DialogueEvent::Greeting: return "Hi there";
    case DialogueEvent::Thinking: return "Thinking softly";
    case DialogueEvent::Sleeping: return "Drifting off";
    case DialogueEvent::DirectExpression: return "I see you";
    case DialogueEvent::IdleAction:
      if (action != nullptr && action->scene == BehaviorScene::ScanLeft) return "Moon watch";
      if (action != nullptr && action->scene == BehaviorScene::RestPause) return "Small pause";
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
      if (context.bootCount <= 1) return "Awake enough";
      if (context.favoriteCharacter) return "Back to cozy";
      return "Still waking";
    case DialogueEvent::CharacterChanged:
      return context.favoriteCharacter ? "Cozy favorite" : "Totoro here";
    case DialogueEvent::Greeting: return "Warm hello";
    case DialogueEvent::Thinking: return "Big thoughts";
    case DialogueEvent::Sleeping: return "Nap mode";
    case DialogueEvent::DirectExpression: return "Slow blink";
    case DialogueEvent::IdleAction:
      if (action != nullptr && action->scene == BehaviorScene::ScanRight) return "Forest watch";
      if (action != nullptr && action->scene == BehaviorScene::RestPause) return "Cozy pause";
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
      if (context.interactionCount > 30) return "You again";
      return "Back again";
    case DialogueEvent::CharacterChanged:
      return context.favoriteCharacter ? "Favorite trouble" : "Jiji ready";
    case DialogueEvent::Greeting: return "Hey you";
    case DialogueEvent::Thinking: return "Scheming";
    case DialogueEvent::Sleeping: return "Not sleeping";
    case DialogueEvent::DirectExpression: return "Nice choice";
    case DialogueEvent::IdleAction:
      if (action != nullptr && action->scene == BehaviorScene::ScanRight) return "Caught that";
      if (action != nullptr && action->scene == BehaviorScene::FavoredPulse) return "Still sharp";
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
      if (context.bootCount <= 1) return "Sparked up";
      if (context.interactionCount > 20) return "Back for heat";
      return "Warm start";
    case DialogueEvent::CharacterChanged:
      return context.favoriteCharacter ? "Favorite flame" : "Burn bright";
    case DialogueEvent::Greeting: return "Let's move";
    case DialogueEvent::Thinking: return "Hot idea";
    case DialogueEvent::Sleeping: return "Low flame";
    case DialogueEvent::DirectExpression: return "Ha, good";
    case DialogueEvent::IdleAction:
      if (action != nullptr && action->scene == BehaviorScene::LookUp) return "Heat rising";
      if (action != nullptr && action->scene == BehaviorScene::FavoredPulse) return "Still bright";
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
      if (context.bootCount <= 1) return "All clear?";
      return context.favoriteCharacter ? "Safe with Heen" : "Checking in";
    case DialogueEvent::CharacterChanged:
      return context.favoriteCharacter ? "Heen again" : "Heen here";
    case DialogueEvent::Greeting: return "Hello...";
    case DialogueEvent::Thinking: return "Listening close";
    case DialogueEvent::Sleeping: return "Hiding away";
    case DialogueEvent::DirectExpression: return "Okay okay";
    case DialogueEvent::IdleAction:
      if (action != nullptr && action->scene == BehaviorScene::ScanLeft) return "Still looking";
      if (action != nullptr && action->scene == BehaviorScene::LookDown) return "Keeping low";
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
