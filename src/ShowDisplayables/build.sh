#!/usr/bin/env bash
set -euo pipefail
root=$(cd "$(dirname "$0")/../.." && pwd)
original=$root/firmware/3gh-k0257/0257_6---5th_3_MU9308_efs-system_41/tools/ShowDisplayables
libc=$root/firmware/3gh-k0257/0257_6---5th_3_MU9308_ifs-root_41/proc/boot/libc.so.2
src=$root/src/ShowDisplayables
sdk=$("$root/tools/qnxsdk.sh")
out=${1:?usage: build.sh <outdir>}
bu=$BINUTILS_2_16_1
ld=$BINUTILS_2_15/ld/ld-new
as213=$BINUTILS_2_13_2_1/gas/as-new
gcc344=$GCC_3_4_4/gcc
as=("$bu/gas/as-new" -little)
cc=("$gcc344/xgcc" -B"$gcc344/" -m4 -ml -fno-leading-underscore)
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
"${as[@]}" --isa=sh3e --defsym L_set_fpscr=1 -o _set_fpscr.o "$sdk/lib1funcs-3.4.s"
sh4-unknown-linux-gnu-objcopy --strip-symbol L_set_fpscr _set_fpscr.o
add_abs _set_fpscr.o
"$bu/binutils/ar" rc libgcc.a _set_fpscr.o

"$root/tools/sostub.py" --sizes-from "$original" "$libc" libc.s > /dev/null
"${as[@]}" -o libc.o libc.s
"$ld" -EL -m shlelf_nto -shared -soname libc.so.2 -o libc.so.2 libc.o

"${cc[@]}" -nostdinc -I"$src/include" -I"$src" -O -fno-delayed-branch -S -o ShowDisplayables.s \
    "$src/ShowDisplayables.c"
"$as213" -little -o ShowDisplayables.o ShowDisplayables.s

p4=/cygdrive/d/p4
work=$(mktemp -d "/tmp/$(printf '%*s' $((${#p4} - 5)) '' | tr ' ' X)")
trap 'rm -rf "$work"' EXIT
lm=platform/qnxapp/collect/srv-layermanager/src
inc=D:/p4_qnx/qssl/nto/qnx630/Trunk/target/qnx6/usr/include
mkdir -p "$work/$lm/client" "$work/$lm/common" "$work/$inc"
cp "$src"/GLayermanagerComponent.h "$src"/GLayermanagerHMI.h "$src"/GLayermanagerClientResourcemanagerClient.h \
    "$work/$lm/client/"
cp "$src/GLayermanagerResourcemanager.h" "$work/$lm/common/"
cp -r "$src/include/." "$work/$inc/"
for name in GLayermanagerClientQNX GLayermanagerClientResourcemanagerClient; do
    file=${lm//\//\\}\\client\\private\\$name.c
    cp "$src/$name.c" "$work/$file"
    (cd "$work" && "${cc[@]}" -nostdinc -I"./$lm/client" -I"./$lm/common" -I"$inc" -O0 -g -S -o "$out/$name.s" "$file")
    sed -i -e "1s|.*|\t.file\t\"$name.c\"|" -e "s|\"$work\"|\"$p4\"|" "$name.s"
    "$as213" -little -o $name.o $name.s
done

"$ld" -EL -m shlelf_nto -dynamic-linker /usr/lib/ldqnx.so.2 -z now -z nocombreloc -o ShowDisplayables \
    crti.o crt1.o crtbegin.o ShowDisplayables.o GLayermanagerClientQNX.o GLayermanagerClientResourcemanagerClient.o \
    libgcc.a libc.so.2 crtend.o crtn.o
