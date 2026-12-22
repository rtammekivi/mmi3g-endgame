#!/usr/bin/env bash
set -euo pipefail
root=$(cd "$(dirname "$0")/../.." && pwd)
. "$root/tools/fw.sh" "${2:?usage: build.sh <outdir> <firmware>}"
fw_place mnt/ifs-root/bin/lnAll
libc=$root/layout/so/libc.so.2
src=$root/src/lnAll
sdk=$("$root/tools/qnxsdk.sh")
out=${1:?usage: build.sh <outdir> <firmware>}
bu=$BINUTILS_2_16_1
ld=$bu/ld/ld-new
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
sdk_obj crti "${pic[@]}" "${variant[@]}" --defsym SHARED=1
sdk_obj crtn "${pic[@]}" "${variant[@]}" --defsym SHARED=1
sdk_obj crtbegin "${pic[@]}" "${variant[@]}" --defsym SHARED=1
sdk_obj crtend "${pic[@]}" "${variant[@]}" --defsym SHARED=1
sdk_obj _movstr_i4 --isa=sh3e --no-pad-sections
sdk_obj libgcc1 --isa=sh3e
sdk_obj _movstr --isa=sh3e --no-pad-sections
"$bu/binutils/ar" rc libgcc.a _movstr_i4.o libgcc1.o _movstr.o

"$root/tools/sostub.py" --sizes-from "$root/layout/so/sdk2.sizes" "$libc" libc.s > /dev/null
"${as[@]}" -o libc.o libc.s
"$ld" -EL -m shlelf_nto -shared -soname libc.so.2 -o libc.so.2 libc.o

"$gcc295/xgcc" -B"$gcc295/" -m4 -ml -fno-leading-underscore -O0 -S -o lnAll.s "$src/lnAll.c"
"${as[@]}" --isa=sh3e -o lnAll.o lnAll.s

"$ld" -EL -m shlelf_nto -dynamic-linker /usr/lib/ldqnx.so.2 -z now -z nocombreloc -s -u __movstr -o lnAll.elf \
    crt1.o crti.o crtbegin.o lnAll.o libgcc.a libc.so.2 crtend.o crtn.o
"$root/tools/mkifs_strip.py" --zero-rw-paddr --paddr $fw_paddr --size $fw_size lnAll.elf lnAll
