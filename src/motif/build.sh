#!/usr/bin/env bash
set -euo pipefail
root=$(cd "$(dirname "$0")/../.." && pwd)
original=$root/firmware/3gh-k0257/0257_6---5th_3_MU9308_efs-system_41/usr/bin/motif
libc=$root/firmware/3gh-k0257/0257_6---5th_3_MU9308_ifs-root_41/proc/boot/libc.so.2
lib=$root/firmware/3gh-k0257/0257_6---5th_3_MU9308_ifs-root_41/mnt/ifs-root
src=$root/src/motif
sdk=$("$root/tools/qnxsdk.sh")
inc=$QNX_INCLUDE
out=${1:?usage: build.sh <outdir>}
bu=$BINUTILS_2_16_1
gcc344=$GCC_3_4_4/gcc
as=("$bu/gas/as-new" -little)
ld=$bu/ld/ld-new
variant=(--defsym VARIANT_a=1 --defsym VARIANT_le=1 --defsym VARIANT_startup=1)
pic=(--defsym __PIC__=1)
qnxdefs=(-D__LANGUAGE_C -D_LANGUAGE_C -D__QNX__ -D__QNXNTO__ -D__unix__ -D__unix -D__ELF__ -D__SH__ -D__SH4__ -D__sh__
         -D__LITTLEENDIAN__)
rm -rf "$out"
mkdir -p "$out"
cd "$out"

sdk_obj() {
    local name=$1 abs=$2
    shift 2
    "${as[@]}" "$@" -o "$name.o" "$sdk/$name.s"
    if [ "$abs" = abs ]; then
        sh4-unknown-linux-gnu-objcopy --add-symbol '*ABS*=0,local' "$name.o"
    fi
}
sdk_obj crt1 abs "${variant[@]}"
sdk_obj crti - "${pic[@]}" "${variant[@]}" --defsym SHARED=1
sdk_obj crtn - "${pic[@]}" "${variant[@]}" --defsym SHARED=1
sdk_obj crtbegin abs "${pic[@]}" "${variant[@]}" --defsym SHARED=1
sdk_obj crtend abs "${pic[@]}" "${variant[@]}" --defsym SHARED=1
for f in sdivsi3_i4 set_fpscr; do
    "${as[@]}" --isa=sh4 --defsym L_$f=1 -o _$f.o "$sdk/lib1funcs-3.4.s"
    sh4-unknown-linux-gnu-objcopy --strip-symbol L_$f _$f.o
done
"$bu/binutils/ar" rc libgcc.a _sdivsi3_i4.o _set_fpscr.o

for so in "$lib/lib/libecpp-ne.so.4" "$libc"; do
    name=$(basename "$so")
    "$root/tools/sostub.py" --sizes-from "$original" "$so" "$name.s" > /dev/null
    "${as[@]}" -o "$name.o" "$name.s" 2> /dev/null
    "$ld" -EL -m shlelf_nto -shared -soname "$name" -o "$name" "$name.o"
done

objs=()
for name in motif proc_utils; do
    extra=()
    [ $name = motif ] && extra=(-fno-builtin-strlen)
    "$gcc344/xgcc" -B"$gcc344/" -m4 -ml -fno-leading-underscore -nostdinc -I"$inc" -I"$src" "${qnxdefs[@]}" \
        -Os -fno-strict-aliasing -fno-rerun-cse-after-loop "${extra[@]}" -S -o $name.s "$src/$name.c"
    "${as[@]}" --isa=sh4 -o $name.o $name.s
    objs+=($name.o)
done

"$ld" -EL -m shlelf_nto -dynamic-linker /usr/lib/ldqnx.so.2 -z now -z nocombreloc -s -o motif.ld \
    crt1.o crti.o crtbegin.o "${objs[@]}" libecpp-ne.so.4 libgcc.a libc.so.2 crtend.o crtn.o
"$root/tools/qnx_usemsg.py" --legacy --no-final-newline motif.ld motif "$src/motif.c" NAME=motif \
    DATE=2008-02-28WEST-15:51:53 TOOLBOX_VERSION=T08.02 QNX_VERSION=MOMENTICS_6_3_2 \
    'QNX_LABEL=D:\projects\SPOT\Spot_Trunk\Trunk\Toolbox_products\sh4-qnx-m632-3.4.4-osz-ntr-rel' \
    GCC_VERSION=3_4_4 CPU=SH4
