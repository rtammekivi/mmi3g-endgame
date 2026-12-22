#!/usr/bin/env bash
set -euo pipefail
root=$(cd "$(dirname "$0")/../.." && pwd)
. "$root/tools/fw.sh" "${2:?usage: build.sh <outdir> <firmware>}"
fw_place mnt/ifs-root/usr/bin/conditional_link
libc=$root/layout/so/libc.so.2
src=$root/src/conditional_link
sdk=$("$root/tools/qnxsdk.sh")
out=${1:?usage: build.sh <outdir> <firmware>}
bu=$BINUTILS_2_16_1
ld=$BINUTILS_2_15/ld/ld-new
gcc344=$GCC_3_4_4/gcc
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
sed '/^\t\.section \.note,/{N;d}' "$sdk/crt1.s" > crt1.s
"${as[@]}" "${variant[@]}" -o crt1.o crt1.s
sdk_obj crti "${pic[@]}" "${variant[@]}"
sdk_obj crtn "${pic[@]}" "${variant[@]}"
sdk_obj crtbegin "${pic[@]}" "${variant[@]}"
sdk_obj crtend "${pic[@]}" "${variant[@]}"
for f in sdivsi3_i4 set_fpscr; do
    "${as[@]}" --isa=sh4 --defsym L_$f=1 -o _$f.o "$sdk/lib1funcs-3.4.s"
done
"$bu/binutils/ar" rc libgcc.a _sdivsi3_i4.o _set_fpscr.o

for so in "$root/layout/so/libecpp-ne.so.4" "$libc"; do
    name=$(basename "$so")
    "$root/tools/sostub.py" --sizes-from "$root/layout/so/sdk1.sizes" "$so" "$name.s" > /dev/null
    "${as[@]}" -o "$name.o" "$name.s" 2> /dev/null
    "$ld" -EL -m shlelf_nto -shared -soname "$name" -o "$name" "$name.o"
done

"$gcc344/xgcc" -B"$gcc344/" -m4 -ml -fno-leading-underscore -O0 -S -o conditional_link.s "$src/conditional_link.c"
"${as[@]}" --isa=sh4 -o conditional_link.o conditional_link.s

"$ld" -EL -m shlelf_nto -dynamic-linker /usr/lib/ldqnx.so.2 -z now -z nocombreloc -s -o conditional_link.ld \
    crti.o crt1.o crtbegin.o conditional_link.o libecpp-ne.so.4 libgcc.a libc.so.2 crtend.o crtn.o
"$root/tools/mkifs_strip.py" --legacy --paddr $fw_paddr --size $fw_size conditional_link.ld conditional_link
