#!/usr/bin/env bash
set -euo pipefail
root=$(cd "$(dirname "$0")/../.." && pwd)
. "$root/tools/fw.sh" "${2:?usage: build.sh <outdir> <firmware>}"
fw_place mnt/ifs-root/usr/lib/deva-ctrl-hbfacb.so
src=$root/src/deva-ctrl-hbfacb
hbfab=$root/src/deva-ctrl-hbfab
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
"${as[@]}" --isa=sh4 -o _sdivsi3_i4.o "$sdk/_sdivsi3_i4.s"
"${as[@]}" --isa=sh4 -o _udivsi3_i4.o "$sdk/_udivsi3_i4.s"
"${as[@]}" --isa=sh4 -o libgcc2.o "$sdk/libgcc-3.4-fpic.s"
"$bu/binutils/ar" rc libgcc.a _sdivsi3_i4.o _udivsi3_i4.o libgcc2.o

"$root/tools/sostub.py" --sizes-from "$root/layout/so/sdk1.sizes" "$root/layout/so/libc.so.2" libc.s > /dev/null
"${as[@]}" -o libc.o libc.s
"$ld" -EL -m shlelf_nto -shared -soname libc.so.2 -o libc.so.2 libc.o

cc() {
    local dir=$1 name=$2
    "$gcc/xgcc" -B"$gcc/" -m4a -ml -fno-leading-underscore -nostdinc -I"$src" -I"$hbfab/include" -I"$hbfab" \
        -I"$QNX_INCLUDE" -D__QNX__ -D__QNXNTO__ -D__SH__ -D__LITTLEENDIAN__ -D__unix__ \
        -D__ELF__ -O2 -g -fPIC -fno-delayed-branch -S -o $name.s "$dir/$name.c"
    "$root/tools/mergestr.py" $name.s
    "${as[@]}" --isa=sh4a -o $name.o $name.s
    objs+=($name.o)
}
objs=()
cc "$hbfab" fpga
cc "$src" hbfacb
cc "$src" signal
cc "$src" modulversion
cc "$src" pcidma
cc "$src" pcidma_7751
cc "$src" pcidma_7780
cc "$src" pcidma_7785
cc "$hbfab" pcidma_bitfield
cc "$src" pcidma_fpga
"${as[@]}" --isa=sh3e --no-pad-sections -o slog.o "$QNX_SLOG/slog.s"

"$ld" -EL -m shlelf_nto -shared -soname deva-ctrl-hbfacb.so -z now -z nocombreloc -o deva-ctrl-hbfacb.elf \
    crti.o crtbegin.o "${objs[@]}" libgcc.a libc.so.2 slog.o crtend.o crtn.o
"$root/tools/qnx_info.py" --paddr $fw_paddr --size $fw_size --e-flags 0x11 \
    --poke "$src/leftovers.txt" --usage "$src/hbfacb.c" deva-ctrl-hbfacb.elf deva-ctrl-hbfacb.so \
    NAME=deva-ctrl-hbfacb.so DATE=2007/05/04_09-40-04_UTC HOST=LAP_SBEHNSEN USER=sbehnsen \
    PLABEL=PL_qnx_deva-ctrl-hbfacb_07185A QNX_VERSION=630 QNX_LABEL=RL_qnx_os_630SP2_PSP10_07142A \
    GCC_VERSION=3.4.4 CPU=sh
