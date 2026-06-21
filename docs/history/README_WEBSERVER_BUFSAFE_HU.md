# Webserver BUFSAFE javítás

Ez a verzió a felhasználó által adott `www.zip` tartalmát használja a `data/www` mappában, és megtartja a működő Bluetooth kijelzőt.

Javítások:

- `getactive` válasz puffer túlcsordulásának javítása.
- `nsBuf` és `wsBuf` webserver pufferek növelése.
- `APPEND_GROUP()` biztonságos `strlcat()` használatra állítva.
- WebSocket queue méret 20-ról 40-re növelve.
- Log az induláskor: `##[WEB]# WEBSERVER BUFSAFE build active`.

Feltöltés:

```bash
pio run -t clean
pio run -t upload
pio run -t uploadfs
```
