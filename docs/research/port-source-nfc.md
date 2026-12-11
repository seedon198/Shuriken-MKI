# Port source: NFC app (ST25R3916) — ticket #5

## Recommendation
Port **ST's RFAL from STSW-ST25RFAL002** (the ST25R3916 family package; current v4.0.0), using
`stm32duino/ST25R3916` + `NFC-RFAL` as the clean Arduino repackaging and **`wilson-elechouse/ST25R3916`
(an ESP32/ESP32-S3/C3 fork)** as the reference for the ESP32 platform layer. Re-skin onto our `rf_bus`
(SPI3 + mutex) and LVGL UI. Flipper's NFC stack (same chip) is a UX reference only (GPLv3 + Furi).

## ⚠️ Correction to the brief
CLAUDE.md §2 names **STSW-ST25RFAL004 / X-CUBE-NFC6** as the driver. **RFAL004 is the WRONG package —
it targets ST25R200/ST25R100, not the ST25R3916.** The correct standalone RFAL for our chip is
**STSW-ST25RFAL002** (or the `Middlewares/ST/rfal` tree inside X-CUBE-NFC6, which IS correct). Fix CLAUDE.md.

## Candidates
- **STSW-ST25RFAL002 / X-CUBE-NFC6** (ST permissive) — canonical RFAL, MCU-agnostic core, STM32-only
  platform layer. **Source of truth for the RFAL core.**
- **stm32duino/ST25R3916 + NFC-RFAL** — RFAL002 as Arduino lib; STM32 platform layer. Clean base.
- **wilson-elechouse/ST25R3916** — ESP32-S3 fork with working SPI platform layer + examples.
  **Lean on for the platform layer** (verify its license before shipping).
- **kattaliraees/st25rfal** (ESP-IDF) — wrong chip (ST25R3911) but a good ESP-IDF RFAL idiom reference.
- **Flipper NFC** (GPLv3) — same chip, UX reference only, do not copy.

## Platform layer (the only genuinely new code, ~few hundred lines)
Implement `rfal_platform.h`/`platform.c` against ESP-IDF:
- **SPI:** `platformSpiSelect/Deselect/TxRx` on `spi_master`; ST25R3916 as its own `spi_device`,
  **mode 1, ≤10 MHz, CS IO18**; hold CS across multi-byte RFAL transactions (manual CS).
- **IRQ:** GPIO ISR on **IO9 rising**, defer to a task that calls `st25r3916Isr()`.
- **Timers:** `platformTimerCreate/IsExpired` on `esp_timer` (non-blocking — no delay() under mutex).
- **Mutex:** `platformProtectST25RComm/Unprotect` take the shared **rf_bus** mutex.
- **Power:** init only after RF_EN (P14) HIGH + ≥5 ms; sleep + drop RF_EN on exit.

## Take vs rewrite
- **Take unchanged:** RFAL core (`rfal_rf/nfc/nfca/nfcb/nfcf/nfcv/t2t`, analogConfig), `st25r3916*`
  driver, chip-measurement routines for the diagnostics screen.
- **Rewrite:** the platform layer (new), LVGL app + `/shuriken/nfc/` dumps, field-on diagnostics screen.

## Sources
- https://st.com/en/embedded-software/stsw-st25rfal002.html
- https://www.st.com/en/embedded-software/stsw-st25rfal004.html  (wrong chip — for contrast)
- https://st.com/en/embedded-software/x-cube-nfc6.html
- https://github.com/wilson-elechouse/ST25R3916  (ESP32 fork)
- https://components.espressif.com/components/kattaliraees/st25rfal  (ESP-IDF idiom)
- https://docs.flipper.net/zero/nfc  (confirms ST25R3916)
