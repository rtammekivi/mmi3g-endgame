#!/usr/bin/env bash
set -euo pipefail
cd "$(dirname "$0")/.."
fwdir=${FW:-out/build/fw/card}
[ -f "$fwdir/metainfo2.txt" ] || fwdir=fw
ifs=${1:-$fwdir/MU9308/ifs-root/41/default/ifs-root.ifs}
if [ "$fwdir" = fw ]; then flash=out/emu/flash.bin; else flash=out/emu/flash-card.bin; fi
if [ ! -f "$flash" ] || [ "$fwdir/MU9308/efs-system/41/default/efs-system.efs" -nt "$flash" ]; then
  mkdir -p out/emu
  [ -f "$flash" ] || rm -f out/emu/hdd.img
  nix develop -c python3 emu/mkflash.py "$fwdir/metainfo2.txt" "$fwdir/MU9308" "$flash" \
    efs-persist=fw/efs-persist.efs efs-extended/sss/general=fw/sss/general
fi
hdd=out/emu/hdd.img
qemu=$(nix build --no-link --print-out-paths .#qemu-mmi3g)/bin/qemu-system-sh4
[ -f "$hdd" ] || nix develop -c python3 emu/mkhdd.py "$qemu" "$ifs" "$flash" "$hdd"
icount=${ICOUNT-shift=2,sleep=on}
phone=()
if [ -n "${PHONE:-}" ]; then
  port=
  for d in /sys/bus/usb/devices/[0-9]*-*; do
    case $d in *:*) continue ;; esac
    n=${d##*/}
    if [ "$n" = "$PHONE" ] || [ "$(cat "$d/idVendor"):$(cat "$d/idProduct")" = "$PHONE" ]; then port=$n; break; fi
  done
  [ -n "$port" ] || { echo "PHONE=$PHONE: no such USB device" >&2; exit 1; }
  phone=(-device "usb-host,id=phone,bus=usb-bus.0,hostbus=${port%%-*},hostport=${port#*-}")
fi
exec "$qemu" -M mmi3g -kernel "$ifs" -drive if=pflash,format=raw,file="$flash" \
  -drive if=ide,bus=0,unit=0,media=cdrom -drive if=ide,bus=1,unit=1,format=raw,file="$hdd" \
  -display none -serial null -serial mon:stdio ${icount:+-icount "$icount"} "${phone[@]}" "${@:2}"
