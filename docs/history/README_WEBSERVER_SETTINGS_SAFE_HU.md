# WEBSERVER SETTINGS_SAFE javítás

Ez a build a működő BT + kijelző verzióra épül, de a weboldal stabilitásához low-RAM javításokat tartalmaz.

## Javítások

- `/settings.html`, `/update.html`, `/ir.html` megnyitásakor a rádió leáll, hogy felszabaduljon az MP3 dekóder és audio puffer memóriája.
- A weboldal már nem zárja le magát 5 másodperc után, ha késik az RSSI/heap WebSocket válasz.
- A settings oldal nem egyszerre küldi ki a sok WebSocket kérést, hanem kis késleltetéssel sorban.
- WebSocket queue és max kliensszám low-RAM ESP32-höz visszavéve.

## Feltöltés

Mivel a firmware és a www/script.js is változott:

```bash
pio run -t clean
pio run -t upload
pio run -t uploadfs
```

## Fontos

A beállítások oldal megnyitásakor a rádió szándékosan megáll. Ez kompromisszum a PSRAM nélküli ESP32 miatt.
Visszalépés után a weboldalról vagy encoderrel indítsd újra a rádiót.

A soros monitorban ezt kell látni:

```text
##[WEB]#        WEBSERVER SETTINGS_SAFE build active
##[WEB]#        Pausing radio for /settings.html ...
```
