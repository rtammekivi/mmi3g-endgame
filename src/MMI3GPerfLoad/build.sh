#!/usr/bin/env bash
set -euo pipefail
root=$(cd "$(dirname "$0")/../.." && pwd)
. "$root/tools/fw.sh" "${2:?usage: build.sh <outdir> <firmware>}"
fw_place mnt/ifs-root/usr/bin/MMI3GPerfLoad
libc=$root/layout/so/libc.so.2
src=$root/src/MMI3GPerfLoad
sdk=$("$root/tools/qnxsdk.sh")
out=${1:?usage: build.sh <outdir> <firmware>}
bu=$BINUTILS_2_16_1
ld=$BINUTILS_2_15/ld/ld-new
gcc295=$GCC_2_95_3/gcc
as=("$bu/gas/as-new" -little)
variant=(--defsym VARIANT_a=1 --defsym VARIANT_le=1 --defsym VARIANT_startup=1)
pic=(--defsym __PIC__=1)
qnxdefs=(-D__LANGUAGE_C -D_LANGUAGE_C -D__QNX__ -D__QNXNTO__ -D__unix__ -D__unix -D__ELF__ -D__SH__ -D__SH4__ -D__sh__
         -D__LITTLEENDIAN__)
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
sdk_obj crti - note "${pic[@]}" "${variant[@]}"
sdk_obj crtn - note "${pic[@]}" "${variant[@]}"
sdk_obj crtbegin abs note "${pic[@]}" "${variant[@]}"
sdk_obj crtend abs note "${pic[@]}" "${variant[@]}"
for f in floatdidf floatdisf; do
    "$gcc295/xgcc" -B"$gcc295/" -m4 -ml -fno-leading-underscore -nostdinc -I"$QNX_INCLUDE" "${qnxdefs[@]}" \
        -I"$root/src/mme-becker/libgcc" -I"$GCC_2_95_QNX_SRC/gcc" -I"$GCC_2_95_QNX_SRC/gcc/config" \
        -I"$GCC_2_95_QNX_SRC/include" -D_PTHREADS -DIN_GCC -DIN_LIBGCC2 -D__GCC_FLOAT_NOT_NEEDED -Dinhibit_libc \
        -DL_$f -O2 -fno-delayed-branch -S -o _$f.s "$GCC_2_95_QNX_SRC/gcc/libgcc2.c"
    "${as[@]}" --isa=sh4 --no-pad-sections -o _$f.o _$f.s
done
sdk_obj _sdivsi3_i4 abs note --isa=sh4
sdk_obj libgcc1 abs note --isa=sh3e
sdk_obj divdi abs note --isa=sh3 --no-pad-sections
sdk_obj _udivmoddi4 abs note --isa=sh4 --no-pad-sections
sdk_obj _udivsi3_i4 abs note --isa=sh4
"$bu/binutils/ar" rc libgcc.a _floatdidf.o _floatdisf.o _sdivsi3_i4.o libgcc1.o divdi.o _udivmoddi4.o _udivsi3_i4.o
"${as[@]}" --isa=sh3e --no-pad-sections -o slog.o "$sdk/slog-nopic.s"

"$root/tools/sostub.py" --sizes-from "$root/layout/so/sdk1.sizes" "$libc" libc.s > /dev/null
"${as[@]}" -o libc.o libc.s
"$ld" -EL -m shlelf_nto -shared -soname libc.so.2 -o libc.so.2 libc.o

"$gcc295/xgcc" -B"$gcc295/" -m4 -ml -fno-leading-underscore -nostdinc -I"$QNX_INCLUDE" "${qnxdefs[@]}" -O0 \
    -S -o MMI3GPerfLoad.s "$src/MMI3GPerfLoad.c"
"${as[@]}" --isa=sh4 -o MMI3GPerfLoad.o MMI3GPerfLoad.s
sh4-unknown-linux-gnu-objcopy --add-symbol '*ABS*=0,local' MMI3GPerfLoad.o

"$ld" -EL -m shlelf_nto -dynamic-linker /usr/lib/ldqnx.so.2 -z now -z nocombreloc -o MMI3GPerfLoad.ld \
    crti.o crt1.o crtbegin.o MMI3GPerfLoad.o libgcc.a libc.so.2 slog.o crtend.o crtn.o
"$root/tools/qnx_info.py" --usemsg --pack --note-size 0x54 --paddr $fw_paddr --size $fw_size \
    --usage-raw "$src/MMI3GPerfLoad.use" MMI3GPerfLoad.ld MMI3GPerfLoad \
    NAME=MMI3GPerfLoad "DESCRIPTION=MMI3G Project Specific Tool" DATE=2005/11/24-09:29:43-WEST STATE=Experimental \
    HOST=OEHEP005 USER=jschuler
