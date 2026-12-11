# SHURIKEN Mk.I

Credit-card-sized hardware-hacking multi-tool badge built on the ESP32-S3.
Designed by Seedon D'Souza ([@seedon198](https://github.com/seedon198)), [hwdojo.com](https://www.hwdojo.com).

Firmware has not been started yet.

![Top](hardware/SHURIKEN-MkI_3D_top_angle.png)

## Contents

| Path | What it is |
|---|---|
| `shuriken_board_pins.h` | GPIO, I/O-expander and I²C address map |
| `shuriken_netlist.txt` | Pin-to-net summary from the routed PCB (the source of truth) |
| `hardware/` | BOM, placement, Gerber, ODB++, Altium export, netlist, renders |

The EasyEDA schematic is out of sync with the PCB, so do not take pin numbers from it.
Use `hardware/SHURIKEN-MkI_BOM_v2.csv`; the older BOM has placeholder NFC parts.

## Local CI

GitHub Actions is not used. Run the checks locally:

```sh
./scripts/ci.sh
```
