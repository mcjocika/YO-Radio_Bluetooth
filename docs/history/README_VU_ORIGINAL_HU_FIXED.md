# VU eredeti sebesség + audioinfo/vumeter firmware tiltás visszavéve + HU ékezet

Ebben a verzióban:

- `VuWidget::loop()` visszaállt az eredeti yoRadio működésre: nincs `VU_UPDATE_MS`, nincs mesterséges lassítás.
- A firmware nem írja felül kódból az `audioinfo` és `vumeter` beállítást.
- A rádió info / heap bar és VU meter a webes beállítás szerint működik.
- A korábbi Bluetooth speaker mód, BT kijelző, nagy óra, scrollozás és 2 perces timeout megmaradt.
- A webserver settings-safe javítások megmaradtak.
- Magyar ékezethez a `fonts/glcdfont_HU.c` az eredeti yoRadio `glcdfont.c` alapjára épül, hogy a yoRadio ikonok ne vesszenek el.
- A `tools/patch_gfx_hu_font.py` build előtt bemásolja a HU fontot az Adafruit GFX Library `glcdfont.c` helyére.

Fordítás/feltöltés:

```bash
pio run -t clean
pio run -t upload
```

Ha első fordításnál még csak akkor jön létre az Adafruit GFX Library mappa, futtasd másodszor is ugyanazt a buildet.

`uploadfs` csak akkor kell, ha a webes fájlrendszert is újra akarod tölteni.
