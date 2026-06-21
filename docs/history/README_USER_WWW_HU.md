# yoRadio ESP32 BT - felhasználói www csomaggal

Ez a csomag a korábbi Bluetooth + kijelző + webserver stabil firmware-re épül,
de a `data/www` mappa tartalma a most feltöltött `www.zip` fájlra lett cserélve.

## Feltöltés

Mivel a webes fájlok változtak, a fájlrendszert is fel kell tölteni:

```bash
pio run -t clean
pio run -t upload
pio run -t uploadfs
```

Ha a böngésző régi oldalt tart cache-ben:

- Ctrl+F5
- vagy inkognitó / privát ablak

## Megjegyzés

A Bluetooth mód és a BT kijelző működése nem lett visszabontva. Csak a `data/www` tartalma cserélődött.
