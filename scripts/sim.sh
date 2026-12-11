#!/usr/bin/env bash
# SHURIKEN desktop emulator helper.
#   scripts/sim.sh build          configure + build the simulator
#   scripts/sim.sh run            build, then open the interactive SDL window
#   scripts/sim.sh shot [out.png] build, then capture a headless screenshot (default: docs/screenshots/emulator-home.png)
set -euo pipefail
cd "$(dirname "$0")/.."
SIM=firmware/sim
BUILD=$SIM/build

build() {
  command -v cmake >/dev/null || { echo "FAIL: cmake not installed (brew install cmake sdl2)"; exit 1; }
  cmake -S "$SIM" -B "$BUILD" >/dev/null
  cmake --build "$BUILD" -j4 >/dev/null
  echo "PASS build: $BUILD/shuriken_sim"
}

case "${1:-build}" in
  build) build ;;
  run)   build; "$BUILD/shuriken_sim" ;;
  shot)
    build
    out="${2:-docs/screenshots/emulator-home.png}"
    mkdir -p "$(dirname "$out")"
    tmp="$(mktemp -t shuriken_shot).bmp"
    SDL_VIDEODRIVER=dummy "$BUILD/shuriken_sim" --screenshot "$tmp" --frames 30
    sips -s format png "$tmp" --out "$out" >/dev/null
    rm -f "$tmp"
    echo "PASS shot: $out"
    ;;
  *) echo "usage: scripts/sim.sh {build|run|shot [out.png]}"; exit 2 ;;
esac
