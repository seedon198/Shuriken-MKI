# Research: macOS firmware emulation approach

Ticket: #2. Question: how to run the SHURIKEN firmware (ESP32-S3 app code + LVGL UI)
on macOS to develop and screenshot the UI before hardware arrives.

## Options compared

### 1. LVGL SDL desktop simulator (e.g. `lvgl/lv_port_pc_vscode`, or a thin SDL harness)
- Compiles the **LVGL UI + our app logic** natively on macOS against the SDL display driver.
  `brew install sdl2 cmake make`; official LVGL 9 ports exist under the LVGL org.
- Does **not** run ESP-IDF. esp_lcd / spi / sdmmc etc. are not present; the app sits above a
  hardware-abstraction seam and a desktop "mock board" feeds fixtures.
- Screenshots: trivial from the SDL surface.
- Fast build/run loop, native, no toolchain emulation.

### 2. QEMU ESP32-S3 (Espressif fork + `esp_lcd_qemu_rgb` / `espp` qemu component)
- Runs the **actual firmware binary** incl. FreeRTOS. Espressif's QEMU fork emulates the
  CPU/memory and some peripherals, plus a **virtual framebuffer** for graphics
  (`idf.py qemu --graphics`), with an esp_lcd-compatible driver; espp adds an LVGL display on it
  and can screenshot.
- **Not emulated:** Wi-Fi, BLE, USB, I2C, touch — so the deauth app, the TCA9555 expander
  (joystick/OK input), and the MAX17048 fuel gauge can't run. S3 (Xtensa) runs wall-clock only,
  so timing is non-deterministic.
- Heavier to set up and slower.

## Recommendation: LVGL SDL desktop simulator

The destination is UI + app-logic prototyping and screenshots against **mocked** radio data
(no real RF). QEMU's one real advantage — running the true ESP-IDF binary — is undercut because
the parts that actually differ on hardware (radios, the I2C expander that carries all input,
Wi-Fi) are **not** emulated by QEMU either. The SDL sim is faster, native, and screenshots are
trivial.

This makes the key architectural decision for the harness (#9): split the firmware so **UI +
app logic sit above a thin hardware-abstraction (board/HAL) seam**, with two implementations —
the real ESP32 board, and a desktop "mock board" that serves fixtures. The same app code compiles
for both targets.

QEMU stays an optional later step if we ever want to exercise real FreeRTOS task scheduling.

## Sources
- https://docs.lvgl.io/9.5/integration/pc/macos.html
- https://github.com/lvgl/lv_port_pc_vscode
- https://docs.espressif.com/projects/esp-idf/en/latest/esp32s3/api-guides/tools/qemu.html
- https://components.espressif.com/components/espp/qemu
