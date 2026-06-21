#ifndef bt_mode_h
#define bt_mode_h

#include <Arduino.h>

// One-shot BT boot flag:
// - radio mode double click writes NVS flag and restarts
// - next boot reads it and immediately clears it
// - if BT startup crashes, the following boot falls back to normal radio/AP mode
bool consumeBtBootMode();
bool btBootMode();
void setBtBootMode(bool enable);
void restartToBtMode();
void restartToRadioMode();

#endif
