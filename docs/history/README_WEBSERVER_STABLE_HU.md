# Webserver stabil javítás

Ez a verzió az eredeti yoRadio webes fájlokat használja, YanO/YoAno web nélkül.

Javítások:
- WebSocket memória-korrupció javítva: nincs több `data[len]=0`, helyette biztonságos helyi buffer.
- WebSocket kapcsolat nem dobódik el 5 másodperc után, 30 mp-es keepalive lett.
- WS connect után az ESP azonnal küld RSSI/heap állapotot.
- Web fájlok cache-elése kikapcsolva teszteléshez, hogy ne maradjon bent régi script/style.
- `variables.js` helyes `application/javascript` tartalomtípust kapott.
- Ha `player.html` vagy `logo.svg` nem tölt be, nem marad örökké üres/spinneres oldal.

Feltöltés:

```bash
pio run -t clean
pio run -t upload
pio run -t uploadfs
```

Ha korábban sok webes kísérlet volt fent, javasolt teljes törlés:

```bash
pio run -t erase
pio run -t upload
pio run -t uploadfs
```

Az `erase` törli a Wi-Fi beállításokat.
