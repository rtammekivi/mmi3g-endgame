#!/usr/bin/env bash
set -euo pipefail
root=$(cd "$(dirname "$0")/../.." && pwd)
units=$root/layout/showScreen.units
sdk=$("$root/tools/qnxsdk.sh")
out=${1:?usage: build.sh <outdir>}
bu=$BINUTILS_2_16_1
as=("$bu/gas/as-new" -little)
ld=$bu/ld/ld-new
variant=(--defsym VARIANT_a=1 --defsym VARIANT_le=1 --defsym VARIANT_startup=1)
pic=(--defsym __PIC__=1)
qnxdefs=(-D__LANGUAGE_C -D_LANGUAGE_C -D__QNX__ -D__QNXNTO__ -D__unix__ -D__unix -D__ELF__ -D__SH__ -D__SH4__ -D__sh__
         -D__LITTLEENDIAN__)

rm -rf "$out"
mkdir -p "$out/units"
cd "$out"

"${as[@]}" "${variant[@]}" -o crt1.o "$sdk/crt1.s"
for name in crti crtn crtbegin crtend; do
    "${as[@]}" "${pic[@]}" "${variant[@]}" -o $name.o "$sdk/$name.s"
done

inputs=()
while read -r kind name src rest; do
    if [ "$kind" = lib ]; then
        python3 -I "$root/tools/sostub.py" --sizes-from "$root/layout/showScreen.imports" "$root/layout/so/$name" "$name.s" > /dev/null
        "${as[@]}" -o "$name.o" "$name.s"
        "$ld" -EL -m shlelf_nto -shared -soname "$name" -o "$name" "$name.o"
        inputs+=("$name")
        continue
    fi
    [ "$kind" = unit ] || continue
    o=units/$name.o
    cc=$GCC_3_4_4/gcc
    cflags=()
    isa=--isa=sh3e
    pad=()
    for f in $rest; do
        case $f in
            .*=*) ;;
            -gcc=3.4) cc=$GCC_3_4_4/gcc ;;
            -gcc=2.95) cc=$GCC_2_95_3/gcc ;;
            -gcc=nto2.95) cc=$GCC_2_95_3_QNX_NTO/gcc ;;
            -nopad) pad=(--no-pad-sections) ;;
            -isa=*) isa=-$f ;;
            -I*) cflags+=("-I$root/${f#-I}") ;;
            *) cflags+=("$f") ;;
        esac
    done
    "$cc/xgcc" -B"$cc/" -m4 -ml -fno-leading-underscore -nostdinc -I"$QNX_INCLUDE" "${qnxdefs[@]}" \
        -I"$(dirname "$root/$src")" "${cflags[@]}" -S -o "units/$name.s" "$root/$src"
    "${as[@]}" $isa "${pad[@]}" -o "$o" "units/$name.s"
    inputs+=("$o")
done < "$units"

"$ld" -EL -m shlelf_nto -dynamic-linker /usr/lib/ldqnx.so.2 -z now -z nocombreloc -s -o showScreen \
    crt1.o crti.o crtbegin.o "${inputs[@]}" crtend.o crtn.o
