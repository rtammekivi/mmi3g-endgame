#!/usr/bin/env bash
set -euo pipefail
cd "$(dirname "$0")/.."
ifs=${1:-out/build/fw/card/MU9308/ifs-root/41/default/ifs-root.ifs}
[ -f "$ifs" ] || ifs=fw/MU9308/ifs-root/41/default/ifs-root.ifs
flash=out/emu/flash.bin
if [ ! -f "$flash" ]; then
  mkdir -p out/emu
  rm -f out/emu/hdd.img
  nix develop -c python3 emu/mkflash.py fw/metainfo2.txt fw/MU9308 "$flash" efs-persist=fw/efs-persist.efs \
    efs-extended/sss/general=fw/sss/general
fi
hdd=out/emu/hdd.img
qemu=$(nix build --no-link --print-out-paths .#qemu-mmi3g)/bin/qemu-system-sh4
[ -f "$hdd" ] || nix develop -c python3 emu/mkhdd.py "$qemu" "$ifs" "$flash" "$hdd"
icount=${ICOUNT-shift=2,sleep=on}
exec "$qemu" -M mmi3g -kernel "$ifs" -drive if=pflash,format=raw,file="$flash" \
  -drive if=ide,bus=0,unit=0,media=cdrom -drive if=ide,bus=1,unit=1,format=raw,file="$hdd" \
  -display none -serial null -serial mon:stdio ${icount:+-icount "$icount"} "${@:2}"
