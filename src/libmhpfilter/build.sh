#!/usr/bin/env bash
set -euo pipefail
root=$(cd "$(dirname "$0")/../.." && pwd)
. "$root/tools/fw.sh" "${2:?usage: build.sh <outdir> <firmware>}"
fw_place mnt/ifs-root/usr/lib/libmhpfilter.so.1
src=$root/src/libmhpfilter
trace=$root/src/libmamacfilter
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
    local dir=$1 name=$2
    shift 2
    "$gcc/xgcc" -B"$gcc/" -m4 -ml -fno-leading-underscore -fPIC "$@" -S -o $name.s -I"$trace" "$dir/$name.c"
    "${as[@]}" --isa=sh3e -o $name.o $name.s
}
cc "$src" mhpfilter -O0 -g
cc "$trace" trace -O0 -g
"${as[@]}" --isa=sh3e --no-pad-sections -o slog.o "$QNX_SLOG/slog.s"

"$ld" -EL -m shlelf_nto -shared -soname libmhpfilter.so.1 -z now -z nocombreloc -o libmhpfilter.elf \
    crti.o crtbegin.o mhpfilter.o trace.o libc.so.2 slog.o crtend.o crtn.o
"$root/tools/qnx_info.py" --paddr $fw_paddr libmhpfilter.elf libmhpfilter.so.1 NAME=libmhpfilter.so \
    "DESCRIPTION=MHP filter library" DATE=2006/10/31-10:48:38-WEST STATE=Experimental HOST=oekap84h USER=TLink \
    GCC_VERSION=3.4.4 QNX_VERSION=630 QNX_LABEL=RL_qnx_os_630SP2_PSP10_AGTDK2_06413B
