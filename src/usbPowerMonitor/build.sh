#!/usr/bin/env bash
set -euo pipefail
root=$(cd "$(dirname "$0")/../.." && pwd)
original=$root/firmware/3gh-k0257/0257_6---5th_3_MU9308_ifs-root_41/mnt/ifs-root/usr/sbin/usbPowerMonitor
libc=$root/firmware/3gh-k0257/0257_6---5th_3_MU9308_ifs-root_41/proc/boot/libc.so.2
src=$root/src/usbPowerMonitor
sdk=$("$root/tools/qnxsdk.sh")
out=${1:?usage: build.sh <outdir>}
bu=$BINUTILS_2_16_1
ld=$bu/ld/ld-new
gcc344=$GCC_3_4_4/gcc
as=("$bu/gas/as-new" -little)
variant=(--defsym VARIANT_a=1 --defsym VARIANT_le=1 --defsym VARIANT_startup=1)
pic=(--defsym __PIC__=1)
rm -rf "$out"
mkdir -p "$out"
cd "$out"

add_abs() {
    sh4-unknown-linux-gnu-objcopy --add-symbol '*ABS*=0,local' "$@"
}

sdk_obj() {
    local name=$1 abs=$2 note=$3
    shift 3
    if [ "$note" = nonote ]; then
        sed '/^\t\.section \.note,/{N;d}' "$sdk/$name.s" > "$name.s"
    else
        cp "$sdk/$name.s" "$name.s"
    fi
    "${as[@]}" "$@" -o "$name.o" "$name.s"
    if [ "$abs" = abs ]; then
        add_abs "$name.o"
    fi
}
sdk_obj crt1 abs nonote "${variant[@]}"
sdk_obj crti - note "${pic[@]}" "${variant[@]}" --defsym SHARED=1
sdk_obj crtn - note "${pic[@]}" "${variant[@]}" --defsym SHARED=1
sdk_obj crtbegin abs note "${pic[@]}" "${variant[@]}" --defsym SHARED=1
sdk_obj crtend abs note "${pic[@]}" "${variant[@]}" --defsym SHARED=1
"${as[@]}" --isa=sh3e --defsym L_set_fpscr=1 -o _set_fpscr.o "$sdk/lib1funcs-3.4.s"
sh4-unknown-linux-gnu-objcopy --strip-symbol L_set_fpscr _set_fpscr.o
add_abs _set_fpscr.o
"$bu/binutils/ar" rc libgcc.a _set_fpscr.o
"${as[@]}" --isa=sh3e -o slog.o "$sdk/slog-1.17-nopic.s"

"$root/tools/sostub.py" --sizes-from "$original" --bss "$libc" libc.s > /dev/null
"${as[@]}" -o libc.o libc.s
"$ld" -EL -m shlelf_nto -shared -soname libc.so.2 -o libc.so.2 libc.o

mapfile -t redef < <("$root/tools/gotorder.py" "$src/usbPowerMonitor.bssorder")
units=(usbpower ocstatus ocmonitor options hblog main)
for name in "${units[@]}"; do
    "$gcc344/xgcc" -B"$gcc344/" -m4a -ml -fno-leading-underscore -O0 -fomit-frame-pointer \
        -I"$QNX_INCLUDE" -D__QNX__ -D__QNXNTO__ -D__SH__ -D__LITTLEENDIAN__ -D__unix__ \
        -D__ELF__ -S -o $name.s "$src/$name.c"
    "${as[@]}" --isa=sh4a -o $name.o $name.s
    sh4-unknown-linux-gnu-objcopy "${redef[@]}" $name.o
    add_abs $name.o
done

"$ld" -EL -m shlelf_nto -dynamic-linker /usr/lib/ldqnx.so.2 -z now -z nocombreloc -o usbPowerMonitor.ld \
    crti.o crt1.o crtbegin.o "${units[@]/%/.o}" libgcc.a libc.so.2 slog.o crtend.o crtn.o
"$root/tools/qnx_info.py" --paddr 0x093d6000 --size 0x6cbd --usage "$src/main.c" usbPowerMonitor.ld usbPowerMonitor \
    NAME=usbPowerMonitor DATE=2008/04/03_16-52-42_UTC HOST=OEKAN22R USER=NPatil \
    PLABEL=PL_qnx_usbPowerMonitor_08144A QNX_VERSION=632 QNX_LABEL=RL_qnx_os_632_PSP3_08134A GCC_VERSION=3.4.4 CPU=sh
