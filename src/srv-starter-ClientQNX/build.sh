#!/usr/bin/env bash
set -euo pipefail
root=$(cd "$(dirname "$0")/../.." && pwd)
. "$root/tools/fw.sh" "${2:?usage: build.sh <outdir> <firmware>}"
fw_place mnt/ifs-root/usr/bin/srv-starter-ClientQNX
libc=$root/layout/so/libc.so.2
src=$root/src/srv-starter-ClientQNX
sdk=$("$root/tools/qnxsdk.sh")
out=${1:?usage: build.sh <outdir> <firmware>}
bu=$BINUTILS_2_16_1
gcc=$GCC_3_4_4_SJLJ/gcc
as=("$bu/gas/as-new" -little)
ld=$bu/ld/ld-new
variant=(--defsym VARIANT_a=1 --defsym VARIANT_le=1 --defsym VARIANT_startup=1)
pic=(--defsym __PIC__=1)
qnxdefs=(-D__QNX__ -D__QNXNTO__ -D__unix__ -D__unix -D__ELF__ -D__SH__ -D__SH4__ -D__sh__ -D__LITTLEENDIAN__)
rm -rf "$out"
mkdir -p "$out"
cd "$out"

sdk_obj() {
    local name=$1 abs=$2
    shift 2
    "${as[@]}" "$@" -o "$name.o" "$sdk/$name.s"
    if [ "$abs" = abs ]; then
        sh4-unknown-linux-gnu-objcopy --add-symbol '*ABS*=0,local' "$name.o"
    fi
}
sdk_obj crt1 abs "${variant[@]}"
sdk_obj crti - "${pic[@]}" "${variant[@]}" --defsym SHARED=1
sdk_obj crtn - "${pic[@]}" "${variant[@]}" --defsym SHARED=1
sdk_obj crtbegin abs "${pic[@]}" "${variant[@]}" --defsym SHARED=1
sdk_obj crtend abs "${pic[@]}" "${variant[@]}" --defsym SHARED=1
for f in sdivsi3_i4 udivsi3_i4 set_fpscr; do
    "${as[@]}" --isa=sh4 --defsym L_$f=1 -o _$f.o "$sdk/lib1funcs-3.4.s"
    sh4-unknown-linux-gnu-objcopy --strip-symbol L_$f _$f.o
done
"$bu/binutils/ar" rc libgcc.a _sdivsi3_i4.o _udivsi3_i4.o _set_fpscr.o

for so in "$root/layout/so/libsocket.so.2" "$root/layout/so/libecpp-ne.so.4" "$libc"; do
    name=$(basename "$so")
    "$root/tools/sostub.py" --sizes-from "$root/layout/so/sdk3.sizes" "$so" "$name.s" > /dev/null
    "${as[@]}" -o "$name.o" "$name.s" 2> /dev/null
    sold=$ld
    [ "$name" != libsocket.so.2 ] || sold=$BINUTILS_2_17/ld/ld-new
    "$sold" -EL -m shlelf_nto -shared -soname "$name" -o "$name" "$name.o"
done

"$gcc/xgcc" -B"$gcc/" -m4 -ml -fno-leading-underscore -nostdinc -I"$gcc/ginclude" -I"$src" "${qnxdefs[@]}" \
    -O2 -fno-omit-frame-pointer -falign-functions=1 -falign-jumps=1 -falign-labels=1 -falign-loops=1 -fno-regmove \
    -frename-registers -fno-gcse -fno-rerun-cse-after-loop -fno-strict-aliasing -fno-unit-at-a-time -fdata-sections \
    -S -o srvStarterClient.s "$src/srvStarterClient.c"
"${as[@]}" --isa=sh4 -o srvStarterClient.o srvStarterClient.s

"$ld" -EL -m shlelf_nto -dynamic-linker /usr/lib/ldqnx.so.2 -z now -z nocombreloc --gc-sections -s -o srv-starter-ClientQNX.ld \
    crt1.o crti.o crtbegin.o srvStarterClient.o libsocket.so.2 libecpp-ne.so.4 libgcc.a libc.so.2 crtend.o crtn.o
"$root/tools/mkifs_strip.py" --paddr $fw_paddr --size $fw_size --zero-rw-paddr srv-starter-ClientQNX.ld \
    srv-starter-ClientQNX
