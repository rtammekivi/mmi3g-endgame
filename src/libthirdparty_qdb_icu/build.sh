#!/usr/bin/env bash
set -euo pipefail
root=$(cd "$(dirname "$0")/../.." && pwd)
ifs=$root/firmware/3gh-k0257/0257_6---5th_3_MU9308_ifs-root_41
original=$ifs/mnt/ifs-root/usr/lib/libthirdparty_qdb_icu_3_5.so
src=$root/src/libthirdparty_qdb_icu
sdk=$("$root/tools/qnxsdk.sh")
out=${1:?usage: build.sh <outdir>}
bu=$BINUTILS_2_16_1
gcc=$GCC_3_4_4/gcc
as=("$bu/gas/as-new" -little)
ld=$bu/ld/ld-new
variant=(--defsym VARIANT_a=1 --defsym VARIANT_le=1 --defsym VARIANT_startup=1)
pic=(--defsym __PIC__=1)
cc=("$gcc/xgcc" -B"$gcc/" -x c -std=gnu99 -m4 -ml -fno-leading-underscore -nostdinc
    -I"$QNX_INCLUDE"
    -D__QNX__ -D__QNXNTO__ -D__unix__ -D__unix -D__ELF__ -D__SH__ -D__SH4__ -D__sh__ -D__LITTLEENDIAN__
    -D__EXT_QNX -D__EXT_POSIX1_198808 -D__EXT_POSIX1_199009 -D__EXT_POSIX1_199309
    -D__EXT_POSIX1_199506 -D__EXT_POSIX1_200112 -D__EXT_POSIX2 -D__EXT_XOPEN_EX
    -O2 -fPIC -fno-omit-frame-pointer -fno-builtin-strlen -fno-unit-at-a-time
    -falign-functions=1 -falign-jumps=1 -falign-loops=1 -falign-labels=1
    -fno-regmove -frename-registers -fno-gcse -fno-rerun-cse-after-loop -fno-strict-aliasing)

rm -rf "$out"
mkdir -p "$out"
cd "$out"
python3 -I "$root/tools/parkgen.py" "$original" "$root/layout/libthirdparty_qdb_icu.park" fw

for name in crti crtn crtbegin crtend; do
    sed '/__set_fpscr/d' "$sdk/$name.s" > $name.s
    "${as[@]}" "${pic[@]}" "${variant[@]}" --defsym SHARED=1 -o $name.o $name.s
done

stub() {
    local lib=$1 soname
    soname=$("$root/tools/sostub.py" --sizes-from "$root/layout/so/sdk2.sizes" "$lib" stub.s)
    "${as[@]}" -o stub.o stub.s
    "$ld" -EL -m shlelf_nto -shared -soname "$soname" -o "$soname" stub.o
}
stub "$root/layout/so/libthirdparty_icu_3_5.so"
stub "$root/layout/so/libecpp-ne.so.4"
stub "$root/layout/so/libc.so.2"

"${as[@]}" --isa=sh3e -o slog.o "$QNX_SLOG/slog-mux.s"

for name in collation convert; do
    "${cc[@]}" $([ $name = collation ] && echo -fno-cse-follow-jumps) -S -o $name.s "$src/$name.c"
    sed -i 's/^\t\.section\t\.data\.rel.*/\t.data/' $name.s
    python3 -I "$root/tools/splicefn.py" $name.s "$out/fw/asm"
    "${as[@]}" --isa=sh3e -o $name.o $name.s
done

"$ld" -EL -m shlelf_nto -shared -soname libthirdparty_qdb_icu_3_5.so -z now -z nocombreloc \
    -o libthirdparty_qdb_icu_3_5.elf \
    crti.o crtbegin.o collation.o convert.o \
    libthirdparty_icu_3_5.so libecpp-ne.so.4 libc.so.2 slog.o \
    crtend.o crtn.o

"$root/tools/qnx_info.py" --no-trim --load-paddr --paddr 0x091d1000 --size 0x46c2 \
    --usage-raw "$src/libthirdparty_qdb_icu.use" \
    --poke "$src/leftovers.txt" \
    libthirdparty_qdb_icu_3_5.elf libthirdparty_qdb_icu_3_5.so
