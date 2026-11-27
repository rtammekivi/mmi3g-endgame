#!/usr/bin/env bash
set -euo pipefail
root=$(cd "$(dirname "$0")/../.." && pwd)
original=$root/firmware/3gh-k0257/0257_6---5th_3_MU9308_efs-system_41/usr/sbin/testapp-rip
libc=$root/firmware/3gh-k0257/0257_6---5th_3_MU9308_ifs-root_41/proc/boot/libc.so.2
src=$root/src/testapp-rip
lib=$root/src/iomedia-client
sdk=$("$root/tools/qnxsdk.sh")
out=${1:?usage: build.sh <outdir>}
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
    local name=$1 abs=$2 note=$3
    shift 3
    if [ "$note" = nonote ]; then
        sed '/^\t\.section \.note,/{N;d}' "$sdk/$name.s" > "$name.s"
    else
        cp "$sdk/$name.s" "$name.s"
    fi
    "${as[@]}" "$@" -o "$name.o" "$name.s"
    if [ "$abs" = abs ]; then
        sh4-unknown-linux-gnu-objcopy --add-symbol '*ABS*=0,local' "$name.o"
    fi
}
sdk_obj crt1 abs nonote "${variant[@]}"
sdk_obj crti - note "${pic[@]}" "${variant[@]}"
sdk_obj crtn - note "${pic[@]}" "${variant[@]}"
sdk_obj crtbegin abs note "${pic[@]}" "${variant[@]}"
sdk_obj crtend abs note "${pic[@]}" "${variant[@]}"
sdk_obj libgcc1 abs note --isa=sh3e
"$bu/binutils/ar" rc libgcc.a libgcc1.o

"$root/tools/sostub.py" --sizes-from "$original" "$libc" libc.s > /dev/null
"${as[@]}" -o libc.o libc.s
"$ld" -EL -m shlelf_nto -shared -soname libc.so.2 -o libc.so.2 libc.o

for c in "$src/rip.c" "$lib/core.c" "$lib/events.c"; do
    obj=$(basename "$c" .c)
    "$gcc295/xgcc" -B"$gcc295/" -m4 -ml -fno-leading-underscore -O -fno-delayed-branch -fno-function-cse \
        -I"$lib" -S -o $obj.s "$c"
    "${as[@]}" --isa=sh3 -o $obj.o $obj.s
    sh4-unknown-linux-gnu-objcopy --add-symbol '*ABS*=0,local' $obj.o
done

"$ld" -EL -m shlelf_nto -dynamic-linker /usr/lib/ldqnx.so.2 -z now -z nocombreloc -o testapp-rip.ld \
    crti.o crt1.o crtbegin.o rip.o core.o events.o libgcc.a libc.so.2 crtend.o crtn.o
"$root/tools/qnx_usemsg.py" --no-final-newline testapp-rip.ld testapp-rip "$src/rip.c" NAME=testapp-rip \
    "DESCRIPTION=test app" DATE=2009/01/12-11:05:39-EST STATE=stable HOST=ccbuild USER=builder \
    VERSION=12.7.14.2.K TAGID=2039@210807
