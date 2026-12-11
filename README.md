<div align="center">

<img src="assets/banner.svg" width="100%" alt="SHURIKEN Mk.I: Sub-GHz, LoRa, NFC and 2.4 GHz">

### A credit-card-sized multi-tool for radio and hardware exploration

**Sub-GHz · LoRa · NFC · 2.4 GHz · IR · USB-C · microSD**

![MCU](https://img.shields.io/badge/MCU-ESP32--S3-red?style=for-the-badge)
![Size](https://img.shields.io/badge/size-54×85.6mm-black?style=for-the-badge)
![PCB](https://img.shields.io/badge/PCB-4_layer-gold?style=for-the-badge)
![License](https://img.shields.io/badge/license-MIT-blue?style=for-the-badge)

</div>

> [!WARNING]
> **Status: the boards are on order and the firmware is not written yet.** Nothing here has been tested on real hardware.

<div align="center">

| Front | Back | PCB layout |
|:---:|:---:|:---:|
| <img src="hardware/3D_PCB_top_black.png" width="270" alt="3D render of the front of the board"> | <img src="hardware/3D_PCB_bottom.png" width="270" alt="3D render of the back of the board"> | <img src="hardware/PCB.png" width="270" alt="PCB layout showing copper layers"> |

</div>

---

## Features

| Function | Hardware | Details |
|---|---|---|
| **Sub-GHz** | TI CC1101, switched filter paths, SMA | 315 / 433 / 868 / 915 MHz |
| **LoRa** | Seeed Wio-SX1262, chip antenna | 868 MHz |
| **NFC / HF RFID** | ST25R3916, coil etched into the PCB | 13.56 MHz |
| **2.4 GHz** | nRF24L01+ with PA/LNA | 2.400 to 2.525 GHz |
| **Infrared** | TSOP75438 receiver, 940 nm LED | 38 kHz |
| **Display** | ST7789V | 1.54" IPS, 240×240 |
| **Controls** | 5-way stick and buttons | OK, BACK, RESET |
| **Storage** | microSD | Captures and dumps |
| **Feedback** | 3× WS2812B, buzzer, vibration motor | Light, sound and haptics |
| **Expansion** | GPIO pads and UART | 4 GPIO, switchable 5 V |
| **Power** | LiPo charger and fuel gauge | Hard power switch |

## System architecture

```mermaid
flowchart LR
    ESP(("ESP32-S3<br/>8 MB, no PSRAM"))

    ESP -- "SPI2" --> LCD["240×240 LCD"]
    ESP -- "SDMMC 1-bit" --> SD["microSD"]
    ESP -- "RMT" --> IR["IR in / out"]
    ESP -- "RMT" --> RGB["3× RGB LED"]
    ESP -- "PWM" --> BZ["Buzzer"]
    ESP -- "I²C" --> EXP["TCA9555<br/>I/O expander"]
    ESP -- "I²C" --> FG["MAX17048<br/>fuel gauge"]

    EXP --- BTN["Joystick + OK"]
    EXP -- "RF_EN" --> RAIL{{"3V3_RF rail"}}

    ESP == "shared RF SPI" ==> CC["CC1101"]
    ESP ==> SX["SX1262"]
    ESP ==> NFC["ST25R3916"]
    ESP ==> NRF["nRF24L01+"]

    RAIL -.-> CC & SX & NFC & NRF
```

> [!IMPORTANT]
> All four radios share one load switch. Drive `RF_EN` high and wait at least 5 ms before talking to any of them. Before cutting the rail, release the SPI pins so they don't back-power the chips.

## Firmware UI

The firmware is still being written, but the screens already run on a desktop
emulator (LVGL + SDL) against mocked data — no real radios yet. This is how the
UI is built and screenshotted before hardware arrives.

<div align="center">

| Home launcher | Sub-GHz | NFC | LoRa |
|:---:|:---:|:---:|:---:|
| ![Home launcher](docs/screenshots/ui-home.png) | ![Sub-GHz](docs/screenshots/ui-subghz.png) | ![NFC](docs/screenshots/ui-nfc.png) | ![LoRa](docs/screenshots/ui-lora.png) |
| **2.4 GHz** | **Files** | **GPIO tools** | **Settings** |
| ![2.4 GHz](docs/screenshots/ui-nrf24.png) | ![Files](docs/screenshots/ui-files.png) | ![GPIO tools](docs/screenshots/ui-gpio.png) | ![Settings](docs/screenshots/ui-settings.png) |

</div>

> [!NOTE]
> These are emulator renders of the UI, not photos of hardware. Radio data is
> mocked until the boards arrive.

## Roadmap

- [x] Design the board
- [x] Send it to the fab
- [ ] Hand-solder LoRa module, display and battery
- [ ] Boot, USB log, status LED
- [ ] I²C, buttons, display
- [ ] Buzzer, motor, LEDs, microSD
- [ ] Radio power-up and chip identification
- [ ] IR capture and replay
- [ ] Sub-GHz, LoRa, NFC, 2.4 GHz apps
- [ ] GPIO and UART tools

## Repository contents

| Path | What it is |
|---|---|
| [`shuriken_board_pins.h`](shuriken_board_pins.h) | Every GPIO, expander bit and I²C address |
| [`shuriken_netlist.txt`](shuriken_netlist.txt) | Pin-to-net map from the routed PCB. **The source of truth** |
| [`hardware/`](hardware) | BOM, placement, Gerber, ODB++, Altium export, netlist, renders |
| [`firmware/`](firmware) | Firmware, UI, and the desktop emulator ([details](firmware/README.md)) |
| [`docs/research/`](docs/research) | Emulation approach and per-app port-source notes |
| [`scripts/`](scripts) | Local CI |

> [!CAUTION]
> The EasyEDA schematic is out of sync with the PCB. Don't take pin numbers from it.
> Use `SHURIKEN-MkI_BOM_v2.csv`; the older BOM has placeholder NFC parts.

## Local CI

This repository does not use GitHub Actions. Checks run locally:

```sh
./scripts/ci.sh
```

It checks the pin header against the netlist, and builds the firmware once there is a `platformio.ini`.

## Responsible use

Only test devices, cards and networks you own or have permission to test. Radio rules differ by country, so check which frequencies and power levels you may transmit on. In India, LoRa operates at 865 to 867 MHz.

Transmit features are gated behind a TX-unlock toggle that resets off on every
boot. To report a security issue, see [SECURITY.md](SECURITY.md).

## Contributing

Contributions are welcome — the firmware is pre-hardware and there's plenty to
do. Start with [CONTRIBUTING.md](CONTRIBUTING.md), and please keep to the
[Code of Conduct](CODE_OF_CONDUCT.md). Checks run locally via `./scripts/ci.sh`;
this repository does not use GitHub Actions.

## License

Released under the [MIT License](LICENSE). Third-party libraries ported into the
firmware carry their own licenses, noted in [`docs/research/`](docs/research).

---

<div align="center">

**Designed by [Seedon D'Souza](https://github.com/seedon198)** · [hwdojo.com](https://www.hwdojo.com)

</div>
