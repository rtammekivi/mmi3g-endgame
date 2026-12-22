#!/usr/bin/env bash
set -euo pipefail
root=$(cd "$(dirname "$0")/../.." && pwd)
. "$root/tools/fw.sh" "${2:?usage: build.sh <outdir> <firmware>}"
fw_place mnt/ifs-root/usr/bin/mme-update
ifs=$root/firmware/${FW_TREE}ifs-root_41
original=$ifs/mnt/ifs-root/usr/bin/mme-update
src=$root/src/mme-update
sdk=$("$root/tools/qnxsdk.sh")
out=${1:?usage: build.sh <outdir> <firmware>}
bu=$BINUTILS_2_16_1
as=("$bu/gas/as-new" -little)
ld=$bu/ld/ld-new
g34=$GCC_3_4_4/gcc
g295=$GCC_2_95_3/gcc
inc=$QNX_INCLUDE

rm -rf "$out"
mkdir -p "$out"
cd "$out"

variant=(--defsym VARIANT_a=1 --defsym VARIANT_le=1 --defsym VARIANT_startup=1)
pic=(--defsym __PIC__=1)
sdk_obj() {
    local name=$1 abs=$2 note=$3
    shift 3
    if [ "$note" = nonote ]; then
        sed '/^\t\.section \.note,/{N;d}' "$sdk/$name.s" > "$name.s"
    else
        cp "$sdk/$name.s" "$name.s"
    fi
    "${as[@]}" "$@" -o "$name.o" "$name.s"
    if [ "$abs" = abs ]; then
        sh4-unknown-linux-gnu-objcopy --add-symbol '*ABS*=0,local' "$name.o"
    fi
}
sdk_obj crt1 abs nonote "${variant[@]}"
sdk_obj crti - note "${pic[@]}" "${variant[@]}"
sdk_obj crtn - note "${pic[@]}" "${variant[@]}"
sdk_obj crtbegin abs note "${pic[@]}" "${variant[@]}"
sdk_obj crtend abs note "${pic[@]}" "${variant[@]}"

qnxdefs=(-D__QNX__ -D__QNXNTO__ -D__unix__ -D__unix -D__ELF__ -D__SH__ -D__SH4__ -D__sh__ -D__LITTLEENDIAN__)
cflags=(-m4 -ml -fno-leading-underscore -nostdinc -I"$inc" -D__LANGUAGE_C -D_LANGUAGE_C "${qnxdefs[@]}")
mapfile -t bssorder < <("$root/tools/gotorder.py" "$src/mme-update.bssorder")
objs=()
for f in db options hblog linkmap main symlink sdcard usb; do
    "$g34/xgcc" -B"$g34/" "${cflags[@]}" -I"$src" -O0 -fomit-frame-pointer -S -o $f.s "$src/$f.c"
    "${as[@]}" --isa=sh4 -o $f.o $f.s
    sh4-unknown-linux-gnu-objcopy -R .comment -R .ident "${bssorder[@]}" $f.o
    objs+=($f.o)
done
for f in qdb_connect qdb printf; do
    "$g295/xgcc" -B"$g295/" "${cflags[@]}" -I"$root/src/qdb" -O1 -fno-function-cse -fno-delayed-branch \
        -S -o $f.s "$root/src/qdb/$f.c"
    "${as[@]}" --isa=sh4 -o $f.o $f.s
    sh4-unknown-linux-gnu-objcopy -R .comment -R .ident $f.o
    objs+=($f.o)
done

for f in sdivsi3_i4 set_fpscr; do
    "${as[@]}" --isa=sh4 --no-pad-sections --defsym L_$f=1 -o _$f.o "$sdk/lib1funcs-3.4.s"
    objs+=(_$f.o)
done
lgflags=(-m4 -ml -fno-leading-underscore -nostdinc -I"$root/src/ndr/libgcc" -I"$GCC_3_4_4_SRC/gcc"
         -I"$GCC_3_4_4_SRC/gcc/config" -I"$GCC_3_4_4_SRC/include" -isystem "$g34/ginclude" -I"$inc" "${qnxdefs[@]}"
         -DIN_GCC -DIN_LIBGCC2 -D__GCC_FLOAT_NOT_NEEDED -Dinhibit_libc -O2 -fno-delayed-branch -fno-regmove -w)
"$g34/xgcc" -B"$g34/" "${lgflags[@]}" -S -o divdi.s "$GCC_3_3_QNX_SRC/gcc/config/sh/divdi.c"
"${as[@]}" --isa=sh4 -o divdi.o divdi.s
objs+=(divdi.o)
for f in udivmoddi4 clz; do
    "$g34/xgcc" -B"$g34/" "${lgflags[@]}" -DL_$f -S -o _$f.s "$GCC_3_4_4_SRC/gcc/libgcc2.c"
    "${as[@]}" --isa=sh4 -o _$f.o _$f.s
    objs+=(_$f.o)
done
"${as[@]}" --isa=sh4 --no-pad-sections --defsym L_udivsi3_i4=1 -o _udivsi3_i4.o "$sdk/lib1funcs-3.4.s"
objs+=(_udivsi3_i4.o)

"$g295/xgcc" -B"$g295/" "${cflags[@]}" -O2 -fno-delayed-branch -msmallpools -S -o slog.s "$QNX_SLOG/slog.c"
"${as[@]}" --isa=sh4 --no-pad-sections -o slog.o slog.s

python3 "$root/tools/soshdr.py" --sizes-from "$original" "$ifs/proc/boot/libc.so.2" libc.so.2

"$ld" -EL -m shlelf_nto -dynamic-linker /usr/lib/ldqnx.so.2 -z now -z nocombreloc -o mme-update.elf \
    crt1.o crti.o crtbegin.o "${objs[@]}" libc.so.2 slog.o crtend.o crtn.o
python3 "$root/tools/qnx_info.py" --paddr $fw_paddr --size $fw_size --data-paddr --fill-bss \
    --no-final-newline --usage "$src/mme-update.use" mme-update.elf mme-update NAME=mme-update \
    DATE=2008/03/04_16-15-10_UTC HOST=OEKAP692 USER=NPatil PLABEL=PL_qnx_vdev-medialaunch_08102A QNX_VERSION=630 \
    QNX_LABEL=RL_qnx_os_630SP2_PSP10_08101A GCC_VERSION=3.4.4 CPU=sh
