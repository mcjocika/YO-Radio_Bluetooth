# Magyar ékezet javítás – yoRadio ESP32 build

Ez a csomag a SETTINGS_SAFE verzióra épül, és hozzáadja a TFT magyar ékezet támogatást.

## Mit javít?

- `á Á é É í Í ó Ó ö Ö ő Ő ú Ú ü Ü ű Ű` karakterek a TFT kijelzőn
- BT képernyőn az előadó/számcím scroll is használja a kijelző karakter-konverziót
- az eredeti yoRadio ikonhelyek megmaradnak
- a webserver/settings safe javítások és a BT mód megmarad

## Feltöltés

Első alkalommal futtasd kétszer a buildet, ha ezt látod:

`[HU FONT] Adafruit GFX Library not found yet`

Parancsok:

```bash
pio run -t clean
pio run -t upload
```

Ha elsőre még nem másolta be a fontot, ismételd meg:

```bash
pio run -t clean
pio run -t upload
```

A webes fájlrendszer nem változott, ezért `uploadfs` csak akkor kell, ha előtte erase volt, vagy külön módosítottad a `data` mappát.

## Kézi fontmásolás, ha kell

```bat
copy fonts\glcdfont_HU.c ".pio\libdeps\esp32dev\Adafruit GFX Library\glcdfont.c"
pio run -t clean
pio run -t upload
```
