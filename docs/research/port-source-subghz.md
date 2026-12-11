# Port source: Sub-GHz app (CC1101) — ticket #3

## Recommendation
Build on **RadioLib's CC1101 direct-mode primitives (MIT)**, using Flipper/Unleashed `lib/subghz`
as a **clean-room design reference only** (GPL-3.0 — do not copy source) for the RAW-capture model
and the `.sub` file format. RadioLib discussion #842 documents the exact v1.0 loop: poll GDO0/GDO2
in `receiveDirect()` to record OOK pulse timings, replay via `transmitDirect()`/`setDirectAction()`.

## Candidates
- **RadioLib** (MIT) — the reference CC1101 driver; per-`Module` SPISettings fit our shared-bus +
  mutex design. Primitives only, we assemble the app. **Chosen.**
- **Flipper/Unleashed `lib/subghz`** (GPL-3.0) — best capture model + `.sub` format, but STM32/Furi,
  viral license. Design/format reference only.
- **Bruce** (AGPL-3.0) — ESP32 CC1101 spectrum/replay but uses ELECHOUSE driver, UI-coupled. Behaviour reference only.
- **EvilCrow-RF** (CC-BY-4.0) — RAW TX arrays, web-UI coupled, SmartRC driver. Reference only.
- **rtl_433** (GPL-2.0) — decode only, no TX/spectrum. Not a fit.

> License note: SHURIKEN is a sellable hwdojo.com product, so GPL/AGPL copyleft is a real constraint.
> If shipping GPL firmware is acceptable, Flipper's `lib/subghz` becomes the richest code lift.

## Take vs rewrite
- **Take (MIT-clean):** RadioLib `receiveDirect()` + `setDirectAction()` edge timestamping,
  `transmitDirect()` replay, `packetMode()`, `getRSSI()` sweep. CC1101 as its own Module (mode 0,
  ≤6.5 MHz burst) on shared SPI3.
- **Take (format/design only, re-implement):** Flipper `.sub` RAW format (`RAW_Data:` signed µs) for
  SDR/Flipper interop, stored under `/shuriken/subghz/`.
- **Rewrite (ours):** `EXP_CC_BAND0` PE4259 band switch before each frequency set (315→433 path),
  RF_EN/3V3_RF power sequencing, CS high-Z before rail-down, all LVGL UI, SD plumbing, TX/ISM gating.

## Sources
- https://github.com/jgromes/RadioLib — MIT CC1101 driver
- https://github.com/jgromes/RadioLib/discussions/842 — direct-mode OOK record/replay
- https://jgromes.github.io/RadioLib/class_c_c1101.html — receiveDirect/transmitDirect/packetMode
- https://github.com/flipperdevices/flipperzero-firmware — GPL-3.0; lib/subghz, `.sub` format
- https://github.com/pr3y/Bruce — AGPL-3.0; CC1101 spectrum/replay (behaviour ref)
- https://github.com/joelsernamoreno/EvilCrow-RF — CC-BY-4.0 (reference)
