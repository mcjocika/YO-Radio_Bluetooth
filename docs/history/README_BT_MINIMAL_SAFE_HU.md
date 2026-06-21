# BT minimal safe javítás

Ez a verzió azért készült, mert a korábbi BT-safe build dupla kattintás után AP/restart ciklusba került.

Ebben a verzióban a Bluetooth mód teljesen minimálisan indul:

- nincs Wi-Fi
- nincs AP mód
- nincs webserver
- nincs TFT init
- nincs VU/heap rajzolás
- nincs yoRadio audio dekóder
- csak Bluetooth A2DP sink + PCM5102 I2S kimenet indul

Rádió módban minden marad: TFT, VU meter, heap/audio bar, webes felület.

## Kezelés

Rádió módban dupla katt az encoder gombon:

```text
restart -> BT-only minimal mód
```

BT módban dupla katt az encoder gombon:

```text
restart -> rádió mód
```

Bluetooth név:

```text
YoRadio-BT
```

## Feltöltés

A fájlrendszert nem kell újra feltölteni.

```bash
pio run -t clean
pio run -t upload
```

Ha a korábbi bootloop miatt nehezen tölthető, BOOT gombbal tedd feltöltő módba.

## Fontos

Ha BT módban sem jelenik meg a telefonon a `YoRadio-BT`, akkor a soros monitor első 40 sora kell, főleg ezekkel:

- Brownout
- Guru Meditation
- not enough memory
- abort
- WDT
