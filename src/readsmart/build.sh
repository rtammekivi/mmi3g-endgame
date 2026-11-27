#!/usr/bin/env bash
set -euo pipefail
root=$(cd "$(dirname "$0")/../.." && pwd)
original=$root/firmware/3gh-k0257/0257_6---5th_3_MU9308_ifs-root_41/mnt/ifs-root/usr/bin/readsmart
libc=$root/firmware/3gh-k0257/0257_6---5th_3_MU9308_ifs-root_41/proc/boot/libc.so.2
src=$root/src/readsmart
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
sdk_obj libgcc1 abs note --isa=sh3e
sdk_obj _udivsi3_i4 abs note --isa=sh4
"$bu/binutils/ar" rc libgcc.a libgcc1.o _udivsi3_i4.o
"${as[@]}" --isa=sh3e --no-pad-sections -o slog.o "$sdk/slog-nopic.s"

"$root/tools/sostub.py" --sizes-from "$original" "$libc" libc.s > /dev/null
"${as[@]}" -o libc.o libc.s
"$ld" -EL -m shlelf_nto -shared -soname libc.so.2 -o libc.so.2 libc.o

for name in hblog readsmart; do
    "$gcc295/xgcc" -B"$gcc295/" -m4 -ml -fno-leading-underscore -O0 -g -I"$GCC_2_95_3/gcc/ginclude" \
        -S -o $name.s "$src/$name.c"
    "${as[@]}" --isa=sh3e -o $name.o $name.s
    sh4-unknown-linux-gnu-objcopy --add-symbol '*ABS*=0,local' $name.o
done

"$ld" -EL -m shlelf_nto -dynamic-linker /usr/lib/ldqnx.so.2 -z now -z nocombreloc -o readsmart.ld \
    crti.o crt1.o crtbegin.o hblog.o readsmart.o libgcc.a libc.so.2 slog.o crtend.o crtn.o
"$root/tools/qnx_info.py" --paddr 0x0d1a1000 --size 0x65be --pack --usage "$src/readsmart.c" readsmart.ld readsmart \
    NAME=readsmart DATE=2006/05/22_15-08-10_UTC HOST=LAP_SBEHNSEN USER=sbehnsen PLABEL=PL_qnx_readsmart_06211A \
    QNX_VERSION=630 QNX_LABEL=RL_qnx_os_630SP2_PSP8_INFOREP_06145A GCC_VERSION=2.95.3 CPU=sh
