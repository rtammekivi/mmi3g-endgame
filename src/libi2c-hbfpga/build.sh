#!/usr/bin/env bash
set -euo pipefail
root=$(cd "$(dirname "$0")/../.." && pwd)
ifs=$root/firmware/3gh-k0257/0257_6---5th_3_MU9308_ifs-root_41
original=$ifs/mnt/ifs-root/usr/lib/libi2c-hbfpga.so.1
src=$root/src/libi2c-hbfpga
sdk=$("$root/tools/qnxsdk.sh")
out=${1:?usage: build.sh <outdir>}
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
"${as[@]}" --isa=sh4 -o _sdivsi3_i4.o "$sdk/_sdivsi3_i4.s"
"$bu/binutils/ar" rc libgcc.a _sdivsi3_i4.o

"$root/tools/sostub.py" --sizes-from "$original" "$ifs/proc/boot/libc.so.2" libc.s > /dev/null
"${as[@]}" -o libc.o libc.s
"$ld" -EL -m shlelf_nto -shared -soname libc.so.2 -o libc.so.2 libc.o

cc() {
    local name=$1
    "$gcc/xgcc" -B"$gcc/" -m4 -ml -fno-leading-underscore -nostdinc -I"$QNX_INCLUDE" \
        -D__LANGUAGE_C -D_LANGUAGE_C -D__QNX__ -D__QNXNTO__ -D__unix__ -D__unix -D__ELF__ -D__SH__ -D__SH4__ \
        -D__sh__ -D__LITTLEENDIAN__ -O2 -fPIC -fno-delayed-branch -fomit-frame-pointer -g \
        -S -o $name.s "$src/$name.c"
    "${as[@]}" --isa=sh4 -o $name.o $name.s
}
cc i2c_hbfpga
cc trace
"${as[@]}" --isa=sh3e --no-pad-sections -o slog.o "$QNX_SLOG/slog.s"

"$ld" -EL -m shlelf_nto -shared -soname libi2c-hbfpga.so.1 -z now -z nocombreloc -o libi2c-hbfpga.elf \
    crti.o crtbegin.o i2c_hbfpga.o trace.o libgcc.a libc.so.2 slog.o crtend.o crtn.o
"$root/tools/qnx_info.py" --paddr 0x08e29000 --usage "$src/i2c_hbfpga.c" libi2c-hbfpga.elf libi2c-hbfpga.so.1 \
    NAME=libi2c-hbfpga.so "DESCRIPTION=hbfpga library" DATE=2006/10/17-11:42:09-WEDT STATE=Experimental \
    HOST=oekap84h USER=TLink GCC_VERSION=2.95.3 QNX_VERSION=630 QNX_LABEL=RL_qnx_os_630SP2_PSP8_TDK11_06222A
