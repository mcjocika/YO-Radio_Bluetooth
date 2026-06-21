#include "bt_speaker.h"

#if USE_BT_SPEAKER

#include <Arduino.h>
#include <WiFi.h>
#include <time.h>
#include <BluetoothA2DPSink.h>
#include "driver/i2s.h"
#include "player.h"
#include "config.h"
#include "display.h"
#include "network.h"
#include "netserver.h"
#include "telnet.h"
#include "bt_mode.h"
#include "../displays/dspcore.h"
#include "../displays/tools/utf8Rus.h"

#ifndef BT_SPEAKER_NAME
#define BT_SPEAKER_NAME "YoRadio-BT"
#endif

#ifndef BT_NO_CONNECTION_RETURN_MS
#define BT_NO_CONNECTION_RETURN_MS 120000UL
#endif

BtSpeaker btSpeaker;

// LEGACY, NEM AudioTools:
// Arduino-ESP32 2.0.x core alatt a pschatzmann ESP32-A2DP legacy I2S API-ja használható.
// Az AudioTools út nálad a BluetoothA2DPSink/I2SStream létrehozásánál LoadProhibited hibával eldőlt.
static BluetoothA2DPSink a2dp_sink;

// ---- Minimal BT-only TFT állapot ----
static bool btDisplayReady = false;
static bool btConnected = false;
static bool btAudioStarted = false;
static bool btScreenDirty = true;
static uint32_t btNoConnectionSince = 0;
static uint32_t btLastScreenMs = 0;
static uint32_t btLastClockMs = 0;
static uint32_t btLastMarqueeMs = 0;
static uint16_t btTitleOffset = 0;
static uint16_t btArtistOffset = 0;
static char btLastClock[8] = "";
static char btLastStatus[64] = "";
static char btLastArtistLine[128] = "";
static char btLastTitleLine[128] = "";
static char btPeerName[48] = "";
static char btTitle[96] = "";
static char btArtist[96] = "";
static char btAlbum[96] = "";

#ifndef BT_MARQUEE_UPDATE_MS
#define BT_MARQUEE_UPDATE_MS 260UL
#endif

#ifndef BT_CLOCK_UPDATE_MS
#define BT_CLOCK_UPDATE_MS 1000UL
#endif

static uint8_t toA2dpVolume(uint8_t yoradioVolume) {
  // yoRadio volume: 0..254, A2DP volume: 0..127
  uint16_t v = yoradioVolume;
  if (v > 254) v = 254;
  return (uint8_t)((v * 127UL) / 254UL);
}

static void safeCopyMeta(char *dst, size_t dstSize, const uint8_t *src) {
  if (!dst || dstSize == 0) return;
  if (!src) { dst[0] = '\0'; return; }
  size_t i = 0;
  for (; i < dstSize - 1; i++) {
    uint8_t c = src[i];
    if (c == 0) break;
    // AVRCP meta UTF-8 lehet; meghagyjuk, de vezérlőkaraktereket kiszűrjük.
    if (c < 32 && c != '\t') c = ' ';
    dst[i] = (char)c;
  }
  dst[i] = '\0';
}

static uint16_t utf8CharCount(const char *s) {
  if (!s) return 0;
  uint16_t count = 0;
  const uint8_t *p = (const uint8_t*)s;
  while (*p) {
    if ((*p & 0xC0) != 0x80) count++;
    p++;
  }
  return count;
}

static const char* utf8CharPtrAt(const char *s, uint16_t charIndex) {
  if (!s) return "";
  const char *p = s;
  uint16_t idx = 0;
  while (*p && idx < charIndex) {
    p++;
    while ((*p & 0xC0) == 0x80) p++;  // folytató byte-ok átugrása
    idx++;
  }
  return p;
}

static void appendUtf8Char(char *dst, size_t dstSize, size_t &out, const char *p) {
  if (!dst || out >= dstSize - 1 || !p || !*p) return;
  uint8_t first = (uint8_t)*p;
  uint8_t bytes = 1;
  if ((first & 0xE0) == 0xC0) bytes = 2;
  else if ((first & 0xF0) == 0xE0) bytes = 3;
  else if ((first & 0xF8) == 0xF0) bytes = 4;

  for (uint8_t i = 0; i < bytes && p[i] && out < dstSize - 1; i++) {
    dst[out++] = p[i];
  }
  dst[out] = '\0';
}

static void copyUtf8Chars(char *dst, size_t dstSize, const char *src, uint16_t maxChars) {
  if (!dst || dstSize == 0) return;
  dst[0] = '\0';
  if (!src) return;
  size_t out = 0;
  const char *p = src;
  for (uint16_t i = 0; i < maxChars && *p && out < dstSize - 1; i++) {
    appendUtf8Char(dst, dstSize, out, p);
    p++;
    while ((*p & 0xC0) == 0x80) p++;
  }
}

static void makeMarqueeLine(char *dst, size_t dstSize, const char *src, uint16_t visibleChars, uint16_t offset) {
  if (!dst || dstSize == 0) return;
  dst[0] = '\0';
  if (!src || !*src) return;

  uint16_t len = utf8CharCount(src);
  if (len <= visibleChars) {
    copyUtf8Chars(dst, dstSize, src, visibleChars);
    return;
  }

  // Körbefutó szöveg: eredeti szöveg + pár szóköz + újra az eredeti szöveg.
  const uint8_t gap = 6;
  uint16_t total = len + gap;
  uint16_t off = offset % total;
  size_t out = 0;

  for (uint16_t i = 0; i < visibleChars && out < dstSize - 1; i++) {
    uint16_t pos = (off + i) % total;
    if (pos >= len) {
      dst[out++] = ' ';
      dst[out] = '\0';
    } else {
      appendUtf8Char(dst, dstSize, out, utf8CharPtrAt(src, pos));
    }
  }
  dst[out] = '\0';
}

static void btDrawCenteredText(uint16_t y, const char *txt, uint8_t textSize, uint16_t color, uint16_t bg) {
#if DSP_MODEL!=DSP_DUMMY && !defined(DSP_LCD)
  if (!btDisplayReady) return;
  uint16_t w = strlen(txt ? txt : "") * 6 * textSize;
  int16_t x = ((int16_t)dsp.width() - (int16_t)w) / 2;
  if (x < 0) x = 0;
  dsp.setTextSize(textSize);
  dsp.setTextColor(color, bg);
  dsp.setCursor(x, y);
  dsp.print(txt ? txt : "");
#endif
}

static void btBuildClock(char *out, size_t outSize) {
  if (!out || outSize == 0) return;
  time_t now = time(nullptr);
  struct tm tmNow;
  if (now > 1600000000 && localtime_r(&now, &tmNow)) {
    snprintf(out, outSize, "%02d:%02d", tmNow.tm_hour, tmNow.tm_min);
  } else {
    strlcpy(out, "--:--", outSize);
  }
}

static void btDrawHeader() {
#if DSP_MODEL!=DSP_DUMMY && !defined(DSP_LCD)
  if (!btDisplayReady) return;
  dsp.fillRect(0, 0, dsp.width(), 34, 0x001F); // kék fejléc
  dsp.setTextSize(2);
  dsp.setTextColor(0xFFFF, 0x001F);
  dsp.setCursor(12, 9);
  dsp.print("Bluetooth speaker");

  dsp.setTextColor(0xC618, 0x001F);
  dsp.setCursor(dsp.width() - 170, 9);
  dsp.print("YoRadio-BT");
#endif
}

static void padToChars(char *s, size_t size, uint16_t chars) {
  if (!s || size == 0) return;
  uint16_t n = utf8CharCount(s);
  size_t len = strlen(s);
  while (n < chars && len < size - 1) {
    s[len++] = ' ';
    s[len] = '\0';
    n++;
  }
}

static void btDrawStatus(bool force = false) {
#if DSP_MODEL!=DSP_DUMMY && !defined(DSP_LCD)
  if (!btDisplayReady) return;

  char status[64];
  if (btConnected) {
    strlcpy(status, btAudioStarted ? "Csatlakozva / lejátszás" : "Csatlakozva", sizeof(status));
  } else {
    uint32_t remain = 0;
    uint32_t elapsed = btNoConnectionSince ? (millis() - btNoConnectionSince) : 0;
    if (elapsed < BT_NO_CONNECTION_RETURN_MS) remain = (BT_NO_CONNECTION_RETURN_MS - elapsed) / 1000UL;
    snprintf(status, sizeof(status), "Várakozás - %lus", (unsigned long)remain);
  }

  // Fix hosszú sorral, háttérszínnel írunk rá az előzőre. Így nem kell nagy fekete téglalapot villogtatni.
  padToChars(status, sizeof(status), 34);
  if (!force && strcmp(status, btLastStatus) == 0) return;
  strlcpy(btLastStatus, status, sizeof(btLastStatus));

  dsp.setTextSize(2);
  dsp.setTextColor(btConnected ? 0x07E0 : 0xFFE0, 0x0000);
  dsp.setCursor(12, 40);
  dsp.print(utf8Rus(status, false));
#endif
}

static void btDrawClock(bool force = false) {
#if DSP_MODEL!=DSP_DUMMY && !defined(DSP_LCD)
  if (!btDisplayReady) return;
  char clockNow[8];
  btBuildClock(clockNow, sizeof(clockNow));
  if (!force && strcmp(clockNow, btLastClock) == 0) return;
  strlcpy(btLastClock, clockNow, sizeof(btLastClock));
  dsp.fillRect(0, 66, dsp.width(), 82, 0x0000);
  btDrawCenteredText(75, clockNow, 8, 0xFFFF, 0x0000);
#endif
}

static void btDrawStaticBtTexts() {
#if DSP_MODEL!=DSP_DUMMY && !defined(DSP_LCD)
  if (!btDisplayReady) return;

  dsp.setTextSize(1);
  dsp.setTextColor(0x7BEF, 0x0000);
  dsp.setCursor(14, 160);
  dsp.print(utf8Rus("Előadó", false));
  dsp.setCursor(14, 234);
  dsp.print(utf8Rus("Számcím", false));

  dsp.setTextColor(0x7BEF, 0x0000);
  dsp.setCursor(14, dsp.height() - 14);
  dsp.print(utf8Rus("Dupla katt: vissza a webrádióhoz", false));
#endif
}

static void btDrawMarqueeField(uint16_t textY, const char *value, uint16_t color, uint16_t &offset, char *lastLine, size_t lastLineSize, bool force) {
#if DSP_MODEL!=DSP_DUMMY && !defined(DSP_LCD)
  if (!btDisplayReady) return;

  char line[128];
  const uint16_t visibleChars = 37; // 480 px, textSize 2 mellett kb. ennyi fér ki
  makeMarqueeLine(line, sizeof(line), value ? value : "", visibleChars, offset);

  if (utf8CharCount(value ? value : "") > visibleChars) offset++;
  else offset = 0;

  // Padding + háttérszín: karakterenként felülírja az előző szöveget, ezért nincs nagy terület-törlés/villogás.
  padToChars(line, sizeof(line), visibleChars);
  if (!force && lastLine && strcmp(line, lastLine) == 0) return;
  if (lastLine) strlcpy(lastLine, line, lastLineSize);

  dsp.setTextSize(2);
  dsp.setTextColor(color, 0x0000);
  dsp.setCursor(14, textY);
  dsp.print(utf8Rus(line, false));
#endif
}

static void btDrawMarquees(bool force = false) {
#if DSP_MODEL!=DSP_DUMMY && !defined(DSP_LCD)
  if (!btDisplayReady) return;
  const char *artist = strlen(btArtist) ? btArtist : (btConnected ? "Ismeretlen előadó" : "Nincs kapcsolat");
  const char *title  = strlen(btTitle)  ? btTitle  : (btConnected ? "Nincs cím metaadat" : "Várakozás telefonra");

  btDrawMarqueeField(180, artist, 0xC618, btArtistOffset, btLastArtistLine, sizeof(btLastArtistLine), force);
  btDrawMarqueeField(254, title, 0xFFFF, btTitleOffset, btLastTitleLine, sizeof(btLastTitleLine), force);
#endif
}

static void btScreenDraw(bool full = false) {
#if DSP_MODEL!=DSP_DUMMY && !defined(DSP_LCD)
  if (!btDisplayReady) return;

  if (full) {
    dsp.fillScreen(0x0000);
    btDrawHeader();
    btLastClock[0] = '\0';
    btLastStatus[0] = '\0';
    btLastArtistLine[0] = '\0';
    btLastTitleLine[0] = '\0';
    btTitleOffset = 0;
    btArtistOffset = 0;
    btDrawStaticBtTexts();
  }

  btDrawStatus(true);
  btDrawClock(true);
  btDrawMarquees(true);
#endif
}

static void btScreenBegin() {
#if DSP_MODEL!=DSP_DUMMY && !defined(DSP_LCD)
  if (btDisplayReady) return;
  Serial.printf("##[BT]#\tBT TFT minimal init, free heap=%lu\n", (unsigned long)ESP.getFreeHeap());
  dsp.setSpiKludge(false);
  dsp.init();
  dsp.cp437(true);
  dsp.setTextWrap(false);
  dsp.setTextSize(1);
  dsp.setRotation(1);
  dsp.invertDisplay(false);
  btDisplayReady = true;
  btScreenDraw(true);
  Serial.printf("##[BT]#\tBT TFT clock/marquee ready, free heap=%lu\n", (unsigned long)ESP.getFreeHeap());
#endif
}

static void btScreenLoop() {
#if DSP_MODEL!=DSP_DUMMY && !defined(DSP_LCD)
  if (!btDisplayReady) return;
  uint32_t now = millis();

  if (btScreenDirty) {
    btScreenDirty = false;
    btLastScreenMs = now;
    btLastClockMs = 0;
    btLastMarqueeMs = 0;
    btScreenDraw(true);
    return;
  }

  if (now - btLastScreenMs > 1000) {
    btLastScreenMs = now;
    btDrawStatus();
  }

  if (now - btLastClockMs > BT_CLOCK_UPDATE_MS) {
    btLastClockMs = now;
    btDrawClock(false);
  }

  if (now - btLastMarqueeMs > BT_MARQUEE_UPDATE_MS) {
    btLastMarqueeMs = now;
    btDrawMarquees(false);
  }
#endif
}

static void bt_metadata_callback(uint8_t id, const uint8_t *text) {
  switch (id) {
    case ESP_AVRC_MD_ATTR_TITLE:
      safeCopyMeta(btTitle, sizeof(btTitle), text);
      break;
    case ESP_AVRC_MD_ATTR_ARTIST:
      safeCopyMeta(btArtist, sizeof(btArtist), text);
      break;
    case ESP_AVRC_MD_ATTR_ALBUM:
      safeCopyMeta(btAlbum, sizeof(btAlbum), text);
      break;
    default:
      return;
  }
  Serial.printf("##[BT]#\tMeta id=%u: %s\n", id, text ? (const char*)text : "");
  btTitleOffset = 0;
  btArtistOffset = 0;
  btLastArtistLine[0] = '\0';
  btLastTitleLine[0] = '\0';
  // Nem teljes képernyőt rajzolunk újra, csak a szövegsorokat, hogy ne villogjon.
}

static void bt_audio_state_changed(esp_a2d_audio_state_t state, void *ptr) {
  (void)ptr;
  btAudioStarted = (state == ESP_A2D_AUDIO_STATE_STARTED);
  Serial.printf("##[BT]#\tAudio state=%d\n", (int)state);
  btLastStatus[0] = '\0';
}

static void bt_connection_state_changed(esp_a2d_connection_state_t state, void *ptr) {
  (void)ptr;
  // A callback mar az a2dp_sink.start() kozben is johet, ezert itt nem
  // vizsgaljuk az _active flaget. BT-only modban a config/display queue nem kell.

  switch (state) {
    case ESP_A2D_CONNECTION_STATE_CONNECTED: {
      btConnected = true;
      btNoConnectionSince = 0;
      const char *peer = a2dp_sink.get_peer_name();
      if (peer && strlen(peer) > 0) strlcpy(btPeerName, peer, sizeof(btPeerName));
      else strlcpy(btPeerName, "Telefon", sizeof(btPeerName));
      Serial.printf("##[BT]#\tConnected: %s\n", btPeerName);
      break;
    }
    case ESP_A2D_CONNECTION_STATE_DISCONNECTED:
      btConnected = false;
      btAudioStarted = false;
      btNoConnectionSince = millis();
      btPeerName[0] = '\0';
      btTitle[0] = '\0';
      btArtist[0] = '\0';
      btAlbum[0] = '\0';
      Serial.println("##[BT]#\tWaiting / disconnected");
      break;
    case ESP_A2D_CONNECTION_STATE_CONNECTING:
      Serial.println("##[BT]#\tConnecting");
      break;
    case ESP_A2D_CONNECTION_STATE_DISCONNECTING:
      Serial.println("##[BT]#\tDisconnecting");
      break;
    default:
      Serial.println("##[BT]#\tState changed");
      break;
  }

  btLastStatus[0] = '\0';
  btLastArtistLine[0] = '\0';
  btLastTitleLine[0] = '\0';
  btTitleOffset = 0;
  btArtistOffset = 0;

  if (!btBootMode()) {
    switch (state) {
      case ESP_A2D_CONNECTION_STATE_CONNECTED:
        strlcpy(config.tmpBuf, "BT connected", sizeof(config.tmpBuf));
        break;
      case ESP_A2D_CONNECTION_STATE_DISCONNECTED:
        strlcpy(config.tmpBuf, "BT waiting", sizeof(config.tmpBuf));
        break;
      case ESP_A2D_CONNECTION_STATE_CONNECTING:
        strlcpy(config.tmpBuf, "BT connecting", sizeof(config.tmpBuf));
        break;
      case ESP_A2D_CONNECTION_STATE_DISCONNECTING:
        strlcpy(config.tmpBuf, "BT disconnect", sizeof(config.tmpBuf));
        break;
      default:
        strlcpy(config.tmpBuf, "Bluetooth", sizeof(config.tmpBuf));
        break;
    }
    config.setTitle(config.tmpBuf);
    display.putRequest(NEWTITLE);
  }
}

static bool start_a2dp_stack_legacy() {
  Serial.printf("##[BT]#\tLEGACY config begin, free heap=%lu\n", (unsigned long)ESP.getFreeHeap());

  i2s_pin_config_t pin_config = {};
  pin_config.mck_io_num = I2S_PIN_NO_CHANGE;
  pin_config.bck_io_num = I2S_BCLK;
  pin_config.ws_io_num = I2S_LRC;
  pin_config.data_out_num = I2S_DOUT;
  pin_config.data_in_num = I2S_PIN_NO_CHANGE;

  i2s_config_t i2s_config = {};
  i2s_config.mode = (i2s_mode_t)(I2S_MODE_MASTER | I2S_MODE_TX);
  i2s_config.sample_rate = 44100; // A2DP később frissítheti
  i2s_config.bits_per_sample = I2S_BITS_PER_SAMPLE_16BIT;
  i2s_config.channel_format = I2S_CHANNEL_FMT_RIGHT_LEFT;
#if ESP_ARDUINO_VERSION_MAJOR >= 2
  i2s_config.communication_format = (i2s_comm_format_t)I2S_COMM_FORMAT_STAND_I2S;
#else
  i2s_config.communication_format = (i2s_comm_format_t)(I2S_COMM_FORMAT_I2S | I2S_COMM_FORMAT_I2S_MSB);
#endif
  i2s_config.intr_alloc_flags = ESP_INTR_FLAG_LEVEL1;
  i2s_config.dma_buf_count = 8;
  i2s_config.dma_buf_len = 64;
  i2s_config.use_apll = false;
  i2s_config.tx_desc_auto_clear = true;
  i2s_config.fixed_mclk = 0;

  Serial.printf("##[BT]#\tLEGACY pins DATA=%d BCLK=%d LRCK=%d\n", I2S_DOUT, I2S_BCLK, I2S_LRC);
  a2dp_sink.set_pin_config(pin_config);
  Serial.println("##[BT]#\tset_pin_config OK");
  a2dp_sink.set_i2s_config(i2s_config);
  Serial.println("##[BT]#\tset_i2s_config OK");
  a2dp_sink.set_auto_reconnect(false);
  a2dp_sink.set_on_connection_state_changed(bt_connection_state_changed);
  a2dp_sink.set_on_audio_state_changed(bt_audio_state_changed);
  a2dp_sink.set_avrc_metadata_attribute_mask(ESP_AVRC_MD_ATTR_TITLE | ESP_AVRC_MD_ATTR_ARTIST | ESP_AVRC_MD_ATTR_ALBUM);
  a2dp_sink.set_avrc_metadata_callback(bt_metadata_callback);
  // BT-only módban config nincs inicializálva, ezért ott fix közép hangerő.
  a2dp_sink.set_volume(btBootMode() ? 90 : toA2dpVolume(config.store.volume));

  Serial.printf("##[BT]#\tA2DP start LEGACY, free heap=%lu\n", (unsigned long)ESP.getFreeHeap());
  a2dp_sink.start(BT_SPEAKER_NAME);
  Serial.printf("##[BT]#\tA2DP start returned, free heap=%lu\n", (unsigned long)ESP.getFreeHeap());
  return true;
}

void BtSpeaker::begin() {
  // A2DP-et nem indítjuk setup alatt.
}

bool BtSpeaker::start() {
  if (_active) return true;

  Serial.printf("##[BT]#\tStarting Bluetooth speaker mode, free heap=%lu\n", (unsigned long)ESP.getFreeHeap());

  player.resetQueue();
  player.sendCommand({PR_STOP, 0});
  for (uint8_t i = 0; i < 30; i++) {
    player.loop();
    delay(10);
  }
  player.stopSong();
  delay(150);

  display.putRequest(NEWMODE, PLAYER);
  if (!btBootMode()) {
    strlcpy(config.tmpBuf, "BT waiting", sizeof(config.tmpBuf));
    config.setTitle(config.tmpBuf);
    display.putRequest(NEWTITLE);
    display.putRequest(DBITRATE);
  }

  btConnected = false;
  btAudioStarted = false;
  btNoConnectionSince = millis();
  btTitle[0] = '\0';
  btArtist[0] = '\0';
  btAlbum[0] = '\0';
  btScreenDirty = true;

  if (!start_a2dp_stack_legacy()) return false;
  _started = true;
  _active = true;
  _lastInfo = millis();

  Serial.printf("##[BT]#\tBT speaker active as %s, free heap=%lu\n", BT_SPEAKER_NAME, (unsigned long)ESP.getFreeHeap());
  return true;
}

bool BtSpeaker::startOnly() {
  if (_active) return true;
  Serial.printf("##[BT]#\tStarting BT-only speaker mode, free heap=%lu\n", (unsigned long)ESP.getFreeHeap());

  btConnected = false;
  btAudioStarted = false;
  btNoConnectionSince = millis();
  btPeerName[0] = '\0';
  btTitle[0] = '\0';
  btArtist[0] = '\0';
  btAlbum[0] = '\0';
  btScreenDirty = true;

  btScreenBegin();

  if (!start_a2dp_stack_legacy()) return false;
  _started = true;
  _active = true;
  _lastInfo = millis();

  btScreenDirty = true;
  Serial.printf("##[BT]#\tBT-only active as %s, free heap=%lu\n", BT_SPEAKER_NAME, (unsigned long)ESP.getFreeHeap());
  return true;
}

bool BtSpeaker::stop(bool resumeRadio) {
  if (!_active) return true;
  Serial.printf("##[BT]#\tStopping Bluetooth speaker mode, free heap=%lu\n", (unsigned long)ESP.getFreeHeap());

  a2dp_sink.disconnect();
  delay(150);
  a2dp_sink.end(false);
  delay(250);

  _active = false;
  _started = false;

#if I2S_DOUT != 255 && !I2S_INTERNAL
  player.setPinout(I2S_BCLK, I2S_LRC, I2S_DOUT);
#endif
  player.setVol(config.store.volume);
  strlcpy(config.tmpBuf, "Radio mode", sizeof(config.tmpBuf));
  config.setTitle(config.tmpBuf);
  display.putRequest(NEWTITLE);
  display.putRequest(NEWMODE, PLAYER);

  if (resumeRadio && network.status == CONNECTED) {
    player.sendCommand({PR_PLAY, config.lastStation()});
  }

  Serial.printf("##[BT]#\tRadio mode restored, free heap=%lu\n", (unsigned long)ESP.getFreeHeap());
  return true;
}

bool BtSpeaker::toggle() {
  if (_active) return stop(true);
  return start();
}

void BtSpeaker::loop() {
  if (!_active) return;

  if (btBootMode()) {
    btScreenLoop();

    if (!btConnected && btNoConnectionSince > 0 && millis() - btNoConnectionSince > BT_NO_CONNECTION_RETURN_MS) {
      Serial.println("##[BT]#\tNo connection for 120s: restart to radio mode");
      restartToRadioMode();
      return;
    }

    if (millis() - _lastInfo > 5000) {
      _lastInfo = millis();
      Serial.printf("##[BT]#\t%s, free heap=%lu\n", a2dp_sink.is_connected()?"connected":"waiting", (unsigned long)ESP.getFreeHeap());
    }
    return;
  }

  if (millis() - _lastInfo > 3000) {
    _lastInfo = millis();
    if (a2dp_sink.is_connected()) {
      const char *peer = a2dp_sink.get_peer_name();
      if (peer && strlen(peer) > 0) snprintf(config.tmpBuf, sizeof(config.tmpBuf), "BT: %.24s", peer);
      else strlcpy(config.tmpBuf, "BT connected", sizeof(config.tmpBuf));
    } else {
      strlcpy(config.tmpBuf, "BT waiting", sizeof(config.tmpBuf));
    }
    config.setTitle(config.tmpBuf);
    display.putRequest(NEWTITLE);
  }
}

void BtSpeaker::setVolume(uint8_t yoradioVolume) {
  if (!_active) return;
  a2dp_sink.set_volume(toA2dpVolume(yoradioVolume));
}

const char* BtSpeaker::name() const {
  return BT_SPEAKER_NAME;
}

#else

BtSpeaker btSpeaker;
void BtSpeaker::begin() {}
bool BtSpeaker::start() { return false; }
bool BtSpeaker::startOnly() { return false; }
bool BtSpeaker::stop(bool resumeRadio) { (void)resumeRadio; return false; }
bool BtSpeaker::toggle() { return false; }
void BtSpeaker::loop() {}
void BtSpeaker::setVolume(uint8_t yoradioVolume) { (void)yoradioVolume; }
const char* BtSpeaker::name() const { return "BT disabled"; }

#endif
