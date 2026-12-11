# Changelog

All notable changes to this project are documented here. The format is based on
[Keep a Changelog](https://keepachangelog.com/en/1.1.0/), and the project aims to
follow [Semantic Versioning](https://semver.org/spec/v2.0.0.html).

## [0.1.0-alpha] - 2026-12-11

First public, pre-release snapshot. **Pre-hardware:** the boards are on order and
nothing here has been tested on a real device. This release is the UI and
app-logic scaffolding, developed and screenshotted on a desktop emulator against
mocked data.

### Added

- Hardware design package: pin map, netlist (source of truth), BOM, placement,
  Gerber, ODB++, Altium export, and board renders under `hardware/`.
- Firmware architecture split at `board/board.h` — the same app sources compile
  for the real ESP32-S3 board and a desktop mock board.
- macOS LVGL + SDL emulator harness with headless screenshot capture.
- Shared UI system: gold-on-black theme, grid launcher, status bar, app scaffold,
  and vector line-art icons.
- App screens (mocked radio data, no real RF yet): Sub-GHz live-spectrum view,
  NFC, LoRa, 2.4 GHz, Files, GPIO tools, Settings (with a boot-volatile TX-unlock
  toggle), and About.
- Local CI (`scripts/ci.sh`) that validates the pin header against the netlist.
- Research notes under `docs/research/` on emulation approach and per-app
  port-source evaluations.
- Project docs: MIT license, security policy, contributing guide, code of
  conduct, and issue/PR templates.

### Notes

- Transmit features are gated behind a TX-unlock toggle that resets off on every
  boot. See the responsible-use notes in the README and `SECURITY.md`.

[0.1.0-alpha]: https://github.com/seedon198/Shuriken-MKI/releases/tag/v0.1.0-alpha
