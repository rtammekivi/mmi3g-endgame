#!/usr/bin/env bash
set -euo pipefail
root=$(cd "$(dirname "$0")/../.." && pwd)
. "$root/tools/fw.sh" "${2:?usage: build.sh <outdir> <firmware>}"
fw_place mnt/ifs-root/usr/apps/bench/TimeLogger
libc=$root/layout/so/libc.so.2
src=$root/src/TimeLogger
sdk=$("$root/tools/qnxsdk.sh")
out=${1:?usage: build.sh <outdir> <firmware>}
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
    local name=$1
    shift
    "${as[@]}" "$@" -o "$name.o" "$sdk/$name.s"
}
sdk_obj crt1 "${variant[@]}"
sdk_obj crti "${pic[@]}" "${variant[@]}"
sdk_obj crtn "${pic[@]}" "${variant[@]}"
sdk_obj crtbegin "${pic[@]}" "${variant[@]}"
sdk_obj crtend "${pic[@]}" "${variant[@]}"
sdk_obj _sdivsi3_i4 --isa=sh4
sdk_obj _set_fpscr --isa=sh4
"$bu/binutils/ar" rc libgcc.a _sdivsi3_i4.o _set_fpscr.o

"$root/tools/sostub.py" --sizes-from "$root/layout/so/sdk7.sizes" "$libc" libc.s > /dev/null
sed -i 's/^\t\.global __fpscr_values$/\t.weak __fpscr_values/' libc.s
"${as[@]}" -o libc.o libc.s
"$ld" -EL -m shlelf_nto -shared -soname libc.so.2 -o libc.so.2 libc.o

"$gcc295/xgcc" -B"$gcc295/" -m4 -ml -fno-leading-underscore -O1 -S -o TimeLogger.s "$src/TimeLogger.c"
"${as[@]}" --isa=sh4 -o TimeLogger.o TimeLogger.s

"$ld" -EL -m shlelf_nto -dynamic-linker /usr/lib/ldqnx.so.2 -z now -z nocombreloc -s -o TimeLogger.ld \
    crti.o crt1.o crtbegin.o TimeLogger.o libgcc.a libc.so.2 crtend.o crtn.o
"$root/tools/mkifs_strip.py" --paddr $fw_paddr --size $fw_size --fill-bss TimeLogger.ld TimeLogger
