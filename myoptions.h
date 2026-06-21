#ifndef myoptions_h
#define myoptions_h

/*
  ESP32 38-pin + PCM5102/PCM5100 + 480x320 SPI TFT + rotary encoder
  Első stabil web-rádió build PlatformIO-hoz.

  Ha a kijelző mégsem ILI9488, próbáld ezt a sort:
  #define DSP_MODEL DSP_ILI9486
  vagy:
  #define DSP_MODEL DSP_ST7796
*/

#define L10N_LANGUAGE EN

// --- TFT: 480x320 SPI ---
#define DSP_MODEL       DSP_ILI9488
#define TFT_CS          5
#define TFT_DC          16
#define TFT_RST         17      // ha a TFT RST az ESP32 EN-re van kötve, állítsd -1-re
#define DSP_HSPI        false   // VSPI: SCK=18, MOSI=23, MISO=19
#define USE_FBUFFER     false   // klasszikus ESP32-n 480x320 mellett kell a memória miatt

// --- LOW RAM: klasszikus ESP32 + 480x320 TFT mellett ezek sok RAM-ot/spi időt spórolnak ---
// VU meter marad, de ritkított frissítéssel
// Heap/audio buffer bar marad
#define HIDE_WEATHER   // időjárást továbbra is kikapcsoljuk RAM-spórolás miatt
#define FULL_SCR_CLOCK  false

// --- VU / radio info ---
// Nincs firmware-szintű tiltás vagy lassítás.
// A VU és az audioinfo a webes beállítás szerint működik, eredeti yoRadio sebességgel.

// --- I2S DAC: PCM5102 / PCM5100 ---
#define I2S_DOUT        27      // DAC DIN / DATA
#define I2S_BCLK        26      // DAC BCK / BCLK
#define I2S_LRC         25      // DAC LCK / LRCK / WS
#define I2S_INTERNAL    false
#define VS1053_CS       255     // nincs VS1053 modul

// --- Rotary encoder, nyomógombbal ---
#define ENC_BTNL        32      // encoder CLK / A
#define ENC_BTNR        33      // encoder DT / B
#define ENC_BTNB        21      // encoder SW
#define ENC_INTERNALPULLUP true
#define ENC_HALFQUARD   false

// --- Nincs touch, nincs SD ebben az első buildben ---
#define TS_MODEL        TS_MODEL_UNDEFINED
#define TS_CS           255
#define SDC_CS          255

// --- Egyéb ---
#define LED_BUILTIN     2
#define BRIGHTNESS_PIN  255
#define MUTE_PIN        255

// --- Bluetooth speaker próba mód ---
// Dupla katt az encoder gombon: Radio <-> BT-only speaker mód, biztonságos újraindítással
// Web parancsok: http://RADIO_IP/?bt=1  és  http://RADIO_IP/?bt=0
#define USE_BT_SPEAKER  true
#define BT_SPEAKER_NAME "YoRadio-BT"
#define BT_NO_CONNECTION_RETURN_MS 120000UL  // 2 perc kapcsolat nelkul -> vissza webradio modba

// --- BT kijelző ---
#define BT_MARQUEE_UPDATE_MS 260UL   // futószöveg sebessége
#define BT_CLOCK_UPDATE_MS   1000UL  // nagy óra frissítése

#endif
