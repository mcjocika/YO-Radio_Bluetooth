# BT kijelző + automatikus visszatérés javítás

Ez a verzió a működő `BT_LEGACY_MINIMAL` buildre épül.

## Újdonságok

- BT-only módban már nem marad a kijelzőn a korábbi rádiónév.
- BT-only módban egy egyszerű, külön TFT képernyő indul:
  - Bluetooth mód
  - kapcsolat állapota
  - csatlakozott eszköz neve
  - aktuális cím / előadó, ha a telefon elküldi AVRCP metaadatként
- Ha BT módban 2 percig nincs kapcsolat, automatikusan újraindul normál webrádió módba.
- Dupla katt BT módban továbbra is azonnal visszaindítja a rádió módot.

## Fontos

Az aktuális zeneszám kiírása a telefon/app AVRCP metaadat-küldésétől függ. Spotify, YouTube Music, VLC stb. általában küld címet/előadót, de nem minden app és nem minden telefon adja át.

## Feltöltés

Csak firmware feltöltés kell:

```bash
pio run -t clean
pio run -t upload
```

A fájlrendszert nem kell újratölteni.

## Timeout módosítása

`myoptions.h`:

```cpp
#define BT_NO_CONNECTION_RETURN_MS 120000UL
```

120000 ms = 2 perc.
