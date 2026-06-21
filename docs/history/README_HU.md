# FONTOS: eredeti yoRadio webfelület

Ebben a csomagban a `data/www` mappa az eredeti yoRadio HTML/CSS/JS fájlokra van visszaállítva. YanO/YoAno webfelület nincs használatban. A weboldal javításához `pio run -t uploadfs` is kell.

# yoRadio ESP32 38-pin + PCM5102 + 480x320 SPI TFT + encoder

Ez az első, stabilnak szánt PlatformIO build:

- alap: yoRadio motor
- aktív webfelület: yoRadio-kompatibilis, YanO-stílusú HTML/CSS
- DAC: PCM5102 / PCM5100 I2S
- kijelző: 480x320 SPI, első próbára ILI9488 driverrel
- touch: nincs
- SD: nincs
- Bluetooth: ebben az első ZIP-ben még nincs bekapcsolva; ezt a működő webrádió után érdemes hozzáadni

## Bekötés

### ESP32 ↔ TFT SPI 480x320

| TFT felirat | ESP32 GPIO | Megjegyzés |
|---|---:|---|
| VCC / 5V | 5V vagy 3V3 | A modulod felirata szerint. Ha 5V-os TFT modul, VCC mehet 5V-ra, de a logikai jelek 3.3V-osak. |
| GND | GND | Közös föld kötelező. |
| SCK / CLK | GPIO18 | VSPI SCK |
| MOSI / DIN / SDI | GPIO23 | VSPI MOSI |
| MISO / SDO | GPIO19 | Csak ha van ilyen láb, különben maradhat üresen. |
| CS | GPIO5 | TFT chip select |
| DC / RS / A0 | GPIO16 | TFT data/command |
| RST / RESET | GPIO17 | Ha inkább az ESP32 EN-re kötöd, a `myoptions.h`-ban `TFT_RST -1` legyen. |
| LED / BL | 3V3 vagy 5V | A kijelző modulod szerint. Ne GPIO-ról hajtsd közvetlenül, ha erős a háttérvilágítás. |

### ESP32 ↔ PCM5102 / PCM5100 DAC

| DAC felirat | ESP32 GPIO | Megjegyzés |
|---|---:|---|
| VIN / VCC | 3V3 | Ha a modulod 5V-ot kér, VCC mehet 5V-ra, de első próbára 3V3 a biztonságosabb. |
| GND | GND | Közös föld. |
| DIN / DATA | GPIO27 | I2S adat |
| BCK / BCLK | GPIO26 | I2S bit clock |
| LCK / LRCK / WS | GPIO25 | I2S left/right clock |
| SCK / MCLK | nincs bekötve | PCM5102 modulnál általában nem kell. |
| XMT / MUTE | 3V3 | Ha van ilyen láb, húzd magasra, különben némítva maradhat. |

### ESP32 ↔ Rotary encoder

| Encoder felirat | ESP32 GPIO | Megjegyzés |
|---|---:|---|
| CLK / A | GPIO32 | belső felhúzás bekapcsolva |
| DT / B | GPIO33 | belső felhúzás bekapcsolva |
| SW | GPIO21 | nyomógomb, belső felhúzás bekapcsolva |
| + | nincs | A legtöbb mechanikus encoderhez nem kell + táp. |
| GND | GND | Közös föld. |

## Feltöltés PlatformIO-ban

1. Nyisd meg ezt a mappát VS Code + PlatformIO-val.
2. Először töltsd fel a fájlrendszert:
   ```bash
   pio run -t uploadfs
   ```
3. Utána töltsd fel a firmware-t:
   ```bash
   pio run -t upload
   ```
4. Soros monitor:
   ```bash
   pio device monitor -b 115200
   ```

Első indításkor, ha nincs Wi-Fi beállítva, az eszköz AP módba áll:

- SSID: `yoRadioAP`
- jelszó: `12345987`
- böngésző: `http://192.168.4.1/`

## Kijelző driver váltás

Ha fehér/káoszos/rossz színű képet kapsz, a `myoptions.h`-ban ezt cseréld:

```cpp
#define DSP_MODEL DSP_ILI9488
```

erre:

```cpp
#define DSP_MODEL DSP_ILI9486
```

vagy erre:

```cpp
#define DSP_MODEL DSP_ST7796
```

A bekötést ilyenkor nem kell módosítani.

## YanO HTML

Az aktív webfelület működő yoRadio-kompatibilis HTML/CSS. A teljes eredeti YanO HTML csomagot külön betettem ide:

```text
extras/yano_html_original/
```

Ezt azért nem aktiváltam egy az egyben, mert az eredeti YanO `player.html` olyan extra fájlokat és végpontokat is hív, amelyek a sima yoRadio firmware-ben nincsenek benne. A működő alap után ebből lehet tovább átvenni részeket.


## SD nélküli build javítás

Ez a verzió direkt SD kártya nélkül fordul. A PlatformIO konfigurációban `YORADIO_NO_SD=1` aktív, és az `SD`, `SD_MMC`, `FFat` könyvtárak ki vannak hagyva. Webrádióhoz és SPIFFS webfelülethez ez nem kell.


## LOW RAM stabil mód

Ebben a verzióban a túl nagy AAC puffer vissza lett véve, mert PSRAM nélküli ESP32-n a 16-os abuff már `not enough free memory` hibát okozhat. Nagy bitrátás AAC/FLAC helyett MP3 stream ajánlott. Részletek: `README_LOW_RAM_FIX_HU.md`.

## VU + heap bar verzió

Ebben a csomagban a VU meter és a heap/audio buffer bar be van kapcsolva.
A VU rajzolása ritkítva van, hogy ne terhelje túl a 480x320 SPI kijelzőt.
Részletek: `README_VU_HEAP_FIX_HU.md`.

## Bluetooth safe reboot verzió

Ebben a csomagban a Bluetooth mód biztonságos újraindítással működik:

- dupla katt encoder gombon: rádió mód -> BT-only mód
- dupla katt BT módban: BT-only mód -> rádió mód

Ez azért kell, mert a PSRAM nélküli ESP32-n a Wi-Fi + webserver + rádió dekóder + TFT mellé élőben indított Bluetooth A2DP stack gyakran újraindulást okoz.


## BT LAZY javítás

Ebben a buildben a Bluetooth/AudioTools objektumok csak BT mód indításakor jönnek létre, nem globálisan boot előtt. Ez a Core 0 LoadProhibited bootloop javítására készült.
