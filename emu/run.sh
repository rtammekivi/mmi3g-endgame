#!/usr/bin/env bash
set -euo pipefail
cd "$(dirname "$0")/.."
fw_id= fwdir= FW=${FW:-}
if [ -n "${1:-}" ] && [ -f "layout/$1.fw" ]; then
  fw_id=$1
  shift
elif [ -n "$FW" ] && [ -f "layout/$FW.fw" ]; then
  fw_id=$FW
elif [ -n "$FW" ]; then
  fwdir=$FW
  for d in layout/*.fw; do
    if (. "$d" && [ -d "$fwdir/$FW_MU" ]); then fw_id=$(basename "$d" .fw); fi
  done
  [ -n "$fw_id" ] || { echo "FW=$FW: neither a firmware (layout/*.fw) nor a firmware directory" >&2; exit 1; }
elif [ -t 0 ]; then
  ids=(hnav bnav)
  echo "Which firmware?"
  for i in "${!ids[@]}"; do
    (. "layout/${ids[i]}.fw"
    src=stock
    [ ! -f "$FW_OUT/fw/card/metainfo2.txt" ] || src="built card"
    case $FW_MACHINE in mmi3g-basic) model="MMI 3G Basic" ;; *) model="MMI 3G High" ;; esac
    printf '  %d) %s  %-20s %-13s %s\n' $((i + 1)) "${ids[i]}" "$FW_NAME" "$model" "$src")
  done
  while [ -z "$fw_id" ]; do
    read -rp "Choice: " n || exit 1
    case $n in 1 | hnav) fw_id=hnav ;; 2 | bnav) fw_id=bnav ;; esac
  done
else
  echo "name the firmware: emu/run.sh hnav|bnav [ifs]" >&2
  exit 1
fi
[ -z "${1:-}" ] || [ -f "$1" ] || { echo "$1: neither a firmware (hnav, bnav) nor an ifs file" >&2; exit 1; }
. "layout/$fw_id.fw"
[ -d "$FW_PKG_LINK/sss/general" ] || nix build --out-link "$FW_PKG_LINK" ".#$FW_PKG_ATTR"
if [ -z "$fwdir" ]; then
  fwdir=$FW_OUT/fw/card
  [ -f "$fwdir/metainfo2.txt" ] || fwdir=$FW_PKG_LINK
fi
emu=out/emu-$fw_id
ifs=${1:-$fwdir/$FW_MU/ifs-root/41/default/ifs-root.ifs}
boot=(${1:+-kernel "$1"})
if [ "$fwdir" = "$FW_PKG_LINK" ]; then flash=$emu/flash.bin; else flash=$emu/flash-card.bin; fi
secsi=${flash%.bin}.secsi
echo "$fw_id: $FW_NAME from $fwdir" >&2
qemu=$(nix build --no-link --print-out-paths .#qemu-mmi3g)/bin/qemu-system-sh4
if [ ! -f "$flash" ] || [ ! -f "$secsi" ] || [ "$fwdir/$FW_MU/efs-system/41/default/efs-system.efs" -nt "$flash" ]; then
  mkdir -p "$emu"
  [ -f "$flash" ] || rm -f "$emu/hdd.img"
  extra=("efs-extended/sss/general=$FW_PKG_LINK/sss/general")
  [ ! -f "$FW_PKG_LINK/efs-persist.efs" ] || extra+=("efs-persist=$FW_PKG_LINK/efs-persist.efs")
  nix develop -c python3 emu/mkflash.py "$fwdir/metainfo2.txt" "$fwdir/$FW_MU" "$emu/new.bin" "${extra[@]}"
  [ "$FW_MACHINE" != mmi3g-basic ] || nix develop -c python3 emu/mkhdd.py --basic "$qemu" "$emu/new.bin"
  mv "$emu/new.secsi" "$secsi"
  mv "$emu/new.bin" "$flash"
fi
hdd=
if [ "$FW_MACHINE" = mmi3g ] && [ ! -f "${hdd:=$emu/hdd.img}" ]; then
  speech=$(nix build --no-link --print-out-paths .#emu-speech 2>/dev/null)/speech.iso || speech=
  nix develop -c python3 emu/mkhdd.py "$qemu" "$ifs" "$flash" "$hdd" ${speech:+"$speech"}
fi
case ${ICOUNT:-1} in 0) ICOUNT= ;; 1) ICOUNT=shift=2,sleep=on ;; esac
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
display=(-display none)
if [ -n "${PANEL:-}" ]; then
  panel=$(nix build --no-link --print-out-paths .#emu-panel)/bin/emu-panel
  car=b8
  for a in "${@:2}"; do
    case $a in *mmi3g-fpga.car=*) car=${a##*mmi3g-fpga.car=} ;; esac
  done
  opts=(-q "$emu/ioc.sock" --pid $$ --car "$car")
  case $PANEL in 1) ;; *) opts+=(--layout "$PANEL") ;; esac
  [ "$FW_MACHINE" != mmi3g-basic ] || opts+=(--no-joystick)
  rm -f "$emu/ioc.sock"
  "$panel" "${opts[@]}" </dev/null &
  display=(-display gtk,show-cursor=on -chardev "socket,id=ioc,path=$emu/ioc.sock,server=on,wait=off")
fi
exec "$qemu" -M "$FW_MACHINE" "${boot[@]}" -drive if=pflash,format=raw,file="$flash" -global mmi3g-pflash.secsi="$secsi" \
  -drive if=ide,bus=0,unit=0,media=cdrom ${hdd:+-drive if=ide,bus=1,unit=1,format=raw,file="$hdd"} \
  ${SD:+-drive if=sd,index=0,format=raw,file="$SD"} \
  "${display[@]}" -serial null -serial mon:stdio ${ICOUNT:+-icount "$ICOUNT"} "${phone[@]}" "${@:2}"
