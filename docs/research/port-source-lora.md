# Port source: LoRa app (SX1262) — ticket #4

## Recommendation
Port from the **official RadioLib SX126x examples (MIT)**: `SX126x_PingPong` as the skeleton for
two-badge bring-up, then the interrupt-driven `SX126x_Transmit_Interrupt` / `Receive_Interrupt`
pattern for the real app (never block the RF-bus mutex). **Do not** port Meshtastic for v1.0
(GPL-3.0, far beyond scope). Treat Seeed's own examples as pin-map/config references only.

## Candidates
- **RadioLib SX126x examples** (MIT) — send/recv, RSSI/SNR via `getRSSI()`/`getSNR()`; CAD +
  spectrum-scan examples reusable for sub-GHz. Radio-only, zero UI. **Chosen.**
- **Meshtastic** (GPL-3.0) — mesh/routing/protobuf, radio logic tangled; good Wio-SX1262 init
  reference only. Revisit when "Meshtastic compat" becomes active, as protocol reference not dependency.
- **Seeed Wio-SX1262 / XIAO examples** — basic P2P, inconsistent/broken forum sketches; a warning,
  not a base.
- **SparkFun LoRa tutorial** — clean RSSI/SNR print block worth referencing.

## Wio-SX1262 config (verify on bench — CLAUDE.md §7)
- **TCXO on DIO3:** use `radio.setTCXO(1.8)` before/at `begin()`. Wrong voltage → RadioLib error -2/-707.
- **DIO2 as RF switch:** `radio.setDio2AsRfSwitch(true)` after init is required; greatly improves RSSI.
- **External RF_SW (module pin 1 → IO48):** disputed. Write path 1 first — `setDio2AsRfSwitch(true)`
  and hold IO48 fixed — keep IO48 configurable, bench-verify polarity. Alt: `setRfSwitchPins()` on IO48
  without DIO2.
- **NRESET is on the expander (P07):** can't pass to `Module(NSS,DIO1,RST,BUSY)`; pass `RADIOLIB_NC` and
  manage reset via the expander.
- `begin()` defaults to 434 MHz — pass IN865 explicitly: **865.0625 MHz, SF7, BW125**.

## Take vs rewrite
- **Take:** init/`Module` construction (CS6, BUSY7, DIO1 8, RFSW IO48), PingPong flow for bring-up,
  interrupt TX/RX for the app, RSSI/SNR read.
- **Rewrite:** LVGL UI + app lifecycle, rf_bus mutex wrapping + RF_EN sequencing + sleep on exit,
  IN865 defaults, DIO1 ISR into the FreeRTOS task model.

## Sources
- https://github.com/jgromes/RadioLib/tree/master/examples/SX126x
- https://github.com/jgromes/RadioLib/issues/729
- https://wiki.seeedstudio.com/wio_sx1262/
- https://forum.seeedstudio.com/t/using-the-wio-sx1262-for-xiao-.../291605
- https://forum.seeedstudio.com/t/wio-sx1262-refsw-dio2-.../294808
- https://learn.sparkfun.com/tutorials/sending-sensor-data-over-lora/transmitreceive-code
