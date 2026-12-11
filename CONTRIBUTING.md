# Contributing to SHURIKEN Mk.I

Thanks for your interest. This is an open hardware badge and its firmware; both
are a work in progress. The boards are on order and **nothing here has been
tested on real hardware yet**, so contributions that help the firmware reach
first bring-up are especially welcome.

By contributing, you agree that your contributions are licensed under the
project's [MIT License](LICENSE).

## Ground rules

- **Be excellent to each other.** See the [Code of Conduct](CODE_OF_CONDUCT.md).
- **Responsible use only.** This is a tool for authorized testing and research.
  Don't contribute features whose only purpose is to attack systems the user has
  no permission to touch. See [SECURITY.md](SECURITY.md).
- **Security issues go private.** Don't open a public issue for a vulnerability —
  follow [SECURITY.md](SECURITY.md).

## The hardware is the source of truth

The EasyEDA schematic is **out of sync** with the routed PCB. Never take pin
numbers from it.

- [`shuriken_board_pins.h`](shuriken_board_pins.h) — every GPIO, expander bit and I²C address.
- [`shuriken_netlist.txt`](shuriken_netlist.txt) — pin-to-net map. **If the docs disagree, the netlist wins.**

Put hardware constants only in the pin header.

## Development

The firmware is split at `firmware/board/board.h`: UI and app logic sit **above**
the seam and read hardware only through it, so the same sources compile for both
the desktop emulator and the real board.

A desktop LVGL emulator runs the UI on macOS against mocked fixtures (no real
RF) — it's how screens are built and screenshotted before hardware arrives.

```sh
brew install cmake sdl2
scripts/sim.sh build     # configure + build (fetches LVGL on first run)
scripts/sim.sh run       # interactive window
scripts/sim.sh shot      # headless screenshot
```

See [`firmware/README.md`](firmware/README.md) for the full layout.

## Before you open a pull request

This repository **does not use GitHub Actions** — checks run locally:

```sh
./scripts/ci.sh
```

It validates the pin header against the netlist and builds the firmware/emulator
if they're set up. Run it and make sure it passes.

### Coding standards

- C++17 / C11, no exceptions, no RTTI.
- Every driver returns `esp_err_t` or a result enum and logs with an `ESP_LOG`
  tag per module.
- No `delay()` in tasks that hold the RF-bus mutex.
- Keep RAM in mind: no PSRAM, ~320 KB usable.
- Every bring-up test prints `PASS` / `FAIL <reason>` so logs can be pasted back.
- Commit in small, focused steps with clear messages.

## Pull requests

1. Fork and branch from `main`.
2. Keep the change focused; explain **what** and **why** in the PR description.
3. Make sure `./scripts/ci.sh` passes.
4. If you touched anything hardware-facing, say whether it's been tested on a
   real board — and if not, that's fine, just say so.
