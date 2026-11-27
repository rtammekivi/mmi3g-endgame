#!/usr/bin/env bash
set -euo pipefail
root=$(cd "$(dirname "$0")/../.." && pwd)
ifs=$root/firmware/3gh-k0257/0257_6---5th_3_MU9308_ifs-root_41
original=$ifs/mnt/ifs-root/usr/lib/libparsercreator.so
src=$root/src/libparsercreator
sdk=$("$root/tools/qnxsdk.sh")
out=${1:?usage: build.sh <outdir>}
bu=$BINUTILS_2_16_1
gcc=$GCC_3_4_4/gcc
as=("$bu/gas/as-new" -little)
ld=$bu/ld/ld-new
variant=(--defsym VARIANT_a=1 --defsym VARIANT_le=1 --defsym VARIANT_startup=1)
pic=(--defsym __PIC__=1)
units=(gcfparse gcfstruct gcflexer gcfcreator gcflist gcfstring)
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
stub "$ifs/mnt/ifs-root/usr/lib/libsocket.so.2"
stub "$ifs/proc/boot/libc.so.2"
map=(--version-script pal_core.map)
stub "$ifs/mnt/ifs-root/usr/lib/libpal_core.so" --version-script pal_core.map

mapfile -t redef < <("$root/tools/gotorder.py" "$src/libparsercreator.gotorder")
objs=()
for name in "${units[@]}"; do
    [ -f "$src/$name.c" ] || continue
    "$gcc/xgcc" -B"$gcc/" -m4 -ml -fno-leading-underscore -nostdinc -I"$QNX_INCLUDE" \
        -D__LANGUAGE_C -D_LANGUAGE_C -D__QNX__ -D__QNXNTO__ -D__unix__ -D__unix -D__LITTLEENDIAN__ -D__SH__ \
        -Os -fPIC -ffunction-sections -fno-gcse -fno-unit-at-a-time -fno-zero-initialized-in-bss -fno-common \
        -S -o $name.s -I"$root/src/libpal_audio" "$src/$name.c"
    sed -i 's/^\t\.section\t\.data\.rel.*/\t.data/' $name.s
    "${as[@]}" --isa=sh3e -o $name.o $name.s
    "$bu/binutils/objcopy" "${redef[@]}" $name.o
    objs+=($name.o)
done

cat > libparsercreator.map <<'MAP'
VERSION {
    global:
        GCFParse_*;
        GCFStruct_*;
        GCFCreator_*;
    local:
        *;
};
MAP
"$ld" -EL -m shlelf_nto -shared -soname libparsercreator.so -z now -z nocombreloc \
    --version-script libparsercreator.map -o libparsercreator.elf \
    crti.o crtbegin.o "${objs[@]}" libpal_core.so libm.so.2 libasound.so.2 libsocket.so.2 libgcc.a libc.so.2 \
    crtend.o crtn.o
"$root/tools/mkifs_strip.py" --paddr 0x08ed1000 --size "$(stat -c %s "$original")" libparsercreator.elf libparsercreator.so
