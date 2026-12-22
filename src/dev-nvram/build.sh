#!/usr/bin/env bash
set -euo pipefail
root=$(cd "$(dirname "$0")/../.." && pwd)
. "$root/tools/fw.sh" "${2:?usage: build.sh <outdir> <firmware>}"
fw_place mnt/ifs-root/usr/bin/dev-nvram
src=$root/src/dev-nvram
sdk=$("$root/tools/qnxsdk.sh")
out=${1:?usage: build.sh <outdir> <firmware>}
bu=$BINUTILS_2_16_1
ld=$BINUTILS_2_15/ld/ld-new
gcc=$GCC_3_4_4/gcc
as=("$bu/gas/as-new" -little)
variant=(--defsym VARIANT_a=1 --defsym VARIANT_le=1 --defsym VARIANT_startup=1)
pic=(--defsym __PIC__=1)
rm -rf "$out"
mkdir -p "$out"
cd "$out"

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
sdk_obj crti - note "${pic[@]}" "${variant[@]}" --defsym SHARED=1
sdk_obj crtn - note "${pic[@]}" "${variant[@]}" --defsym SHARED=1
sdk_obj crtbegin abs note "${pic[@]}" "${variant[@]}" --defsym SHARED=1
sdk_obj crtend abs note "${pic[@]}" "${variant[@]}" --defsym SHARED=1
"${as[@]}" --isa=sh4a -o slog.o "$sdk/slog-1.17-nopic.s"

qnxdefs=(-D__QNX__ -D__QNXNTO__ -D__unix__ -D__unix -D__ELF__ -D__SH__ -D__SH4__ -D__sh__ -D__LITTLEENDIAN__)
libgcc=()
for f in set_fpscr udivsi3_i4; do
    "${as[@]}" --isa=sh4a --defsym L_$f=1 -o _$f.o "$sdk/lib1funcs-3.4.s"
    sh4-unknown-linux-gnu-objcopy --strip-symbol L_$f _$f.o
    libgcc+=(_$f.o)
done
lgflags=(-m4 -ml -fno-leading-underscore -nostdinc -I"$root/src/ndr/libgcc" -I"$GCC_3_4_4_SRC/gcc"
         -I"$GCC_3_4_4_SRC/gcc/config" -I"$GCC_3_4_4_SRC/include" -isystem "$gcc/ginclude" -I"$QNX_INCLUDE"
         "${qnxdefs[@]}" -DIN_GCC -DIN_LIBGCC2 -D__GCC_FLOAT_NOT_NEEDED -Dinhibit_libc -O2 -fno-delayed-branch
         -fno-regmove -w)
"$gcc/xgcc" -B"$gcc/" "${lgflags[@]}" -S -o divdi.s "$GCC_3_3_QNX_SRC/gcc/config/sh/divdi.c"
for f in udivmoddi4 clz; do
    "$gcc/xgcc" -B"$gcc/" "${lgflags[@]}" -DL_$f -S -o _$f.s "$GCC_3_4_4_SRC/gcc/libgcc2.c"
done
for f in divdi _udivmoddi4 _clz; do
    "${as[@]}" --isa=sh4a -o $f.o $f.s
    libgcc+=($f.o)
done
"$bu/binutils/ar" rc libgcc.a "${libgcc[@]}"

tac "$root/layout/so/libc.so.2" > libc.txt
"$root/tools/sostub.py" --sizes-from "$root/layout/dev-nvram.imports" libc.txt libc.s > /dev/null
"${as[@]}" -o libc.o libc.s
"$ld" -EL -m shlelf_nto -shared -soname libc.so.2 -o libc.so.2 libc.o

cc() {
    local name=$1 merge=()
    [ $name = dev-nvram ] && merge=(--empty)
    shift
    "$gcc/xgcc" -B"$gcc/" -m4a -ml -fno-leading-underscore -nostdinc -I"$QNX_INCLUDE" -D__LANGUAGE_C \
        -D_LANGUAGE_C "${qnxdefs[@]}" -O2 -fno-regmove -fno-delayed-branch "$@" -S -o $name.s "$src/$name.c"
    python3 -I "$root/tools/mergestr.py" "${merge[@]}" $name.s
    "${as[@]}" --isa=sh4a -o $name.o $name.s
}
cc dev-nvram -fno-unit-at-a-time
cc info
cc selfrefresh

"$ld" -EL -m shlelf_nto -dynamic-linker /usr/lib/ldqnx.so.2 -z now -z nocombreloc -o dev-nvram.ld \
    crti.o crt1.o crtbegin.o dev-nvram.o info.o selfrefresh.o libgcc.a libc.so.2 slog.o crtend.o crtn.o
"$root/tools/qnx_info.py" --paddr $fw_paddr --size $fw_size --fill-bss --data-paddr --e-flags 0x11 \
    --usage "$src/dev-nvram.use" dev-nvram.ld dev-nvram \
    NAME=dev-nvram DATE=2007/06/01_15-44-08_UTC HOST=OEKAN238 USER=JFelleisen PLABEL=PL_qnx_dev-nvram_07225A \
    QNX_VERSION=632 QNX_LABEL=RL_qnx_os_632_PSP2b_06311A GCC_VERSION=3.4.4 CPU=sh
