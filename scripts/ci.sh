#!/usr/bin/env bash
# Local CI. This repo does not use GitHub Actions.
set -euo pipefail
cd "$(dirname "$0")/.."

python3 scripts/check_pins.py

if [ -f platformio.ini ]; then
  command -v pio >/dev/null || { echo "FAIL build: PlatformIO (pio) not installed"; exit 1; }
  pio run
  echo "PASS build"
else
  echo "SKIP build (no platformio.ini yet)"
fi

# Desktop emulator: only verified when already configured, to keep pushes fast.
# Run scripts/sim.sh build once to opt in.
if [ -d firmware/sim/build ]; then
  cmake --build firmware/sim/build -j4 >/dev/null && echo "PASS sim build" || { echo "FAIL sim build"; exit 1; }
else
  echo "SKIP sim build (run scripts/sim.sh build to enable)"
fi
