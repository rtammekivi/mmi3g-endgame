#!/usr/bin/env bash
set -euo pipefail
root=$(cd "$(dirname "$0")/../.." && pwd)
. "$root/tools/fw.sh" "${2:?usage: build.sh <outdir> <firmware>}"
original=$root/firmware/${FW_TREE}efs-system_41/usr/sbin/dspwatch
libc=$root/layout/so/libc.so.2
src=$root/src/dspwatch
sdk=$("$root/tools/qnxsdk.sh")
out=${1:?usage: build.sh <outdir> <firmware>}
bu=$BINUTILS_2_16_1
ld=$BINUTILS_2_15/ld/ld-new
cc=$GCC_3_3_QNX/gcc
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
sed -e '/gcc\/\/"$/d' \
    -e 's|/home/sysbuild/bdevereaux/cvs/tools/gcc-3.4/win32-x86-o-ntosh/../gcc/config|/home/toolsbuild/cvs/tools/gcc/gcc/config|' \
    "$sdk/lib1funcs-3.4.s" > lib1funcs.s
"${as[@]}" --isa=sh4 --defsym L_set_fpscr=1 -o _set_fpscr.o lib1funcs.s
sh4-unknown-linux-gnu-objcopy --strip-symbol L_set_fpscr _set_fpscr.o
add_abs _set_fpscr.o
"$bu/binutils/ar" rc libgcc.a _set_fpscr.o

"$root/tools/sostub.py" --sizes-from "$root/layout/so/sdk1.sizes" "$libc" libc.s > /dev/null
"${as[@]}" -o libc.o libc.s
"$ld" -EL -m shlelf_nto -shared -soname libc.so.2 -o libc.so.2 libc.o

python3 -I "$root/tools/symbytes.py" "$original" code dspcode.inc
for name in tsapi dspwatch; do
    flags=()
    [ $name = dspwatch ] && flags=(-fomit-frame-pointer)
    "$cc/xgcc" -B"$cc/" -m4 -ml -fno-leading-underscore -nostdinc -I"$QNX_INCLUDE" -I"$src" -I. -O0 "${flags[@]}" \
        -S -o $name.s "$src/$name.c"
    "${as[@]}" --isa=sh4 -o $name.o $name.s
    add_abs $name.o
done

"$ld" -EL -m shlelf_nto -dynamic-linker /usr/lib/ldqnx.so.2 -z now -z nocombreloc \
    -rpath /home/rkamathankar/perforce/sw/tools/embedded/qnx/qnx630/target/qnx6/shle/lib -o dspwatch \
    crti.o crt1.o crtbegin.o tsapi.o dspwatch.o libgcc.a libc.so.2 crtend.o crtn.o
