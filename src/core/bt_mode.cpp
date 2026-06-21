#include "bt_mode.h"
#include <Preferences.h>

static const char *BT_PREF_NS = "yrbt";
static const char *BT_PREF_KEY = "bt";
static bool btBootSession = false;

bool consumeBtBootMode() {
  Preferences prefs;
  bool requested = false;
  if (prefs.begin(BT_PREF_NS, false)) {
    requested = prefs.getBool(BT_PREF_KEY, false);
    // FONTOS: azonnal töröljük, így hiba/reset után nem tud bootloopban ragadni.
    if (requested) prefs.putBool(BT_PREF_KEY, false);
    prefs.end();
  }
  btBootSession = requested;
  return requested;
}

bool btBootMode() {
  return btBootSession;
}

void setBtBootMode(bool enable) {
  Preferences prefs;
  if (prefs.begin(BT_PREF_NS, false)) {
    prefs.putBool(BT_PREF_KEY, enable);
    prefs.end();
  }
}

void restartToBtMode() {
  setBtBootMode(true);
  delay(150);
  ESP.restart();
}

void restartToRadioMode() {
  setBtBootMode(false);
  delay(150);
  ESP.restart();
}
