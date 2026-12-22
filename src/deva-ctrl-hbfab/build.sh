#!/usr/bin/env bash
set -euo pipefail
root=$(cd "$(dirname "$0")/../.." && pwd)
. "$root/tools/fw.sh" "${2:?usage: build.sh <outdir> <firmware>}"
fw_place mnt/ifs-root/usr/lib/deva-ctrl-hbfab.so
ifs=$root/firmware/${FW_TREE}ifs-root_41
original=$ifs/mnt/ifs-root/usr/lib/deva-ctrl-hbfab.so
src=$root/src/deva-ctrl-hbfab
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

for name in crti crtbegin crtend; do
    sed '/__set_fpscr/d; /__dso_handle/d' "$sdk/$name.s" > $name.s
    "${as[@]}" --no-pad-sections "${pic[@]}" "${variant[@]}" --defsym SHARED=1 -o $name.o $name.s
done
"${as[@]}" "${pic[@]}" "${variant[@]}" -o crtn.o "$sdk/crtn.s"
"${as[@]}" --isa=sh4 --no-pad-sections -o _ashldi3.o "$sdk/_ashldi3.s"
"${as[@]}" --isa=sh4 -o _sdivsi3_i4.o "$sdk/_sdivsi3_i4.s"
"${as[@]}" --isa=sh4 -o _udivsi3_i4.o "$sdk/_udivsi3_i4.s"
"${as[@]}" --isa=sh4 --no-pad-sections -o divdi.o "$sdk/divdi-fpic.s"
"${as[@]}" --isa=sh4 --no-pad-sections -o _udivmoddi4.o "$sdk/_udivmoddi4-fpic.s"
"$bu/binutils/ar" rc libgcc.a _ashldi3.o _sdivsi3_i4.o _udivsi3_i4.o divdi.o _udivmoddi4.o

"$root/tools/sostub.py" --sizes-from "$root/layout/so/sdk1.sizes" "$root/layout/so/libc.so.2" libc.s > /dev/null
"${as[@]}" -o libc.o libc.s
"$ld" -EL -m shlelf_nto -shared -soname libc.so.2 -o libc.so.2 libc.o

cc() {
    local name=$1 opt=$2 alt=${3:-} fns=${4:-}
    local c=("$gcc/xgcc" -B"$gcc/" -m4 -ml -fno-leading-underscore -nostdinc -I"$src/include" \
        -I"$QNX_INCLUDE" -D__LANGUAGE_C -D_LANGUAGE_C -D__QNX__ -D__QNXNTO__ -D__unix__ \
        -D__unix -D__ELF__ -D__SH__ -D__SH4__ -D__sh__ -D__LITTLEENDIAN__ $opt -fPIC -fno-delayed-branch \
        -I"$src" -S "$src/$name.c")
    "${c[@]}" -o $name.s
    if [ -n "$fns" ]; then
        "${c[@]}" $alt -o $name.alt.s
        python3 -I "$root/tools/ccsplice.py" $name.s $name.alt.s "$fns"
    fi
    "${as[@]}" --isa=sh4 -o $name.o $name.s
    objs+=($name.o)
}
objs=()
cc fpga -O
cc hbslog -O
cc hbfab -O
for name in pcidma pcidma_7751 pcidma_7780 pcidma_7785 pcidma_bitfield; do
    cc $name -O2
done
cc pcidma_fpga -O2 -fno-strength-reduce find_version
"${as[@]}" --isa=sh3e --no-pad-sections -o slog.o "$QNX_SLOG/slog.s"

"$ld" -EL -m shlelf_nto -shared -soname deva-ctrl-hbfab.so -z now -z nocombreloc -o deva-ctrl-hbfab.elf \
    crti.o crtbegin.o "${objs[@]}" libgcc.a libc.so.2 slog.o crtend.o crtn.o
"$root/tools/qnx_info.py" --paddr $fw_paddr --usage "$src/hbfab.c" deva-ctrl-hbfab.elf deva-ctrl-hbfab.so \
    NAME=deva-ctrl-hbfab.so DATE=2006/11/15_12-22-05_UTC HOST=OEKAN17E USER=AHeiner \
    PLABEL=PL_qnx_deva-ctrl-hbfab_06463A QNX_VERSION=630 QNX_LABEL=RL_qnx_os_630SP2_PSP10_06462A \
    GCC_VERSION=2.95.3 CPU=sh
