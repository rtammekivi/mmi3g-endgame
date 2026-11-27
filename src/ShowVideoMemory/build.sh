#!/usr/bin/env bash
set -euo pipefail
root=$(cd "$(dirname "$0")/../.." && pwd)
original=$root/firmware/3gh-k0257/0257_6---5th_3_MU9308_efs-system_41/tools/ShowVideoMemory
libc=$root/firmware/3gh-k0257/0257_6---5th_3_MU9308_ifs-root_41/proc/boot/libc.so.2
src=$root/src/ShowVideoMemory
gf=$root/src/libgf
sdk=$("$root/tools/qnxsdk.sh")
out=${1:?usage: build.sh <outdir>}
bu=$BINUTILS_2_16_1
ld=$BINUTILS_2_15/ld/ld-new
gccqnx=$GCC_2_95_3_QNX_NTO/gcc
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
    local name=$1 abs=$2 note=$3
    shift 3
    if [ "$note" = nonote ]; then
        sed '/^\t\.section \.note,/{N;d}' "$sdk/$name.s" > "$name.s"
    else
        cp "$sdk/$name.s" "$name.s"
    fi
    "${as[@]}" "$@" -o "$name.o" "$name.s"
    if [ "$abs" = abs ]; then
        add_abs "$name.o"
    fi
}
sdk_obj crt1 abs nonote "${variant[@]}"
sdk_obj crti - note "${pic[@]}" "${variant[@]}"
sdk_obj crtn - note "${pic[@]}" "${variant[@]}"
sdk_obj crtbegin abs note "${pic[@]}" "${variant[@]}"
sdk_obj crtend abs note "${pic[@]}" "${variant[@]}"
for f in movstr_i4 udivsi3_i4 set_fpscr; do
    "${as[@]}" --isa=sh4 --defsym L_$f=1 -o _$f.o "$sdk/lib1funcs-3.4.s"
    sh4-unknown-linux-gnu-objcopy --strip-symbol L_$f _$f.o
    add_abs _$f.o
done
"$bu/binutils/ar" rc libgcc.a _movstr_i4.o _udivsi3_i4.o _set_fpscr.o

"$root/tools/sostub.py" --sizes-from "$original" "$libc" libc.s > /dev/null
"${as[@]}" -o libc.o libc.s
"$ld" -EL -m shlelf_nto -shared -soname libc.so.2 -o libc.so.2 libc.o

"$gcc344/xgcc" -B"$gcc344/" -m4 -ml -fno-leading-underscore -O -fno-omit-frame-pointer -fno-delayed-branch \
    -I"$gf" -S -o ShowVideoMemory.s "$src/ShowVideoMemory.c"
"${as[@]}" --isa=sh4 -o ShowVideoMemory.o ShowVideoMemory.s
add_abs ShowVideoMemory.o

libgf=(gfx_dev iod surface vcap callback display iod_display iod_surface layer iod_layer)
for obj in "${libgf[@]}"; do
    "$gccqnx/xgcc" -B"$gccqnx/" -m4 -ml -fno-leading-underscore -O -fno-delayed-branch -fno-function-cse \
        -S -o $obj.s "$gf/$obj.c"
    "${as[@]}" --isa=sh4 --no-pad-sections -o $obj.o $obj.s
    add_abs $obj.o
done

"$ld" -EL -m shlelf_nto -dynamic-linker /usr/lib/ldqnx.so.2 -z now -z nocombreloc -o ShowVideoMemory \
    crti.o crt1.o crtbegin.o ShowVideoMemory.o "${libgf[@]/%/.o}" libgcc.a libc.so.2 crtend.o crtn.o
