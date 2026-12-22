#!/usr/bin/env bash
set -euo pipefail
root=$(cd "$(dirname "$0")/../.." && pwd)
. "$root/tools/fw.sh" "${2:?usage: build.sh <outdir> <firmware>}"
fw_place mnt/ifs-root/usr/lib/libmamacfilter.so.1
src=$root/src/libmamacfilter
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

for name in crti crtbegin crtend; do
    sed '/__set_fpscr/d; /__dso_handle/d' "$sdk/$name.s" > $name.s
    "${as[@]}" --no-pad-sections "${pic[@]}" "${variant[@]}" --defsym SHARED=1 -o $name.o $name.s
done
"${as[@]}" "${pic[@]}" "${variant[@]}" -o crtn.o "$sdk/crtn.s"

"$root/tools/sostub.py" --sizes-from "$root/layout/so/sdk1.sizes" "$root/layout/so/libc.so.2" libc.s > /dev/null
"${as[@]}" -o libc.o libc.s
"$ld" -EL -m shlelf_nto -shared -soname libc.so.2 -o libc.so.2 libc.o

cc() {
    local name=$1
    shift
    "$gcc/xgcc" -B"$gcc/" -m4 -ml -fno-leading-underscore -fPIC "$@" -S -o $name.s -I"$src" "$src/$name.c"
    "${as[@]}" --isa=sh3e -o $name.o $name.s
}
cc mamacfilter -O0 -g
cc trace -O0 -g
"${as[@]}" --isa=sh3e --no-pad-sections -o slog.o "$QNX_SLOG/slog.s"

"$ld" -EL -m shlelf_nto -shared -soname libmamacfilter.so.1 -z now -z nocombreloc -o libmamacfilter.elf \
    crti.o crtbegin.o mamacfilter.o trace.o libc.so.2 slog.o crtend.o crtn.o
"$root/tools/qnx_info.py" --paddr $fw_paddr libmamacfilter.elf libmamacfilter.so.1 NAME=libmamacfilter.so \
    "DESCRIPTION=MAMAC filter library" DATE=2006/10/31-10:47:37-WEST STATE=Experimental HOST=oekap84h USER=TLink \
    GCC_VERSION=3.4.4 QNX_VERSION=630 QNX_LABEL=RL_qnx_os_630SP2_PSP10_AGTDK2_06413B
