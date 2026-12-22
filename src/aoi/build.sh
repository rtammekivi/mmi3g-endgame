#!/usr/bin/env bash
set -euo pipefail
root=$(cd "$(dirname "$0")/../.." && pwd)
. "$root/tools/fw.sh" "${2:?usage: build.sh <outdir> <firmware>}"
fw_place mnt/ifs-root/usr/lib/libaoi.so.1
src=$root/src/aoi
sdk=$("$root/tools/qnxsdk.sh")
out=${1:?usage: build.sh <outdir> <firmware>}
bu=$BINUTILS_2_16_1
ld=$BINUTILS_2_15/ld/ld-new
gcc=$GCC_2_95_3/gcc
as=("$bu/gas/as-new" -little)
variant=(--defsym VARIANT_a=1 --defsym VARIANT_le=1 --defsym VARIANT_startup=1)
pic=(--defsym __PIC__=1)
rm -rf "$out"
mkdir -p "$out"
cd "$out"

for name in crti crtbegin crtend; do
    sed '/__set_fpscr/d; /__dso_handle/d' "$sdk/$name.s" > $name.s
    "${as[@]}" --no-pad-sections "${pic[@]}" "${variant[@]}" --defsym SHARED=1 -o $name.o $name.s
done
"${as[@]}" "${pic[@]}" "${variant[@]}" -o crtn.o "$sdk/crtn.s"

"$root/tools/sostub.py" --sizes-from "$root/layout/so/sdk1.sizes" "$root/layout/so/libc.so.2" libc.s > /dev/null
"${as[@]}" -o libc.o libc.s
"$ld" -EL -m shlelf_nto -shared -soname libc.so.2 -o libc.so.2 libc.o

cc() {
    local name=$1
    "$gcc/xgcc" -B"$gcc/" -m4 -ml -fno-leading-underscore -nostdinc -I"$QNX_INCLUDE" \
        -D__LANGUAGE_C -D_LANGUAGE_C -D__QNX__ -D__QNXNTO__ -D__unix__ -D__unix -D__ELF__ -D__SH__ -D__SH4__ \
        -D__sh__ -D__LITTLEENDIAN__ -O2 -fPIC -fno-delayed-branch \
        -S -o $name.s "$src/$name.cc"
    "${as[@]}" --isa=sh3e -o $name.o $name.s
}
cc aoi
cc aoi_util
cc aoi_resources

"$ld" -EL -m shlelf_nto -shared -soname libaoi.so.1 -z now -z nocombreloc -o libaoi.elf \
    crti.o crtbegin.o aoi.o aoi_util.o aoi_resources.o libc.so.2 crtend.o crtn.o
"$root/tools/qnx_info.py" --usemsg --paddr $fw_paddr libaoi.elf libaoi.so.1 \
    NAME=libaoi.so "DESCRIPTION=libaoi addon interface system" DATE=2009/01/12-10:48:34-EST STATE=stable \
    HOST=ccbuild USER=builder VERSION=12.7.14.2.K TAGID=2039@210807
