# BT LEGACY MINIMAL javítás

Ez a verzió azért készült, mert az AudioTools-os Bluetooth build a következőnél dőlt el:

```text
##[BT]# Starting BT-only speaker mode, free heap=173332
Guru Meditation Error: Core 1 panic'ed (LoadProhibited)
```

A hiba nem memóriahiány, mert a BT-only indulásnál kb. 173 kB heap szabad volt. Ezért ebben a verzióban:

- nincs `arduino-audio-tools` függőség,
- nincs `I2SStream`,
- nincs OLED/U8g2,
- az ESP32-A2DP könyvtár `v.1.8.2` tagre van rögzítve,
- a Bluetooth a klasszikus / legacy I2S API-val indul,
- BT módban nincs Wi-Fi, AP, webserver, TFT init, VU vagy rádió dekóder.

## Feltöltés

Fontos: töröld a projekt `.pio` mappáját, hogy ne a korábbi, legfrissebb ESP32-A2DP / AudioTools maradjon a cache-ben.

Windows CMD:

```bat
rmdir /s /q .pio
```

Utána:

```bash
pio run -t upload
```

Fájlrendszert most nem kell feltölteni.

## Kezelés

Rádió módban:

```text
dupla katt encoder gombon -> újraindítás BT-only módba
```

Telefonon keresd:

```text
YoRadio-BT
```

BT módban:

```text
dupla katt encoder gombon -> vissza rádió módba
```

## Várt log

BT módba lépéskor ilyesmit kell látni:

```text
##[BOOT]#  BT-only MINIMAL mode requested (one-shot)
##[BT]#    Starting BT-only speaker mode, free heap=...
##[BT]#    LEGACY config begin, free heap=...
##[BT]#    LEGACY pins DATA=27 BCLK=26 LRCK=25
##[BT]#    set_pin_config OK
##[BT]#    set_i2s_config OK
##[BT]#    A2DP start LEGACY, free heap=...
##[BT]#    A2DP start returned, free heap=...
##[BT]#    BT-only active as YoRadio-BT
```

Ha újra Guru Meditation jön, akkor a fenti logból derül ki, melyik pontnál omlik össze.
