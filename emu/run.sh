#!/usr/bin/env bash
set -euo pipefail
cd "$(dirname "$0")/.."
fwdir=${FW:-out/build/fw/card}
[ -f "$fwdir/metainfo2.txt" ] || fwdir=fw
ifs=${1:-$fwdir/MU9308/ifs-root/41/default/ifs-root.ifs}
boot=(${1:+-kernel "$1"})
if [ "$fwdir" = fw ]; then flash=out/emu/flash.bin; else flash=out/emu/flash-card.bin; fi
secsi=${flash%.bin}.secsi
if [ ! -f "$flash" ] || [ ! -f "$secsi" ] || [ "$fwdir/MU9308/efs-system/41/default/efs-system.efs" -nt "$flash" ]; then
  mkdir -p out/emu
  [ -f "$flash" ] || rm -f out/emu/hdd.img
  nix develop -c python3 emu/mkflash.py "$fwdir/metainfo2.txt" "$fwdir/MU9308" "$flash" \
    efs-persist=fw/efs-persist.efs efs-extended/sss/general=fw/sss/general
fi
hdd=out/emu/hdd.img
qemu=$(nix build --no-link --print-out-paths .#qemu-mmi3g)/bin/qemu-system-sh4
if [ ! -f "$hdd" ]; then
  speech=$(nix build --no-link --print-out-paths .#emu-speech 2>/dev/null)/speech.iso || speech=
  nix develop -c python3 emu/mkhdd.py "$qemu" "$ifs" "$flash" "$hdd" ${speech:+"$speech"}
fi
if [ -z "${ICOUNT+x}" ]; then
  read -r load _ < /proc/loadavg
  if [ $(( $(nproc) - ${load%%.*} )) -lt 3 ]; then
    ICOUNT=1
    echo "run.sh: host load $load on $(nproc) threads, using icount (ICOUNT=0 to force real time)" >&2
  fi
fi
case ${ICOUNT:-0} in 0) ICOUNT= ;; 1) ICOUNT=shift=2,sleep=on ;; esac
phone=()
if [ -n "${PHONE:-}" ]; then
  port=
  case $PHONE in [0-9]*-[0-9]*) port=$PHONE ;; esac
  [ -n "$port" ] || for d in /sys/bus/usb/devices/[0-9]*-*; do
    case $d in *:*) continue ;; esac
    n=${d##*/}
    if [ "$n" = "$PHONE" ] || [ "$(cat "$d/idVendor"):$(cat "$d/idProduct")" = "$PHONE" ]; then port=$n; break; fi
  done
  [ -n "$port" ] || { echo "PHONE=$PHONE: no such USB device" >&2; exit 1; }
  phone=(-device "usb-host,id=phone,bus=usb-bus.0,hostbus=${port%%-*},hostport=${port#*-},guest-reset=false")
fi
exec "$qemu" -M mmi3g "${boot[@]}" -drive if=pflash,format=raw,file="$flash" -global mmi3g-pflash.secsi="$secsi" \
  -drive if=ide,bus=0,unit=0,media=cdrom -drive if=ide,bus=1,unit=1,format=raw,file="$hdd" \
  ${SD:+-drive if=sd,index=0,format=raw,file="$SD"} \
  -display none -serial null -serial mon:stdio ${ICOUNT:+-icount "$ICOUNT"} "${phone[@]}" "${@:2}"
