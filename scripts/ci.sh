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
