# yoRadio ESP32 – eredeti yoRadio webfelület visszaállítva

Ez a verzió a működő Bluetooth + BT kijelző/frissítés vonalra épül, de a webes fájlrendszerből minden YanO/YoAno módosítást kivettünk.

## Mit tartalmaz?

- működő legacy Bluetooth speaker mód
- BT kijelző nagy órával és scrollozó előadó/számcímmel
- villogáscsökkentett BT kijelzőfrissítés
- 2 perc kapcsolat nélküli BT timeout -> vissza webrádió módba
- eredeti yoRadio `data/www` fájlok
- nincs YanO HTML
- nincs OLED / U8g2
- nincs SD

## Fontos: most fájlrendszert is fel kell tölteni

Mivel a weboldal fájljai vissza lettek cserélve az eredeti yoRadio fájlokra, most mindenképpen kell:

```bash
pio run -t clean
pio run -t upload
pio run -t uploadfs
```

Ha a weboldal továbbra is furcsa vagy üres, akkor teljes törléssel érdemes tiszta állapotot csinálni:

```bash
pio run -t erase
pio run -t upload
pio run -t uploadfs
```

Az `erase` törli a Wi-Fi beállításokat is.

## Böngésző oldali tisztítás

Feltöltés után böngészőben:

- Ctrl+F5
- vagy inkognitó/privát ablak
- vagy telefonról másik böngésző

A régi YanO/webfix fájlokat a böngésző cache-ben tarthatja, ezért ez fontos.

## Ellenőrzés

A `data/www` mappa az eredeti yoRadio fájlokat tartalmazza:

- `player.html.gz`
- `script.js.gz`
- `style.css.gz`
- `theme.css`
- `options.html.gz`
- `updform.html.gz`
- `dragpl.js.gz`
- `logo.svg.gz`

