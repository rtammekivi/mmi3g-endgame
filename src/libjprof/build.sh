#!/usr/bin/env bash
set -euo pipefail
root=$(cd "$(dirname "$0")/../.." && pwd)
ifs=$root/firmware/3gh-k0257/0257_6---5th_3_MU9308_ifs-root_41
original=$ifs/mnt/ifs-root/lsd/libjprof.so.1
src=$root/src/libjprof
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

for name in crti crtbegin crtend; do
    sed '/__set_fpscr/d; /__dso_handle/d' "$sdk/$name.s" > $name.s
    "${as[@]}" --no-pad-sections "${pic[@]}" "${variant[@]}" --defsym SHARED=1 -o $name.o $name.s
done
"${as[@]}" "${pic[@]}" "${variant[@]}" -o crtn.o "$sdk/crtn.s"

"$root/tools/sostub.py" --sizes-from "$original" "$ifs/proc/boot/libc.so.2" libc.s > /dev/null
"${as[@]}" -o libc.o libc.s
"$ld" -EL -m shlelf_nto -shared -soname libc.so.2 -o libc.so.2 libc.o

"$gcc295/xgcc" -B"$gcc295/" -m4 -ml -fno-leading-underscore -fPIC -O -fno-delayed-branch -fno-function-cse \
    -S -o jprof.s "$src/jprof.c"
"${as[@]}" -o jprof.o jprof.s
"${as[@]}" --isa=sh3e --no-pad-sections -o slog.o "$QNX_SLOG/slog.s"

"$ld" -EL -m shlelf_nto -shared -soname libjprof.so.1 -z now -z nocombreloc -o libjprof.elf \
    crti.o crtbegin.o jprof.o libc.so.2 slog.o crtend.o crtn.o
"$root/tools/mkifs_strip.py" --paddr 0x097a8000 libjprof.elf libjprof.so.1
