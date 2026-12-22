#!/usr/bin/env bash
set -euo pipefail
root=$(cd "$(dirname "$0")/../.." && pwd)
. "$root/tools/fw.sh" "${2:?usage: build.sh <outdir> <firmware>}"
fw_place mnt/ifs-root/usr/bin/checkPersistence
libc=$root/layout/so/libc.so.2
src=$root/src/checkPersistence
sdk=$("$root/tools/qnxsdk.sh")
out=${1:?usage: build.sh <outdir> <firmware>}
bu=$BINUTILS_2_16_1
ld=$bu/ld/ld-new
gcc344=$GCC_3_4_4/gcc
as=("$bu/gas/as-new" -little)
variant=(--defsym VARIANT_a=1 --defsym VARIANT_le=1 --defsym VARIANT_startup=1)
pic=(--defsym __PIC__=1)
rm -rf "$out"
mkdir -p "$out"
cd "$out"

add_abs() {
    sh4-unknown-linux-gnu-objcopy --add-symbol '*ABS*=0,local' "$1"
}

sdk_obj() {
    local name=$1 abs=$2
    shift 2
    "${as[@]}" "$@" -o "$name.o" "$sdk/$name.s"
    if [ "$abs" = abs ]; then
        add_abs "$name.o"
    fi
}
sdk_obj crt1 abs "${variant[@]}"
sdk_obj crti - "${pic[@]}" "${variant[@]}" --defsym SHARED=1
sdk_obj crtn - "${pic[@]}" "${variant[@]}" --defsym SHARED=1
sdk_obj crtbegin abs "${pic[@]}" "${variant[@]}" --defsym SHARED=1
sdk_obj crtend abs "${pic[@]}" "${variant[@]}" --defsym SHARED=1
"${as[@]}" --isa=sh3e --defsym L_set_fpscr=1 -o _set_fpscr.o "$sdk/lib1funcs-3.4.s"
sh4-unknown-linux-gnu-objcopy --strip-symbol L_set_fpscr _set_fpscr.o
add_abs _set_fpscr.o
"$bu/binutils/ar" rc libgcc.a _set_fpscr.o

"$root/tools/sostub.py" --sizes-from "$root/layout/so/sdk2.sizes" "$libc" libc.s > /dev/null
"${as[@]}" -o libc.o libc.s
"$ld" -EL -m shlelf_nto -shared -soname libc.so.2 -o libc.so.2 libc.o

"$gcc344/xgcc" -B"$gcc344/" -m4 -ml -fno-leading-underscore -fno-builtin -O0 -S -o checkPersistence.s "$src/checkPersistence.c"
"${as[@]}" --isa=sh3e -o checkPersistence.o checkPersistence.s
add_abs checkPersistence.o

"$ld" -EL -m shlelf_nto -dynamic-linker /usr/lib/ldqnx.so.2 -z now -z nocombreloc -o checkPersistence.elf \
    crt1.o crti.o crtbegin.o checkPersistence.o libgcc.a libc.so.2 crtend.o crtn.o
"$root/tools/mkifs_strip.py" --paddr $fw_paddr --size $fw_size --fill-bss checkPersistence.elf checkPersistence
