#!/usr/bin/env bash
set -euo pipefail
root=$(cd "$(dirname "$0")/../.." && pwd)
ifs=$root/firmware/3gh-k0257/0257_6---5th_3_MU9308_ifs-root_41
original=$ifs/mnt/ifs-root/usr/lib/libpal_core.so
src=$root/src/libpal_core
sdk=$("$root/tools/qnxsdk.sh")
out=${1:?usage: build.sh <outdir>}
bu=$BINUTILS_2_16_1
gcc=$GCC_3_4_4/gcc
as=("$bu/gas/as-new" -little)
ld=$bu/ld/ld-new
variant=(--defsym VARIANT_a=1 --defsym VARIANT_le=1 --defsym VARIANT_startup=1)
pic=(--defsym __PIC__=1)
cc=("$gcc/xgcc" -B"$gcc/" -m4 -ml -fno-leading-underscore -nostdinc -I"$QNX_INCLUDE"
    -D__LANGUAGE_C -D_LANGUAGE_C -D__QNX__ -D__QNXNTO__ -D__unix__ -D__unix -D__LITTLEENDIAN__ -D__SH__
    -fno-omit-frame-pointer -falign-functions=1 -falign-jumps=1 -falign-labels=1 -falign-loops=1)
rm -rf "$out"
mkdir -p "$out"
cd "$out"

for name in crti crtn crtbegin crtend; do
    "${as[@]}" "${pic[@]}" "${variant[@]}" --defsym SHARED=1 -o $name.o "$sdk/$name.s"
done
"${as[@]}" --isa=sh3e "${pic[@]}" --defsym L_set_fpscr=1 -o _set_fpscr.o "$sdk/lib1funcs-3.4.s"
"$bu/binutils/ar" rc libgcc.a _set_fpscr.o

stub() {
    local lib=$1 soname
    shift
    soname=$("$root/tools/sostub.py" --sizes-from "$original" "$@" "$lib" stub.s)
    "${as[@]}" -o stub.o stub.s
    "$ld" -EL -m shlelf_nto -shared -soname "$soname" "${map[@]}" -o "$soname" stub.o
}
map=()
stub "$ifs/mnt/ifs-root/usr/lib/libasound.so.2"
stub "$ifs/mnt/ifs-root/usr/lib/libm.so.2"
stub "$ifs/proc/boot/libc.so.2"
map=(--version-script socket.map)
stub "$ifs/mnt/ifs-root/usr/lib/libsocket.so.2" --version-script socket.map

mapfile -t redef < <("$root/tools/gotorder.py" "$src/libpal_core.gotorder")
units=(libpal_core timer math pipe vsnprintf dll fft mapfile crc)
for name in "${units[@]}"; do
    "${cc[@]}" -Os -fPIC -ffunction-sections -fno-gcse -fno-unit-at-a-time -fno-zero-initialized-in-bss \
        -S -o $name.s "$src/$name.c"
    sed -i 's/^\t\.section\t\.data\.rel.*/\t.data/' $name.s
    "$root/tools/splicefn.py" $name.s "$src/asm"
    "${as[@]}" --isa=sh4 -o $name.o $name.s
    "$bu/binutils/objcopy" "${redef[@]}" $name.o
done
"${cc[@]}" -O2 -fno-regmove -frename-registers -fno-gcse -fno-defer-pop -S -o hbsystime.s "$src/hbsystime.c"
"$root/tools/splicefn.py" hbsystime.s "$src/asm"
"${as[@]}" --isa=sh4 -o hbsystime.o hbsystime.s

cat > libpal_core.map <<'MAP'
VERSION {
    global:
        StarRec_*;
        internStarRec_*;
        starRec_*;
    local:
        *;
};
MAP
"$ld" -EL -m shlelf_nto -shared -soname libpal_core.so -z now -z nocombreloc \
    --version-script libpal_core.map -o libpal_core.elf \
    crti.o crtbegin.o "${units[@]/%/.o}" libm.so.2 libsocket.so.2 hbsystime.o libasound.so.2 libgcc.a libc.so.2 \
    crtend.o crtn.o
"$root/tools/mkifs_strip.py" --paddr 0x08ec1000 --size "$(stat -c %s "$original")" libpal_core.elf libpal_core.so
