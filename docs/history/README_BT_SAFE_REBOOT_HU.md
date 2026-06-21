# Bluetooth safe reboot mód

Ez a verzió nem próbálja a Bluetooth A2DP-t élő rádiólejátszás közben ráindítani a rendszerre.
A sima, PSRAM nélküli ESP32-n ez gyakran újraindulást vagy `not enough free memory` hibát okoz.

## Kezelés

- Encoder gomb dupla kattintás rádió módban: újraindul BT-only speaker módba.
- Encoder gomb dupla kattintás BT módban: újraindul vissza rádió módba.

BT eszköznév:

```text
YoRadio-BT
```

BT-only módban a Wi-Fi, webserver és rádió dekóder nem indul el, hogy több RAM maradjon a Bluetooth Classic / A2DP stacknek.
A VU és heap/audio bar rádió módban továbbra is megmarad. BT módban ideiglenesen kikapcsoltam őket, mert a yoRadio VU-ja a rádió dekóderből számol, nem az A2DP streamből.

## Feltöltés

Ha az előző BT teszt build már fenn van, elég a firmware:

```bash
pio run -t clean
pio run -t upload
```

A fájlrendszert csak akkor töltsd újra, ha erase-t csináltál vagy a playlist/webfelület változott:

```bash
pio run -t uploadfs
```
