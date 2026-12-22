#!/usr/bin/env bash
set -euo pipefail
root=$(cd "$(dirname "$0")/../.." && pwd)
. "$root/tools/fw.sh" "${2:?usage: build.sh <outdir> <firmware>}"
fw_place proc/boot/mkprocsymlinks
libc=$root/layout/so/libc.so.2
src=$root/src/mkprocsymlinks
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
sdk_obj libgcc1 --isa=sh3e
"$bu/binutils/ar" rc libgcc.a libgcc1.o

"$root/tools/sostub.py" --sizes-from "$root/layout/so/sdk8.sizes" "$libc" libc.s > /dev/null
"${as[@]}" -o libc.o libc.s
"$ld" -EL -m shlelf_nto -shared -soname libc.so.2 -o libc.so.2 libc.o

"$gcc295/xgcc" -B"$gcc295/" -m4 -ml -fno-leading-underscore -O0 -S -o mkprocsymlinks.s "$src/mkprocsymlinks.c"
"${as[@]}" --isa=sh3e -o mkprocsymlinks.o mkprocsymlinks.s

"$ld" -EL -m shlelf_nto -dynamic-linker /usr/lib/ldqnx.so.2 -z now -z nocombreloc -s -o mkprocsymlinks.ld \
    crti.o crt1.o crtbegin.o mkprocsymlinks.o libgcc.a libc.so.2 crtend.o crtn.o
"$root/tools/mkifs_strip.py" --zero-rw-paddr --paddr $fw_paddr --size $fw_size mkprocsymlinks.ld mkprocsymlinks
