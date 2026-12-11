# SHURIKEN Mk.I firmware

## Layout

```
firmware/
  board/
    board.h          hardware-abstraction seam (the only header apps include for hardware)
    sim/             desktop "mock board" — serves fixtures, no real chips
    esp32/           real ESP32-S3 board (added during bring-up)
  app/
    include/app/     portable app headers
    src/             portable UI + app logic (no ESP-IDF, no SDL)
  sim/               desktop emulator: SDL + LVGL host, screenshot capture
  fixtures/          mock data the sim serves (board_sim.json; radio captures come later)
```

The firmware is split at `board/board.h` (decision in #2): UI and app logic sit **above** the
seam and read hardware only through it, so the same app sources compile for both the desktop
emulator and the real board.

## Desktop emulator

Runs the LVGL UI + app logic on macOS against mocked fixtures — UI and logic only, no real RF.
It's how we develop screens and capture screenshots before hardware arrives.

Prerequisites: `brew install cmake sdl2`.

```sh
scripts/sim.sh build     # configure + build (fetches LVGL 9.2.2 on first run)
scripts/sim.sh run       # interactive window — arrows + Enter (OK) + Backspace (BACK)
scripts/sim.sh shot      # headless screenshot -> docs/screenshots/emulator-home.png
```

Screenshots render on an offscreen LVGL display (no window server needed), so they work over SSH
and in local CI. `--keys up,down,ok,back` scripts a key sequence before the shot.

## UI system (#10)

One shared visual language for every app (`app/ui_theme.h`, `app/ui.*`): gold-on-black from the
board's silkscreen, a pixel-mono "terminal" face for data, and colour used to encode **state**
(gold = selection, red = armed/transmit, green = ok/connected, cyan = radio). A persistent status
bar and footer key-legend frame a grid launcher (not a single-column list); the D-pad moves the
selection, OK enters an app, BACK returns. Every app — including ported ones — is re-skinned to it.

| Home launcher | App scaffold |
|:---:|:---:|
| ![home](../docs/screenshots/ui-home.png) | ![app](../docs/screenshots/ui-app.png) |

## Fixture interface

A board implementation fills in `board.h`. The sim's lives in `board/sim/board_sim.c` and mirrors
`fixtures/board_sim.json`. An app never calls a chip directly; it calls, for example:

```c
board_power_t p = board_power(board);   // battery %, voltage, USB/charge state
board_key_t   k = board_poll_key(board);// UP/DOWN/LEFT/RIGHT/OK/BACK
uint32_t      t = board_millis(board);
```

As each radio app is built, its mocked data (a sub-GHz capture, an NFC UID, etc.) is added next to
`fixtures/board_sim.json`, and the matching radio calls are added to `board.h` and both board
implementations.

## Real hardware

The `board/esp32/` implementation and the PlatformIO/ESP-IDF build are added during bring-up
(steps 1–3: boot log, I²C scan, buttons). The emulator and the real board share all of `app/`.
