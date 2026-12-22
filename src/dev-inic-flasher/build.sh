#!/usr/bin/env bash
set -euo pipefail
root=$(cd "$(dirname "$0")/../.." && pwd)
. "$root/tools/fw.sh" "${2:?usage: build.sh <outdir> <firmware>}"
fw_place mnt/ifs-root/usr/bin/dev-inic-flasher
src=$root/src/dev-inic-flasher
sdk=$("$root/tools/qnxsdk.sh")
out=${1:?usage: build.sh <outdir> <firmware>}
bu=$BINUTILS_2_16_1
ld=$BINUTILS_2_15/ld/ld-new
gcc=$GCC_2_95_3/gcc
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
sdk_obj _sdivsi3_i4 abs note --isa=sh4
sdk_obj libgcc1 abs note --isa=sh3e
"${as[@]}" --isa=sh3e --no-pad-sections -o slog.o "$sdk/slog-nopic.s"
"$bu/binutils/ar" rc libgcc.a _sdivsi3_i4.o libgcc1.o

tac "$root/layout/so/libc.so.2" > libc.txt
"$root/tools/sostub.py" --sizes-from "$root/layout/dev-inic-flasher.imports" libc.txt libc.s > /dev/null
"${as[@]}" -o libc.o libc.s
"$ld" -EL -m shlelf_nto -shared -soname libc.so.2 -o libc.so.2 libc.o

cc() {
    local name=$1 dir=$2
    "$gcc/xgcc" -B"$gcc/" -m4 -ml -fno-leading-underscore -nostdinc -I"$QNX_INCLUDE" \
        -I"$root/src/libi2c-hbfpga" \
        -D__LANGUAGE_C -D_LANGUAGE_C -D__QNX__ -D__QNXNTO__ -D__unix__ -D__unix -D__ELF__ -D__SH__ -D__SH4__ \
        -D__sh__ -D__LITTLEENDIAN__ -O2 -fno-delayed-branch -fomit-frame-pointer \
        -S -o $name.s "$dir/$name.c"
    "${as[@]}" --isa=sh4 -o $name.o $name.s
}
for f in strbuf flash main mutex info options device; do
    cc $f "$src"
done
cc trace "$root/src/libi2c-hbfpga"

"$ld" -EL -m shlelf_nto -dynamic-linker /usr/lib/ldqnx.so.2 -z now -z nocombreloc -o dev-inic-flasher.ld \
    crti.o crt1.o crtbegin.o strbuf.o flash.o main.o mutex.o info.o options.o device.o trace.o libgcc.a \
    libc.so.2 slog.o crtend.o crtn.o
"$root/tools/qnx_info.py" --paddr $fw_paddr --size $fw_size --pack \
    --usage "$src/dev-inic-flasher.use" dev-inic-flasher.ld dev-inic-flasher \
    NAME=dev-inic-flasher DATE=2007/03/22_13-02-31_UTC HOST=OEKAP84H USER=TLink PLABEL=PL_qnx_dev-inic-flasher_07124A \
    QNX_VERSION=630 QNX_LABEL=RL_qnx_os_630SP2_PSP10_070701B GCC_VERSION=2.95.3 CPU=sh
