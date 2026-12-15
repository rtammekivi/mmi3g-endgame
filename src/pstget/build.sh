#!/usr/bin/env bash
set -euo pipefail
root=$(cd "$(dirname "$0")/../.." && pwd)
src=$root/src/pstget
sdk=$("$root/tools/qnxsdk.sh")
out=${1:?usage: build.sh <outdir>}
bu=$BINUTILS_2_16_1
as=("$bu/gas/as-new" -little)
ld=$bu/ld/ld-new
cc=$GCC_3_4_4/gcc
variant=(--defsym VARIANT_a=1 --defsym VARIANT_le=1 --defsym VARIANT_startup=1)
pic=(--defsym __PIC__=1)
qnxdefs=(-D__LANGUAGE_C -D_LANGUAGE_C -D__QNX__ -D__QNXNTO__ -D__unix__ -D__unix -D__ELF__ -D__SH__ -D__SH4__ -D__sh__
         -D__LITTLEENDIAN__)

rm -rf "$out"
mkdir -p "$out/obj"
cd "$out/obj"

"${as[@]}" "${variant[@]}" -o crt1.o "$sdk/crt1.s"
for name in crti crtn crtbegin crtend; do
    "${as[@]}" "${pic[@]}" "${variant[@]}" -o $name.o "$sdk/$name.s"
done

libs=()
for name in libsqlite3.so.1 libc.so.2; do
    python3 -I "$root/tools/sostub.py" "$root/layout/so/$name" "$name.s" > /dev/null
    "${as[@]}" -o "$name.o" "$name.s"
    "$ld" -EL -m shlelf_nto -shared -soname "$name" -o "$name" "$name.o"
    libs+=("$name")
done

"$cc/xgcc" -B"$cc/" -m4 -ml -O2 -Wall -fno-leading-underscore -nostdinc -I"$QNX_INCLUDE" "${qnxdefs[@]}" \
    -S -o pstget.s "$src/pstget.c"
"${as[@]}" --isa=sh4 -o pstget.o pstget.s

"$ld" -EL -m shlelf_nto -dynamic-linker /usr/lib/ldqnx.so.2 -z now -z nocombreloc -s -o "$out/pstget" \
    crt1.o crti.o crtbegin.o pstget.o "${libs[@]}" crtend.o crtn.o
