#!/usr/bin/env bash
set -euo pipefail
root=$(cd "$(dirname "$0")/../.." && pwd)
ifs=$root/firmware/3gh-k0257/0257_6---5th_3_MU9308_ifs-root_41
original=$ifs/mnt/ifs-root/usr/lib/libmldr.so
sdk=$("$root/tools/qnxsdk.sh")
out=${1:?usage: build.sh <outdir>}
src=$root/src/libmldr
bu=$BINUTILS_2_16_1
ld=$bu/ld/ld-new
gcc=$GCC_3_4_4/gcc
as=("$bu/gas/as-new" -little)
variant=(--defsym VARIANT_a=1 --defsym VARIANT_le=1 --defsym VARIANT_startup=1)
pic=(--defsym __PIC__=1)
units=(
    camctrl
    rawatapictrl
    AtapiCtrl
    drive_generic
    drive_fujitsu
    drive_shinwa
    drive_philips
    drive_philips_dvdm5
    drive_matsushita
    mldr
)
rm -rf "$out"
mkdir -p "$out"
cd "$out"

for name in crti crtn crtbegin crtend; do
    sed '/__set_fpscr/d' "$sdk/$name.s" > $name.s
    "${as[@]}" "${pic[@]}" "${variant[@]}" --defsym SHARED=1 -o $name.o $name.s
done
"${as[@]}" --isa=sh4 -o _sdivsi3_i4.o "$sdk/_sdivsi3_i4.s"
"${as[@]}" --isa=sh4 -o _udivsi3_i4.o "$sdk/_udivsi3_i4.s"
"$bu/binutils/ar" rc libgcc.a _sdivsi3_i4.o _udivsi3_i4.o

stub() {
    local lib=$1 soname
    soname=$("$root/tools/sostub.py" --sizes-from "$original" "$lib" stub.s)
    "${as[@]}" -o stub.o stub.s
    "$ld" -EL -m shlelf_nto -shared -soname "$soname" -o "$soname" stub.o
}
stub "$ifs/mnt/ifs-root/usr/lib/libsocket.so.2"
stub "$ifs/mnt/ifs-root/lib/libecpp-ne.so.4"
stub "$ifs/proc/boot/libc.so.2"

"${as[@]}" --isa=sh3e -o slog.o "$QNX_SLOG/slog-mux.s"
for name in "${units[@]}"; do
    "$gcc/xgcc" -B"$gcc/" -m4 -ml -fno-leading-underscore -nostdinc -I"$QNX_INCLUDE" \
        -D__LANGUAGE_C -D_LANGUAGE_C -D__QNX__ -D__QNXNTO__ -D__unix__ -D__unix -D__ELF__ -D__SH__ -D__SH4__ \
        -D__sh__ -D__LITTLEENDIAN__ -Os -fPIC -fno-rerun-cse-after-loop -fno-unit-at-a-time -fno-crossjumping \
        -fno-strict-aliasing -I"$src" -S -o $name.s "$src/$name.c"
    sed -i 's/^\t\.section\t\.data\.rel.*/\t.data/' $name.s
    "${as[@]}" --isa=sh4 -o $name.o $name.s
done

"$ld" -EL -m shlelf_nto -shared -soname libmldr.so -z now -z nocombreloc -o libmldr.elf \
    crti.o crtbegin.o "${units[@]/%/.o}" libsocket.so.2 libecpp-ne.so.4 libgcc.a libc.so.2 slog.o crtend.o crtn.o
"$root/tools/mkifs_strip.py" --paddr 0x08e66000 --size "$(stat -c %s "$original")" libmldr.elf libmldr.so
