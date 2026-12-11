<div align="center">

```
███████╗██╗  ██╗██╗   ██╗██████╗ ██╗██╗  ██╗███████╗███╗   ██╗
██╔════╝██║  ██║██║   ██║██╔══██╗██║██║ ██╔╝██╔════╝████╗  ██║
███████╗███████║██║   ██║██████╔╝██║█████╔╝ █████╗  ██╔██╗ ██║
╚════██║██╔══██║██║   ██║██╔══██╗██║██╔═██╗ ██╔══╝  ██║╚██╗██║
███████║██║  ██║╚██████╔╝██║  ██║██║██║  ██╗███████╗██║ ╚████║
╚══════╝╚═╝  ╚═╝ ╚═════╝ ╚═╝  ╚═╝╚═╝╚═╝  ╚═╝╚══════╝╚═╝  ╚═══╝
                      Mk.I  //  rev 1.0
```

### 🥷 A throwing star for the airwaves, the size of a credit card 🥷

**Sub-GHz · LoRa · NFC · 2.4 GHz · IR · USB-C · microSD · blinkenlights**

![MCU](https://img.shields.io/badge/MCU-ESP32--S3-red?style=for-the-badge)
![Size](https://img.shields.io/badge/size-54×85.6mm-black?style=for-the-badge)
![PCB](https://img.shields.io/badge/PCB-4_layer-gold?style=for-the-badge)
![Warranty](https://img.shields.io/badge/warranty-VOID-critical?style=for-the-badge)

*`sudo make me a badge`*

</div>

> [!WARNING]
> **Status: the boards are on order and the firmware is not written yet.** Nothing here has been tested on real hardware.

<div align="center">

| Front | Back |
|:---:|:---:|
| <img src="hardware/SHURIKEN-MkI_3D_top_angle.png" width="400" alt="Front of the board"> | <img src="hardware/SHURIKEN-MkI_3D_bottom_angle.png" width="400" alt="Back of the board"> |
| *PRESS OK TO HACK* | *HACK THE PLANET!* |

</div>

---

## ⚔️ The arsenal

| | Weapon | Silicon | Range of mischief |
|:-:|---|---|---|
| 📡 | **Sub-GHz** | TI CC1101 + switched filter paths, SMA | 315 / 433 / 868 / 915 MHz |
| 🛰️ | **LoRa** | Seeed Wio-SX1262, chip antenna | 868 MHz |
| 💳 | **NFC / HF RFID** | ST25R3916 + coil etched into the PCB | 13.56 MHz |
| 🐝 | **2.4 GHz** | nRF24L01+ with PA/LNA | 2.400 to 2.525 GHz |
| 🔦 | **Infrared** | TSOP75438 in, 940 nm LED out | 38 kHz |
| 🖥️ | **Display** | 1.54" IPS, 240×240, ST7789V | your face |
| 🕹️ | **Controls** | 5-way stick, OK, BACK, RESET | your thumbs |
| 💾 | **Loot storage** | microSD | captures and dumps |
| 🌈 | **Feedback** | 3× WS2812B, buzzer, vibration motor | annoy the room |
| 🔌 | **Expansion** | 4 GPIO pads, UART, switchable 5 V | solder and pray |
| 🔋 | **Power** | LiPo charger, fuel gauge, hard power switch | unplugged |

## 🧠 Nervous system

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
> All four radios sleep behind one load switch. Drive `RF_EN` high and wait at least 5 ms before talking to any of them. Before cutting the rail, release the SPI pins so they don't back-power the chips.

## 🗺️ Roadmap to world domination

- [x] Design the board
- [x] Send it to the fab
- [ ] Hand-solder LoRa module, display and battery
- [ ] Boot, USB log, first blink
- [ ] I²C, buttons, display
- [ ] Buzzer, motor, LEDs, microSD
- [ ] Wake the radios
- [ ] IR capture and replay
- [ ] Sub-GHz, LoRa, NFC, 2.4 GHz apps
- [ ] GPIO and UART tools
- [ ] Hack the planet

## 📂 The scrolls

| Path | What it is |
|---|---|
| [`shuriken_board_pins.h`](shuriken_board_pins.h) | Every GPIO, expander bit and I²C address |
| [`shuriken_netlist.txt`](shuriken_netlist.txt) | Pin-to-net map from the routed PCB. **The source of truth** |
| [`hardware/`](hardware) | BOM, placement, Gerber, ODB++, Altium export, netlist, renders |
| [`scripts/`](scripts) | Local CI |

> [!CAUTION]
> The EasyEDA schematic is out of sync with the PCB. Don't take pin numbers from it.
> Use `SHURIKEN-MkI_BOM_v2.csv`; the older BOM has placeholder NFC parts.

## 🧪 Local CI

No GitHub Actions here. The dojo trains at home.

```sh
./scripts/ci.sh
```

It checks the pin header against the netlist, and builds the firmware once there is a `platformio.ini`.

## 🥚 Found on the silkscreen

```
There's no place like 127.0.0.1
I void warranties.
If you can read this, the screen fell off.
WARNING: contains RF. Handle with curiosity.
UNIT ____ / 10
```

## ⚖️ Don't be that ninja

Only poke at devices, cards and networks you own or have permission to test. Radio rules differ by country, so check which frequencies and power levels you may transmit on. In India, LoRa lives at 865 to 867 MHz.

---

<div align="center">

```
. ● .
. . ●
● ● ●
```

**Designed by [Seedon D'Souza](https://github.com/seedon198)** · [hwdojo.com](https://www.hwdojo.com)

</div>
