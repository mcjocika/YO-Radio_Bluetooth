# NO OLED build

Ebben a változatban nincs OLED támogatáshoz szükséges külső `olikraus/U8g2` PlatformIO függőség.

A te hardvered:

- ILI9488/480x320 SPI TFT
- PCM5102/PCM5100 I2S DAC
- rotary encoder
- nincs SD
- nincs OLED

A `platformio.ini` `lib_deps` része már csak a ténylegesen szükséges könyvtárakat tartalmazza:

```ini
lib_deps =
    adafruit/Adafruit GFX Library@^1.12.3
    adafruit/Adafruit BusIO@^1.17.0
    adafruit/RTClib@^2.1.4
    https://github.com/pschatzmann/ESP32-A2DP.git
    https://github.com/pschatzmann/arduino-audio-tools.git
```

Feltöltéshez elég a firmware:

```bash
pio run -t clean
pio run -t upload
```

`uploadfs` csak akkor kell, ha törölted a flasht, módosítottad a playlistet vagy a webes fájlokat.
