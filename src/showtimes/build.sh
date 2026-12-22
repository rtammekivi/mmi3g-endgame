#!/usr/bin/env bash
set -euo pipefail
root=$(cd "$(dirname "$0")/../.." && pwd)
. "$root/tools/fw.sh" "${2:?usage: build.sh <outdir> <firmware>}"
fw_place mnt/ifs-root/usr/sbin/showtimes
libc=$root/layout/so/libc.so.2
src=$root/src/showtimes
sdk=$("$root/tools/qnxsdk.sh")
out=${1:?usage: build.sh <outdir> <firmware>}
bu=$BINUTILS_2_16_1
ld=$BINUTILS_2_15/ld/ld-new
gcc295=$GCC_2_95_3/gcc
as=("$bu/gas/as-new" -little)
variant=(--defsym VARIANT_a=1 --defsym VARIANT_le=1 --defsym VARIANT_startup=1)
pic=(--defsym __PIC__=1)
rm -rf "$out"
mkdir -p "$out"
cd "$out"

sdk_obj() {
    local name=$1
    shift
    "${as[@]}" "$@" -o "$name.o" "$sdk/$name.s"
}
sdk_obj crt1 "${variant[@]}"
sdk_obj crti "${pic[@]}" "${variant[@]}"
sdk_obj crtn "${pic[@]}" "${variant[@]}"
sdk_obj crtbegin "${pic[@]}" "${variant[@]}"
sdk_obj crtend "${pic[@]}" "${variant[@]}"
sdk_obj libgcc1 --isa=sh4
sdk_obj _udivsi3_i4 --isa=sh4
"$bu/binutils/ar" rc libgcc.a libgcc1.o _udivsi3_i4.o

"$root/tools/sostub.py" --sizes-from "$root/layout/so/sdk1.sizes" "$libc" libc.s > /dev/null
"${as[@]}" -o libc.o libc.s
"$ld" -EL -m shlelf_nto -shared -soname libc.so.2 -o libc.so.2 libc.o

"$gcc295/xgcc" -B"$gcc295/" -m4 -ml -fno-leading-underscore -nostdinc -I"$QNX_INCLUDE" \
    -D__QNX__ -D__QNXNTO__ -D__unix__ -D__ELF__ -D__SH__ -D__SH4__ -D__sh__ -D__LITTLEENDIAN__ -O2 -S -o showtimes.s "$src/showtimes.c"
"${as[@]}" --isa=sh4 -o showtimes.o showtimes.s

"$ld" -EL -m shlelf_nto -dynamic-linker /usr/lib/ldqnx.so.2 -z now -z nocombreloc -s -o showtimes.ld \
    crti.o crt1.o crtbegin.o showtimes.o libgcc.a libc.so.2 crtend.o crtn.o
"$root/tools/qnx_info.py" --paddr $fw_paddr --size $fw_size --crlf --usage "$src/showtimes.c" showtimes.ld showtimes \
    NAME=showtimes DATE=2005/11/28_08-44-29_UTC HOST=OEKAP81W USER=JFelleisen PLABEL=PL_qnx_showtimes_05481A \
    QNX_VERSION=630 QNX_LABEL=RL_qnx_os_630SP2_PSP6_EFTDK110_05464A GCC_VERSION=2.95.3 CPU=sh
