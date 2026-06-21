# LOW RAM stabil build – ESP32 38 pin + PCM5102 + 480x320 SPI TFT

Ez a csomag az AAC_TUNED verzió fagyását javítja.

## Mi változott?

- `abuff` alapérték: 16 helyett 6.
- Ha EEPROM-ban korábbról 16 maradt, a firmware automatikusan 6-ra korlátozza klasszikus ESP32-n.
- I2S DMA: 16×512 helyett 6×256.
- TFT frissítés: 75 ms.
- VU meter, heap bar, weather widget letiltva.
- Soros debug log minimumon.
- SD továbbra sincs használatban.

## Fontos korlát

Klasszikus, PSRAM nélküli ESP32-n a nagy bitrátás AAC / FLAC / HLS stream nem reális stabil cél.
A stabil működéshez MP3 streamet használj, lehetőleg 128–192 kbps körül.

## Feltöltés

```bash
pio run -t clean
pio run -t upload
pio run -t uploadfs
```

## Beállítás feltöltés után

A rádió IP-címével böngészőből:

```text
http://RADIO_IP/?abuff=6
http://RADIO_IP/?audioinfo=0
http://RADIO_IP/?vumeter=0
http://RADIO_IP/?reboot=1
```

Ha a rendszer nem indul el a régi mentett beállítások miatt, töröld az ESP32 flash tartalmát PlatformIO-ból:

```bash
pio run -t erase
pio run -t upload
pio run -t uploadfs
```
