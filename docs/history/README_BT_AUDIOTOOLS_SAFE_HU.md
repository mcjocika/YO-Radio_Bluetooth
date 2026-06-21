# BT AudioTools safe javítás

Ez a build a BT-only módban nem a régi ESP32-A2DP legacy I2S inicializálást használja, hanem az újabb AudioTools `I2SStream` kimenetet.

A korábbi log szerint a rendszer 172 kB heap mellett omlott össze, ezért nem sima memóriahiányról volt szó, hanem A2DP/I2S inicializálási hibáról.

## Feltöltés

```bash
pio run -t clean
pio run -t upload
```

A fájlrendszer feltöltése ehhez nem kell.

## Használat

Rádió módban dupla katt az encoder gombon -> újraindul BT-only módba.
Telefonon Bluetooth név: `YoRadio-BT`.

BT-only módban dupla katt -> vissza rádió módba.
