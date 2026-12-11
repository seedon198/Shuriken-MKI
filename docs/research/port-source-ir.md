# Port source: IR app (RMT) — ticket #7

## Recommendation
Port the IR logic from **IRremoteESP8266 (crankyoldgit, LGPL-2.1)** — production NEC+RC5 decode/encode
plus raw capture/replay in headless classes (`IRsend`, `IRrecv`, `IRutils`) that take a GPIO and nothing
else. Source the **TV-B-Gone power-off tables from Ken Shirriff's Arduino-TV-B-Gone** (NA+EU), emitted via
`sendRaw()`. Keep our own LVGL UI.

## ⚠️ Bench caveat (ESP32-S3)
IRremoteESP8266 does not explicitly list ESP32-**S3**, and there are open reports of **RMT RX truncation /
deprecated-API warnings on Arduino-ESP32 3.x / ESP-IDF 5.x** (S3 splits RMT into low-4 TX / high-4 RX).
Treat S3 TX/RX as "compiles, must be proven on hardware"; keep **ESP-IDF's native `rmt_tx`/`rmt_rx` 5.x
driver** as the fallback, using IRremoteESP8266's protocol timings as reference.

## Candidates
- **IRremoteESP8266** (LGPL-2.1) — NEC+RC5+raw, headless, GPIO-only API. **Chosen for decode/encode.**
- **ESP-IDF RMT NEC example** (permissive) — NEC-only skeleton; best native 5.x RMT API; fallback/reference.
- **Arduino-IRremote** (MIT) — fewer protocols, same S3 bug reports.
- **Flipper IR app + universal DB** (GPLv3) — great logic/DB but Furi-coupled; use `.ir` *assets* as data only.
- **Shirriff Arduino-TV-B-Gone** — NA+EU power tables; the TV-B-Gone DB. Verify license in-repo (CC per 2009 blog).

## TV-B-Gone DB
Primary: Shirriff's NA+EU power tables as a C array → emit via `sendRaw()`/protocol sends behind explicit opt-in.
Alternatives (data only): UberGuidoZ/Flipper-IRDB (CC0-1.0, easiest to bundle); Flipper `tv.ir` assets (GPLv3 fw).

## Take vs rewrite
- **Take:** `IRrecv`+`decode()` (NEC/RC5), `IRsend` (`sendNEC`/`sendRC5`/`sendRaw`), `IRutils` for logging +
  `/shuriken/ir/` serialization; Shirriff NA+EU tables (opt-in).
- **Rewrite:** LVGL UI/lifecycle; board glue — RX IO1 (active-low TSOP), TX IO2 via MOSFET (default LOW,
  never left HIGH), set `IRsend` carrier to **38 kHz, ~33% duty** (default is 50%); capture file format;
  an RMT-backend shim for S3, falling back to native ESP-IDF RMT if needed.
- **Do not take:** Flipper IR source (GPLv3 + Furi) — data assets only.

## Sources
- https://github.com/crankyoldgit/IRremoteESP8266  (LGPL-2.1)
- https://github.com/crankyoldgit/IRremoteESP8266/issues/2053  (Arduino-ESP32 3.0 warnings)
- https://esp32.com/viewtopic.php?p=149551  (S3 RMT RX truncation)
- https://docs.espressif.com/projects/esp-idf/en/v5.3.1/esp32s3/api-reference/peripherals/rmt.html
- https://github.com/shirriff/Arduino-TV-B-Gone  (NA+EU power codes)
- https://github.com/UberGuidoZ/Flipper-IRDB  (CC0-1.0)
