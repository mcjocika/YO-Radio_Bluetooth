# yoRadio ESP32 LOW RAM + VU + heap bar stabil verzió

Ez a verzió visszahozza a VU meter és a heap/audio buffer bar kijelzést, de stabilabbra veszi a frissítést.

## Változások

- VU meter nincs elrejtve.
- Heap/audio buffer bar nincs elrejtve.
- Időjárás továbbra is kikapcsolva RAM-spórolás miatt.
- VU rajzolás ritkítva: `VU_UPDATE_MS = 120` ms.
- Audio buffer marad konzervatív: `abuff = 6`.
- I2S DMA marad konzervatív: `DMA_BUFCOUNT=6`, `DMA_BUFLEN=256`.
- Alapértelmezésben `vumeter=true` és `audioinfo=true`.

## Fontos

Ha korábban a beállítások elmentődtek NVS-be, akkor az új alapérték nem mindig lép életbe magától.
Ezért vagy teljes törléssel töltsd fel:

```bash
pio run -t erase
pio run -t upload
pio run -t uploadfs
```

vagy böngészőből kapcsold vissza:

```text
http://RADIO_IP/?vumeter=1
http://RADIO_IP/?audioinfo=1
http://RADIO_IP/?abuff=6
http://RADIO_IP/?reboot=1
```

## Ha AAC vagy nagy bitráta mellett még szaggat

A VU meter terheli az SPI kijelzőt és a CPU-t. Ha egy állomás magas bitrátájú AAC stream és szaggat, ott a hardver határa miatt a VU-t ideiglenesen érdemes kikapcsolni:

```text
http://RADIO_IP/?vumeter=0
```

MP3 streamhez a VU + heap bar ezzel a ritkított verzióval maradhat bekapcsolva.
