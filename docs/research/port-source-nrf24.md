# Port source: 2.4 GHz app (nRF24) — ticket #6

## Recommendation
Take the **scanner algorithm** from the RF24 (TMRh20) `scanner.ino` example, but **implement it on
our already-chosen RadioLib nRF24 driver (MIT)** — do not add RF24 (GPL-2.0) as a dependency. RadioLib
exposes the one primitive needed: `isCarrierDetected()` (RPD bit), plus `setFrequency()`,
`startReceive()`, `standby()`, `setAutoAck(false)`, `setCrcFiltering(false)`, `setAddressWidth()`.

## Candidates
- **RF24 `scanner.ino`** (GPL-2.0) — exact RPD-sweep occupancy scanner; **port the algorithm, don't link the lib.**
- **RadioLib nRF24** (MIT) — the driver; already our architecture. **Implementation target.**
- **BastilleResearch mousejack** (GPL-3.0) — ESB packet sniffing on nRF24LU1+ dongle, wrong chip/arch.
  Reference only for a *future* sniffer app.
- **ESP32 nRF24 scanner projects** (CiferTech nrfbox, etc.) — same RPD logic, low code quality; confirmatory refs.

## Scanner technique
RPD/CD polling is correct and poll-based, so the **unwired IRQ doesn't matter**. Per channel
`ch=0..125` (freq `2400+ch` MHz): `setFrequency`, `startReceive`, dwell **~130–200 µs**
(`esp_rom_delay_us`, never `delay()` under the mutex), read `isCarrierDetected()`, `standby()`,
accumulate over N≈100 sweeps → bar per channel = hit density. Disable auto-ack + CRC filtering + short
address so it latches onto noise/preamble. **Limitations to surface in UI:** RPD is a single bit at a
fixed ~-64 dBm threshold — label output as occupancy/hit-density, not dBm. 1 Mbps classic; 2 Mbps = wider bins.

## Board integration
rf_bus mutex; RF_EN (P14) HIGH + 5 ms before access (E01-ML01SP2 PA/LNA ~130 mA TX); CE IO26 / CSN IO21.
Bench note: check `isCarrierDetected()` behaviour with the PA/LNA front end (LNA shifts the -64 dBm trip).

## Take vs rewrite
- **Take (as knowledge, not code):** the RPD-sweep algorithm, 126-channel range, dwell, N-pass accumulation, ack/CRC-off trick.
- **Rewrite (on RadioLib):** the driver calls wrapped in rf_bus mutex + app `on_enter`/`on_exit`.
- **Do not take source:** RF24 (GPL-2.0) or mousejack (GPL-3.0, wrong chip).

## Sources
- https://rf24.readthedocs.io/en/latest/examples_2scanner_2scanner_8ino-example.html
- https://github.com/nRF24/RF24/blob/master/LICENSE  (GPL-2.0)
- https://github.com/jgromes/RadioLib/blob/master/src/modules/nRF24/nRF24.h  (`isCarrierDetected()`)
- https://airspayce.com/mikem/arduino/NRF24/nrf24_specan_8pde-example.html
- https://devzone.nordicsemi.com/f/nordic-q-a/37393/  (RPD limitations)
