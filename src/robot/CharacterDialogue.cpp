#include "CharacterDialogue.h"

namespace {
const char* lunaLine(DialogueEvent event, const MoodEngine& mood, const BehaviorAction* action) {
  switch (event) {
    case DialogueEvent::Boot: return "Soft reboot";
    case DialogueEvent::CharacterChanged: return "Luna online";
    case DialogueEvent::Greeting: return "Hi there";
    case DialogueEvent::Thinking: return "Thinking softly";
    case DialogueEvent::Sleeping: return "Drifting off";
    case DialogueEvent::DirectExpression: return "I see you";
    case DialogueEvent::IdleAction:
      if (action != nullptr && action->status != nullptr && strcmp(action->status, "Scanning") == 0) return "Moon watch";
      return mood.moodLabel();
  }
  return "Calm";
}

const char* totoroLine(DialogueEvent event, const MoodEngine& mood, const BehaviorAction* action) {
  switch (event) {
    case DialogueEvent::Boot: return "Awake enough";
    case DialogueEvent::CharacterChanged: return "Totoro here";
    case DialogueEvent::Greeting: return "Warm hello";
    case DialogueEvent::Thinking: return "Big thoughts";
    case DialogueEvent::Sleeping: return "Nap mode";
    case DialogueEvent::DirectExpression: return "Slow blink";
    case DialogueEvent::IdleAction:
      if (action != nullptr && action->status != nullptr && strcmp(action->status, "Watching") == 0) return "Forest watch";
      return mood.moodLabel();
  }
  return "Cozy";
}

const char* jijiLine(DialogueEvent event, const MoodEngine& mood, const BehaviorAction* action) {
  switch (event) {
    case DialogueEvent::Boot: return "Back again";
    case DialogueEvent::CharacterChanged: return "Jiji ready";
    case DialogueEvent::Greeting: return "Hey you";
    case DialogueEvent::Thinking: return "Scheming";
    case DialogueEvent::Sleeping: return "Not sleeping";
    case DialogueEvent::DirectExpression: return "Nice choice";
    case DialogueEvent::IdleAction:
      if (action != nullptr && action->status != nullptr && strcmp(action->status, "Watching") == 0) return "Caught that";
      return mood.moodLabel();
  }
  return "Mischief";
}

const char* calciferLine(DialogueEvent event, const MoodEngine& mood, const BehaviorAction* action) {
  switch (event) {
    case DialogueEvent::Boot: return "Sparked up";
    case DialogueEvent::CharacterChanged: return "Burn bright";
    case DialogueEvent::Greeting: return "Let's move";
    case DialogueEvent::Thinking: return "Hot idea";
    case DialogueEvent::Sleeping: return "Low flame";
    case DialogueEvent::DirectExpression: return "Ha, good";
    case DialogueEvent::IdleAction:
      if (action != nullptr && action->status != nullptr && strcmp(action->status, "Thinking") == 0) return "Heat rising";
      return mood.moodLabel();
  }
  return "Charged";
}

const char* heenLine(DialogueEvent event, const MoodEngine& mood, const BehaviorAction* action) {
  switch (event) {
    case DialogueEvent::Boot: return "All clear?";
    case DialogueEvent::CharacterChanged: return "Heen here";
    case DialogueEvent::Greeting: return "Hello...";
    case DialogueEvent::Thinking: return "Listening close";
    case DialogueEvent::Sleeping: return "Hiding away";
    case DialogueEvent::DirectExpression: return "Okay okay";
    case DialogueEvent::IdleAction:
      if (action != nullptr && action->status != nullptr && strcmp(action->status, "Scanning") == 0) return "Still looking";
      return mood.moodLabel();
  }
  return "Alert";
}
}

const char* CharacterDialogue::lineForEvent(const CharacterProfile& profile,
                                            DialogueEvent event,
                                            const MoodEngine& mood,
                                            const BehaviorAction* action) {
  if (strcmp(profile.name, "Luna") == 0) return lunaLine(event, mood, action);
  if (strcmp(profile.name, "Totoro") == 0) return totoroLine(event, mood, action);
  if (strcmp(profile.name, "Jiji") == 0) return jijiLine(event, mood, action);
  if (strcmp(profile.name, "Calcifer") == 0) return calciferLine(event, mood, action);
  if (strcmp(profile.name, "Heen") == 0) return heenLine(event, mood, action);
  return mood.moodLabel();
}
