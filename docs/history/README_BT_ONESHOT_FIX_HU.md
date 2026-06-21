# BT one-shot bootloop javítás

Ebben a verzióban a rádió -> Bluetooth váltás már nem RTC memóriát használ, hanem NVS/Preferences jelzőt.

Működés:

- dupla katt rádió módban: beír egy egyszer használatos BT indítási jelzőt, majd újraindul
- következő bootkor a jelzőt azonnal kiolvassa és törli
- ha a BT indulás közben bármi miatt reset történik, a következő boot már normál rádió/AP módban indul
- dupla katt BT módban: visszaindítja rádió módba

Ez megakadályozza, hogy BT/AP restart ciklusban ragadjon.

Feltöltés:

```bash
pio run -t clean
pio run -t upload
```

A fájlrendszert nem kell újra feltölteni, ha nem módosítottál playlistet vagy webfelületet.

Ha az előző verzió után folyamatosan restartol és nem enged feltölteni, akkor BOOT gombbal töltsd fel:

1. Upload indítása PlatformIO-ban
2. amikor `Connecting...` látszik, BOOT/IO0 nyomva tart
3. amikor `Writing at...` látszik, BOOT elenged
