#!/usr/bin/env bash
set -euo pipefail
root=$(cd "$(dirname "$0")/../.." && pwd)
ifs=$root/firmware/3gh-k0257/0257_6---5th_3_MU9308_ifs-root_41
original=$ifs/mnt/ifs-root/usr/lib/libmmap.so.1
src=$root/src/libmmap
sdk=$("$root/tools/qnxsdk.sh")
out=${1:?usage: build.sh <outdir>}
bu=$BINUTILS_2_16_1
ld=$BINUTILS_2_15/ld/ld-new
gcc295=$GCC_2_95_3/gcc
as=("$bu/gas/as-new" -little)
variant=(--defsym VARIANT_a=1 --defsym VARIANT_le=1 --defsym VARIANT_startup=1)
pic=(--defsym __PIC__=1)
rm -rf "$out"
mkdir -p "$out"
cd "$out"

for name in crti crtn crtbegin crtend; do
    sed '/__set_fpscr/d' "$sdk/$name.s" > $name.s
    "${as[@]}" "${pic[@]}" "${variant[@]}" --defsym SHARED=1 -o $name.o $name.s
done

"$root/tools/sostub.py" --sizes-from "$original" "$ifs/proc/boot/libc.so.2" libc.s > /dev/null
"${as[@]}" -o libc.o libc.s
"$ld" -EL -m shlelf_nto -shared -soname libc.so.2 -o libc.so.2 libc.o

"$gcc295/xgcc" -B"$gcc295/" -m4 -ml -fno-leading-underscore -fPIC -O -fno-delayed-branch -fno-function-cse \
    -S -o libmmap.s "$src/libmmap.c"
"${as[@]}" -o libmmap.o libmmap.s

"$ld" -EL -m shlelf_nto -shared -soname libmmap.so.1 -z now -z nocombreloc -o libmmap.elf \
    crti.o crtbegin.o libmmap.o libc.so.2 crtend.o crtn.o
"$root/tools/mkifs_strip.py" --paddr 0x08e72000 libmmap.elf libmmap.so.1
