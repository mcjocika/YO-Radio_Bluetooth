# BT nagy óra + futószöveg verzió

Ez a verzió a működő legacy Bluetooth minimal buildre épül.

Újdonságok BT módban:

- nagy óra a kijelző közepén, HH:MM formátumban
- előadó és számcím külön sorban
- hosszú előadó/számcím esetén futószöveg
- 2 perc kapcsolat nélkül automatikus visszatérés webrádió módba

Megjegyzés: az óra akkor mutat valós időt, ha a rádió mód korábban már beállította az időt NTP-ből. Ha nincs érvényes rendszeridő, `--:--` jelenik meg.

Feltöltés:

```bash
pio run -t clean
pio run -t upload
```

A fájlrendszert nem kell újra feltölteni.
