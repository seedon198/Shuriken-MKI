#!/usr/bin/env python3
"""Check shuriken_board_pins.h against the PCB netlist summary."""
import re
import sys
from pathlib import Path

root = Path(__file__).resolve().parent.parent
header = (root / "shuriken_board_pins.h").read_text()
netlist = (root / "shuriken_netlist.txt").read_text()


def block(ref):
    return re.search(rf"^{ref}\s.*?(?=\n\n)", netlist, re.M | re.S).group(0)


esp = {net: int(io) for io, net in re.findall(r"\(IO(\d+)\):(\w+)", block("U6"))}
esp.update(UART0_TX=43, UART0_RX=44)  # listed as TXD0 / RXD0
exp = {net: int(port) * 8 + int(bit)
       for port, bit, net in re.findall(r"\(P([01])([0-7])\):(\w+)", block("U7"))}
alias = {"WS2812": "WS2812_DIN"}

errors, count = [], 0
for prefix, name, value in re.findall(r"^#define (PIN|EXP)_(\w+)\s+(\d+)", header, re.M):
    table = esp if prefix == "PIN" else exp
    net = alias.get(name, name) if prefix == "PIN" else (name if name in exp else f"EXP_{name}")
    count += 1
    if table.get(net) != int(value):
        errors.append(f"{prefix}_{name}={value}, netlist says {table.get(net)}")

copy = root / "src/board/board_pins.h"
if copy.exists() and copy.read_text() != header:
    errors.append("src/board/board_pins.h differs from shuriken_board_pins.h")

if errors or not count:
    sys.exit("FAIL pins: " + ("; ".join(errors) or "no defines found"))
print(f"PASS pins ({count} defines match the netlist)")
