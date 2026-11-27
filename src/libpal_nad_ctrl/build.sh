#!/usr/bin/env bash
set -euo pipefail
root=$(cd "$(dirname "$0")/../.." && pwd)
ifs=$root/firmware/3gh-k0257/0257_6---5th_3_MU9308_ifs-root_41
original=$ifs/mnt/ifs-root/usr/lib/libpal_nad_ctrl.so
src=$root/src/libpal_nad_ctrl
sdk=$("$root/tools/qnxsdk.sh")
out=${1:?usage: build.sh <outdir>}
bu=$BINUTILS_2_16_1
gcc=$GCC_3_4_4/gcc
as=("$bu/gas/as-new" -little)
ld=$bu/ld/ld-new
variant=(--defsym VARIANT_a=1 --defsym VARIANT_le=1 --defsym VARIANT_startup=1)
pic=(--defsym __PIC__=1)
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

"$gcc/xgcc" -B"$gcc/" -m4 -ml -fno-leading-underscore -Os -fPIC -ffunction-sections -fno-gcse \
    -S -o libpal_nad_ctrl.s -I"$root/src/libpal_audio" "$src/libpal_nad_ctrl.c"
"${as[@]}" --isa=sh3e -o libpal_nad_ctrl.o libpal_nad_ctrl.s

cat > libpal_nad_ctrl.map <<'MAP'
VERSION {
    global:
        StarRec_PAL_NAD*;
    local:
        *;
};
MAP
"$ld" -EL -m shlelf_nto -shared -soname libpal_nad_ctrl.so -z now -z nocombreloc \
    --version-script libpal_nad_ctrl.map -o libpal_nad_ctrl.elf \
    crti.o crtbegin.o libpal_nad_ctrl.o libpal_core.so libm.so.2 libasound.so.2 libsocket.so.2 libgcc.a libc.so.2 \
    crtend.o crtn.o
"$root/tools/mkifs_strip.py" --paddr 0x08ece000 libpal_nad_ctrl.elf libpal_nad_ctrl.so
