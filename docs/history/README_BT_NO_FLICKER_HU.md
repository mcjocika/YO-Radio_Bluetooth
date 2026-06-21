# BT kijelző villogás-csökkentett verzió

Ez a verzió a `BT_CLOCK_SCROLL` működő változatra épül.

## Mi változott?

BT-only módban a kijelző már nem töröl nagy fekete téglalapokat minden futószöveg-frissítésnél.

Korábbi működés:

- előadó mező teljes törlése
- számcím mező teljes törlése
- státusz sor teljes törlése
- majd újrarajzolás

Új működés:

- a fix feliratok csak egyszer rajzolódnak ki
- a státusz sor csak akkor frissül, ha változik
- az előadó és számcím sor fix hosszú, háttérszínnel felülírt szövegként frissül
- teljes képernyőrajzolás csak induláskor vagy teljes módváltáskor történik

## Feltöltés

Csak firmware kell:

```bash
pio run -t clean
pio run -t upload
```

`uploadfs` nem kell, mert a fájlrendszer nem változott.

## Scroll sebesség

A `myoptions.h` fájlban állítható:

```cpp
#define BT_MARQUEE_UPDATE_MS 260UL
```

Ha még mindig zavaró:

```cpp
#define BT_MARQUEE_UPDATE_MS 350UL
```

Ha gyorsabb kell:

```cpp
#define BT_MARQUEE_UPDATE_MS 180UL
```
