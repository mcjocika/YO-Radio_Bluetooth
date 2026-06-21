# yoRadio ESP32 Bluetooth Speaker build

PlatformIO projekt klasszikus 38 pines ESP32 panelhez, PCM5102/PCM5100 I2S DAC-hoz, 480×320 SPI TFT kijelzőhöz és nyomógombos rotary encoderhez.

Ez a projekt a yoRadio alapjára épül, de tartalmazza a jelenlegi, nálunk működő módosításokat:

- webrádió mód PCM5102/PCM5100 DAC-kal
- Bluetooth A2DP speaker mód ugyanarra az I2S DAC-ra
- dupla kattintás az encoder gombján: rádió mód ↔ Bluetooth mód
- BT módban nagy óra, előadó és számcím kijelzés
- hosszú előadó/számcím scrollozása
- BT kijelző villogáscsökkentett frissítéssel
- 2 perc kapcsolat nélkül automatikus visszatérés webrádió módba
- SD kártya nélkül
- OLED/U8g2 nélkül
- saját `www` mappa a webes kezelőfelülethez
- settings-safe webserver mód: beállításoknál a rádió leállhat, hogy ne fogyjon el a RAM
- magyar ékezetes kijelzőfont javítás az Adafruit GFX font felülírásával

## Hardver

| Eszköz | ESP32 GPIO |
|---|---:|
| TFT SCK / CLK | GPIO18 |
| TFT MOSI / DIN | GPIO23 |
| TFT MISO / SDO | GPIO19, ha van |
| TFT CS | GPIO5 |
| TFT DC / RS | GPIO16 |
| TFT RST | GPIO17 |
| PCM5102 DIN / DATA | GPIO27 |
| PCM5102 BCK / BCLK | GPIO26 |
| PCM5102 LCK / LRCK / WS | GPIO25 |
| Encoder CLK / A | GPIO32 |
| Encoder DT / B | GPIO33 |
| Encoder SW | GPIO21 |

PCM5102 modulnál, ha van `XMT` vagy `MUTE` láb, húzd fel 3V3-ra.

## PlatformIO használat

VS Code-ban nyisd meg ezt a mappát, majd futtasd:

```bash
pio run -t clean
pio run -t upload
pio run -t uploadfs
```

Ha csak firmware-t módosítottál és a `data` mappa nem változott:

```bash
pio run -t upload
```

Ha teljesen tiszta feltöltés kell:

```bash
pio run -t erase
pio run -t upload
pio run -t uploadfs
```

Az `erase` törli a Wi-Fi beállítást is.

## Első indítás

Ha nincs Wi-Fi beállítva, a yoRadio AP módba áll. Csatlakozz hozzá, majd böngészőből konfiguráld.

A soros monitor:

```bash
pio device monitor -b 115200
```

## Bluetooth mód

Encoder gomb dupla kattintás:

```text
Radio mód -> BT speaker mód
BT speaker mód -> Radio mód
```

Bluetooth eszköznév:

```text
YoRadio-BT
```

BT módban nincs Wi-Fi/webserver/radio dekóder, csak Bluetooth + I2S DAC + egyszerű BT kijelző. Ez szándékos, mert a sima ESP32 panelen nincs PSRAM.

## Magyar ékezetek

A projekt tartalmazza:

```text
fonts/glcdfont_HU.c
tools/patch_gfx_hu_font.py
```

A PlatformIO build előtt a script bemásolja a magyarosított fontot az Adafruit GFX Library `glcdfont.c` fájlja helyére:

```text
.pio/libdeps/esp32dev/Adafruit GFX Library/glcdfont.c
```

Ha az első buildnél még ezt látod:

```text
[HU FONT] Adafruit GFX Library not found yet
```

futtasd ugyanazt még egyszer:

```bash
pio run -t clean
pio run -t upload
```

## Fontos korlát

Ez a célpanel ESP32-D0WDQ6 / WROOM jellegű, PSRAM nélkül. Stabil cél:

- MP3 128–192 kbps
- AAC csak óvatosan
- magas bitrátás AAC / FLAC / HLS nem ajánlott
- beállítások oldalnál a rádió leállhat RAM-védelem miatt

## GitHub feltöltés

Új GitHub repository létrehozása után:

```bash
git init
git add .
git commit -m "Initial yoRadio ESP32 BT speaker build"
git branch -M main
git remote add origin https://github.com/FELHASZNALONEV/REPO-NEV.git
git push -u origin main
```

## Eredet

Alap: yoRadio projekt. Ez a repository egy konkrét ESP32 + PCM5102 + TFT + Bluetooth speaker buildhez igazított változat.
