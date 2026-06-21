#include "Arduino.h"
#include <WiFi.h>
#include "core/options.h"
#include "core/config.h"
#include "pluginsManager/pluginsManager.h"
#include "core/telnet.h"
#include "core/player.h"
#include "core/display.h"
#include "core/network.h"
#include "core/netserver.h"
#include "core/controls.h"
//#include "core/mqtt.h"
#include "core/optionschecker.h"
#include "core/timekeeper.h"
#include "core/bt_speaker.h"
#include "core/bt_mode.h"
#ifdef USE_NEXTION
#include "displays/nextion.h"
#endif

#if USE_OTA
#if ESP_ARDUINO_VERSION >= ESP_ARDUINO_VERSION_VAL(3, 0, 0)
#include <NetworkUdp.h>
#else
#include <WiFiUdp.h>
#endif
#include <ArduinoOTA.h>
#endif

#if DSP_HSPI || TS_HSPI || VS_HSPI
SPIClass  SPI2(HSPI);
#endif

extern __attribute__((weak)) void yoradio_on_setup();

#if USE_OTA
void setupOTA(){
  if(strlen(config.store.mdnsname)>0)
    ArduinoOTA.setHostname(config.store.mdnsname);
#ifdef OTA_PASS
  ArduinoOTA.setPassword(OTA_PASS);
#endif
  ArduinoOTA
    .onStart([]() {
      player.sendCommand({PR_STOP, 0});
      display.putRequest(NEWMODE, UPDATING);
      telnet.printf("Start OTA updating %s\n", ArduinoOTA.getCommand() == U_FLASH?"firmware":"filesystem");
    })
    .onEnd([]() {
      telnet.printf("\nEnd OTA update, Rebooting...\n");
      ESP.restart();
    })
    .onProgress([](unsigned int progress, unsigned int total) {
      telnet.printf("Progress OTA: %u%%\r", (progress / (total / 100)));
    })
    .onError([](ota_error_t error) {
      telnet.printf("Error[%u]: ", error);
      if (error == OTA_AUTH_ERROR) {
        telnet.printf("Auth Failed\n");
      } else if (error == OTA_BEGIN_ERROR) {
        telnet.printf("Begin Failed\n");
      } else if (error == OTA_CONNECT_ERROR) {
        telnet.printf("Connect Failed\n");
      } else if (error == OTA_RECEIVE_ERROR) {
        telnet.printf("Receive Failed\n");
      } else if (error == OTA_END_ERROR) {
        telnet.printf("End Failed\n");
      }
    });
  ArduinoOTA.begin();
}
#endif


static bool gBtOnlyMinimal = false;

static void btOnlyButtonLoop() {
#if USE_BT_SPEAKER && ENC_BTNB != 255
  static bool lastState = HIGH;
  static uint32_t pressStart = 0;
  static uint32_t lastRelease = 0;
  static uint8_t clickCount = 0;

  bool state = digitalRead(ENC_BTNB);
  uint32_t now = millis();

  if (lastState == HIGH && state == LOW) {
    pressStart = now;
  }

  if (lastState == LOW && state == HIGH) {
    uint32_t pressMs = now - pressStart;
    if (pressMs > 25 && pressMs < 1000) {
      if (now - lastRelease < 500) clickCount++;
      else clickCount = 1;
      lastRelease = now;

      if (clickCount >= 2) {
        Serial.println("##[BT]#\tDouble click: restart to radio mode");
        restartToRadioMode();
      }
    }
  }

  if (clickCount > 0 && (now - lastRelease > 700)) clickCount = 0;
  lastState = state;
#endif
}

void setup() {
  Serial.begin(115200);
  if(REAL_LEDBUILTIN!=255) pinMode(REAL_LEDBUILTIN, OUTPUT);

  // One-shot BT boot kérés. Bootkor azonnal töröljük, ezért hiba/reset után
  // automatikusan visszaesik normál rádió/AP módba, nem tud bootloopban ragadni.
  bool requestedBtOnly = consumeBtBootMode();

  // BT-only MINIMAL boot: nincs Wi-Fi, nincs AP, nincs webserver, nincs TFT init,
  // nincs yoRadio dekóder. Így marad a legtöbb RAM az A2DP-nek.
  if (requestedBtOnly) {
    Serial.println("##[BOOT]#\tBT-only MINIMAL mode requested (one-shot)");
    gBtOnlyMinimal = true;
#if ENC_BTNB != 255
    pinMode(ENC_BTNB, INPUT_PULLUP);
#endif
    WiFi.disconnect(true, true);
    WiFi.mode(WIFI_OFF);
    btSpeaker.begin();
    btSpeaker.startOnly();
    return;
  }

  if (yoradio_on_setup) yoradio_on_setup();
  pm.on_setup();
  config.init();

  display.init();
  player.init();
  btSpeaker.begin();
  network.begin();
  if (network.status != CONNECTED && network.status!=SDREADY) {
    netserver.begin();
    initControls();
    display.putRequest(DSP_START);
    while(!display.ready()) delay(10);
    return;
  }
  if(SDC_CS!=255) {
    display.putRequest(WAITFORSD, 0);
    Serial.print("##[BOOT]#\tSD search\t");
  }
  config.initPlaylistMode();
  netserver.begin();
  telnet.begin();
  initControls();
  display.putRequest(DSP_START);
  while(!display.ready()) delay(10);
  #if USE_OTA
    setupOTA();
  #endif
  if (config.getMode()==PM_SDCARD) player.initHeaders(config.station.url);
  player.lockOutput=false;
  if (config.store.smartstart == 1) {
    player.sendCommand({PR_PLAY, config.lastStation()});
  }
  pm.on_end_setup();
}

void loop() {
  if (gBtOnlyMinimal) {
    btSpeaker.loop();
    btOnlyButtonLoop();
    delay(5);
    return;
  }

  timekeeper.loop1();
  telnet.loop();
  if (btSpeaker.active()) {
    btSpeaker.loop();
  } else if (network.status == CONNECTED || network.status==SDREADY) {
    player.loop();
#if USE_OTA
    ArduinoOTA.handle();
#endif
  }
  loopControls();
  #ifdef NETSERVER_LOOP1
  netserver.loop();
  #endif
}

#include "core/audiohandlers.h"
