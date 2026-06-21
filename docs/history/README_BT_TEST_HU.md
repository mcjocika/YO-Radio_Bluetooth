# yoRadio ESP32 38-pin Bluetooth speaker próba

Ez a verzió az előző VU + heap stabil buildre épül, de kapott egy első Bluetooth A2DP sink / speaker módot.

## Fontos

Ez még próba build. A klasszikus, PSRAM nélküli ESP32 RAM-ja szűk, ezért a Bluetooth mód külön üzemmód:

- rádió mód: Wi-Fi webrádió + TFT + VU + heap bar
- Bluetooth mód: rádió leáll, A2DP Bluetooth speaker indul, ugyanazt a PCM5102 DAC-ot használja

Egyszerre nem fut a stream dekóder és a Bluetooth A2DP.

## Bluetooth mód kapcsolása

Encoder gomb dupla kattintás:

```text
Radio mód <-> Bluetooth speaker mód
```

Webes parancsok:

```text
http://RADIO_IP/?bt=1
http://RADIO_IP/?bt=0
```

Bluetooth eszköz neve:

```text
YoRadio-BT
```

## Bekötés

A bekötés nem változik az előző verzióhoz képest.

PCM5102 / PCM5100:

| DAC | ESP32 |
|---|---:|
| DIN / DATA | GPIO27 |
| BCK / BCLK | GPIO26 |
| LCK / LRCK / WS | GPIO25 |
| GND | GND |
| VCC | 3V3 vagy 5V modul szerint |
| XMT / MUTE, ha van | 3V3 |

## Feltöltés

Tiszta fordítás:

```bash
pio run -t clean
pio run -t upload
pio run -t uploadfs
```

Ha furcsa marad a régi beállítás:

```bash
pio run -t erase
pio run -t upload
pio run -t uploadfs
```

Az erase törli a Wi-Fi beállítást is.

## Teszt menete

1. Indítsd el a rádiót normál módban.
2. Várd meg, amíg szól egy MP3 állomás.
3. Dupla katt az encoder gombon.
4. A kijelzőn BT waiting / BT connected jelenjen meg.
5. Telefonon Bluetooth keresés: YoRadio-BT.
6. Párosítás után indíts zenét telefonról.
7. Dupla katt az encoder gombon: vissza rádió módba.

## Ha nem fordul

A PlatformIO letölti a `pschatzmann/ESP32-A2DP` könyvtárat. Ha a letöltés vagy API verzió miatt áll meg, küldd el a teljes hibaüzenetet.

## Ha fordul, de BT módban újraindul

A panel RAM-ja kevés. Ilyenkor a következő lépés az lesz, hogy BT mód alatt ideiglenesen leállítjuk a Wi-Fi-t/webservert is, és csak visszaváltáskor kapcsoljuk vissza.


## 2026-06-21 javítás: ESP32-A2DP PlatformIO letöltés

A `platformio.ini` most már nem a PlatformIO registry névvel (`pschatzmann/ESP32-A2DP`) próbálja telepíteni a Bluetooth könyvtárat, hanem közvetlenül GitHubról:

```ini
https://github.com/pschatzmann/ESP32-A2DP.git
https://github.com/pschatzmann/arduino-audio-tools.git
```

Ha korábban hibával megállt a Library Manager, futtasd:

```bash
pio run -t clean
pio pkg uninstall -l pschatzmann/ESP32-A2DP
pio run
```

Ha az uninstall nem talál csomagot, az nem baj; utána a `pio run` már a GitHub URL-ek alapján próbálja letölteni.
