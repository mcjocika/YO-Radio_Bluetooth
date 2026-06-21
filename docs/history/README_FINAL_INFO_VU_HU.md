# FINAL INFO + VU + magyar ékezet javítás

Ez a csomag a `BT_USER_WWW_HU_ACCENTS_FIXED` / `SETTINGS_SAFE` vonalra épül.

Megmaradt:
- működő Bluetooth mód
- BT kijelző nagy órával
- scrollozó előadó / számcím
- villogáscsökkentett BT kijelző
- 2 perces BT kapcsolat nélküli visszatérés
- a felhasználó által adott `www` mappa
- settings-safe webserver mód: beállításoknál a rádió leállhat RAM-védelem miatt

Javítva / visszaállítva:
- VU meter frissítés: `120 ms` helyett `40 ms`
- rádió info / audioinfo induláskor kényszerítve bekapcsolva
- VU meter induláskor kényszerítve bekapcsolva
- magyar ékezetes TFT karakterkezelés: `á é í ó ö ő ú ü ű` és nagybetűik
- BT képernyő státuszszöveg is átmegy az ékezet konverteren

## Feltöltés

Firmware és fájlrendszer is mehet:

```bash
pio run -t clean
pio run -t upload
pio run -t uploadfs
```

## Fontos az ékezetes fonthoz

A build előtti script bemásolja ezt:

```text
fonts/glcdfont_HU.c
```

ide:

```text
.pio/libdeps/esp32dev/Adafruit GFX Library/glcdfont.c
```

Ha az első buildnél még ezt írja:

```text
[HU FONT] Adafruit GFX Library not found yet
```

akkor futtasd ugyanazt még egyszer:

```bash
pio run -t clean
pio run -t upload
```

PlatformIO-nál előfordul, hogy az első futás csak letölti a függőségeket, és a fontot a második futásnál tudja bemásolni.

## Ellenőrző log

Bootkor ezt keresd:

```text
##[BOOT]# radio info/VU    forced ON
##[WEB]#  WEBSERVER SETTINGS_SAFE build active
```
