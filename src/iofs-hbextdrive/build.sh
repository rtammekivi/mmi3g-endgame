#!/usr/bin/env bash
set -euo pipefail
root=$(cd "$(dirname "$0")/../.." && pwd)
. "$root/tools/fw.sh" "${2:?usage: build.sh <outdir> <firmware>}"
fw_place mnt/ifs-root/lib/dll/iofs-hbextdrive.so
src=$root/src/iofs-hbextdrive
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

"${as[@]}" --isa=sh3e --no-pad-sections -o slog.o "$QNX_SLOG/slog.s"
mapfile -t redef < <("$root/tools/gotorder.py" "$src/iofs-hbextdrive.gotorder")
units=(driver hbextdrive device fsys)
for name in "${units[@]}"; do
    "$gcc/xgcc" -B"$gcc/" -m4 -ml -fno-leading-underscore -nostdinc -I"$QNX_INCLUDE" \
        -D__LANGUAGE_C -D_LANGUAGE_C -D__QNX__ -D__QNXNTO__ -D__unix__ -D__unix -D__ELF__ -D__SH__ -D__SH4__ \
        -D__sh__ -D__LITTLEENDIAN__ -O -fPIC -fno-delayed-branch -I"$src" -S -o $name.s "$src/$name.c"
    "${as[@]}" --isa=sh3e -o $name.o $name.s
    "$bu/binutils/objcopy" "${redef[@]}" $name.o
done

echo '{ global: iofs_module; local: *; };' > exports.ver
"$ld" -EL -m shlelf_nto -shared -soname iofs-hbextdrive.so -z now -z nocombreloc --version-script exports.ver \
    -o iofs-hbextdrive.elf crti.o crtbegin.o "${units[@]/%/.o}" libc.so.2 slog.o crtend.o crtn.o
"$root/tools/qnx_info.py" --usemsg --no-trim --paddr $fw_paddr --size $fw_size iofs-hbextdrive.elf iofs-hbextdrive.so \
    NAME=iofs-hbextdrive.so "DESCRIPTION=External MOST Drive Device Library" DATE=2009/01/12-11:02:50-EST \
    STATE=stable HOST=ccbuild USER=builder VERSION=12.7.14.2.K TAGID=2039@210807
