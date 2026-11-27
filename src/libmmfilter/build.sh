#!/usr/bin/env bash
set -euo pipefail
root=$(cd "$(dirname "$0")/../.." && pwd)
ifs=$root/firmware/3gh-k0257/0257_6---5th_3_MU9308_ifs-root_41
original=$ifs/mnt/ifs-root/usr/lib/libmmfilter.so.1
src=$root/src/libmmfilter
sdk=$("$root/tools/qnxsdk.sh")
out=${1:?usage: build.sh <outdir>}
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

for lib in "$ifs/mnt/ifs-root/usr/lib/libaoi.so.1" "$ifs/proc/boot/libc.so.2"; do
    name=$(basename "$lib")
    "$root/tools/sostub.py" --sizes-from "$original" "$lib" ${name%%.so*}.s > /dev/null
    "${as[@]}" -o ${name%%.so*}.o ${name%%.so*}.s
    "$ld" -EL -m shlelf_nto -shared -soname $name -o $name ${name%%.so*}.o
done

"${as[@]}" --no-pad-sections -o _movstr_i4.o "$sdk/_movstr_i4.s"
"$bu/binutils/ar" rc libgcc.a _movstr_i4.o

objs=()
cc() {
    local file=$1 name
    name=$(basename "${file%.c}")
    "$gcc/xgcc" -B"$gcc/" -m4 -ml -fno-leading-underscore -nostdinc -I"$QNX_INCLUDE" \
        -D__LANGUAGE_C -D_LANGUAGE_C -D__QNX__ -D__QNXNTO__ -D__unix__ -D__unix -D__ELF__ -D__SH__ -D__SH4__ \
        -D__sh__ -D__LITTLEENDIAN__ -O2 -fPIC -fno-delayed-branch -S -o $name.s "$file"
    "${as[@]}" -o $name.o $name.s
    objs+=($name.o)
}
cc "$src/accept_verify_output_formats.c"
cc "$root/src/mmf/mmf.c"
cc "$root/src/mmf/mmf_mra.c"
cc "$src/mmc_passive.c"
cc "$root/src/mmf/mmf_single.c"

"$ld" -EL -m shlelf_nto -shared -soname libmmfilter.so.1 -z now -z nocombreloc -o libmmfilter.elf \
    crti.o crtbegin.o "${objs[@]}" libaoi.so.1 libgcc.a libc.so.2 crtend.o crtn.o
"$root/tools/qnx_info.py" --usemsg --paddr 0x08e7e000 libmmfilter.elf libmmfilter.so.1 \
    NAME=libmmfilter.so "DESCRIPTION=Support library for multimedia filters." DATE=2009/01/12-10:52:16-EST \
    STATE=stable HOST=ccbuild USER=builder VERSION=12.7.14.2.K TAGID=2039@210807
