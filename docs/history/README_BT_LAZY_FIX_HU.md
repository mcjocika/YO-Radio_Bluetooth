# BT LAZY javítás

Ez a verzió a Bluetooth / AudioTools objektumokat nem globálisan hozza létre, hanem csak akkor, amikor BT-only mód indul.

Miért kellett?
- A korábbi buildben `static I2SStream` és `static BluetoothA2DPSink` volt a fájl tetején.
- Ezek a `setup()` előtt inicializálódtak.
- A kapott log szerint ez Core 0 `LoadProhibited` bootloopot okozott, még a yoRadio boot banner előtt.

Mit várj?
- Rádió módban újra normálisan indulnia kell.
- Dupla katt után BT-only módba indul.
- Ha a BT stack még így is eldől, a one-shot jelző miatt vissza kell esnie rádió módba, nem ragadhat bootloopban.

Feltöltés:

```bash
pio run -t clean
pio run -t upload
```

Fájlrendszert nem kell újratölteni.
