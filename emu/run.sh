#!/usr/bin/env bash
set -euo pipefail
cd "$(dirname "$0")/.."
ifs=${1:-out/build/fw/card/MU9308/ifs-root/41/default/ifs-root.ifs}
[ -f "$ifs" ] || ifs=fw/MU9308/ifs-root/41/default/ifs-root.ifs
flash=out/emu/flash.bin
if [ ! -f "$flash" ]; then
  mkdir -p out/emu
  nix develop -c python3 emu/mkflash.py fw/metainfo2.txt fw/MU9308 "$flash"
fi
qemu=$(nix build --no-link --print-out-paths .#qemu-mmi3g)/bin/qemu-system-sh4
exec "$qemu" -M mmi3g -kernel "$ifs" -drive if=pflash,format=raw,file="$flash" \
  -display none -serial null -serial mon:stdio "${@:2}"
