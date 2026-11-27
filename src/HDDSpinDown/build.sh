#!/usr/bin/env bash
set -euo pipefail
root=$(cd "$(dirname "$0")/../.." && pwd)
original=$root/firmware/3gh-k0257/0257_6---5th_3_MU9308_efs-system_41/usr/bin/HDDSpinDown
libc=$root/firmware/3gh-k0257/0257_6---5th_3_MU9308_ifs-root_41/proc/boot/libc.so.2
lib=$root/firmware/3gh-k0257/0257_6---5th_3_MU9308_ifs-root_41/mnt/ifs-root
src=$root/src/HDDSpinDown
sdk=$("$root/tools/qnxsdk.sh")
out=${1:?usage: build.sh <outdir>}
bu=$BINUTILS_2_16_1
gcc344=$GCC_3_4_4/gcc
as=("$bu/gas/as-new" -little)
ld=$bu/ld/ld-new
variant=(--defsym VARIANT_a=1 --defsym VARIANT_le=1 --defsym VARIANT_startup=1)
pic=(--defsym __PIC__=1 --defsym __pic__=1)
qnxdefs=(-D__LANGUAGE_C -D_LANGUAGE_C -D__QNX__ -D__QNXNTO__ -D__unix__ -D__unix -D__ELF__ -D__SH__ -D__SH4__ -D__sh__
         -D__LITTLEENDIAN__)
rm -rf "$out"
mkdir -p "$out"
cd "$out"

sdk_obj() {
    local name=$1 abs=$2
    shift 2
    sed -e '/^\t\.section \.note,/{N;d}' -e 's|/home/osbuild/|/home/oscomp/|' \
        -e '/^\t\.\(global\|hidden\)\t__\(dso_handle\|set_fpscr\)$/d' "$sdk/$name.s" > "$name.s"
    "${as[@]}" "$@" -o "$name.o" "$name.s"
    sh4-unknown-linux-gnu-objcopy --strip-symbol SHARED "$name.o"
    if [ "$abs" = abs ]; then
        sh4-unknown-linux-gnu-objcopy --add-symbol '*ABS*=0,local' "$name.o"
    fi
}
sdk_obj crt1 abs "${variant[@]}"
sdk_obj crti - "${pic[@]}" "${variant[@]}" --defsym SHARED=1
sdk_obj crtn - "${pic[@]}" "${variant[@]}" --defsym SHARED=1
sdk_obj crtbegin abs "${pic[@]}" "${variant[@]}" --defsym SHARED=1
sdk_obj crtend abs "${pic[@]}" "${variant[@]}" --defsym SHARED=1

needed=()
for so in "$lib/usr/lib/libgf.so.1" "$lib/lib/libFF-T2K.so.2" "$lib/usr/lib/libsocket.so.2" "$lib/lib/libecpp-ne.so.4" "$libc"; do
    name=$(basename "$so")
    "$root/tools/sostub.py" --sizes-from "$original" "$so" "$name.s" > /dev/null
    "${as[@]}" -o "$name.o" "$name.s" 2> /dev/null
    "$ld" -EL -m shlelf_nto -shared -soname "$name" -o "$name" "$name.o"
    needed+=("$name")
done

cwd=/cygdrive/q
work=$(mktemp -d "/tmp/$(printf '%*s' $((${#cwd} - 5)) '' | tr ' ' X)")
trap 'rm -rf "$work"' EXIT
inc=Q:/qnx/qssl/nto/qnx632/Trunk/target/qnx6/usr/include
mkdir -p "$work/$inc"
cp -rs "$QNX_INCLUDE/." "$work/$inc/"
chmod -R u+w "$work/$inc"
cp -f "$src/include/sys/cpt.h" "$work/$inc/sys/cpt.h"
file='Q:\\project\sysctrl\collect\hddspindown\src\private\HDDSpinDown.c'
cp "$src/HDDSpinDown.c" "$work/$file"
(cd "$work" && "$gcc344/xgcc" -B"$gcc344/" -m4 -ml -fno-leading-underscore -nostdinc -I"$inc" "${qnxdefs[@]}" \
    -Os -ffunction-sections -fno-crossjumping -g -S -o "$out/HDDSpinDown.s" "$file")
sed -i -e '1s|.*|\t.file\t"HDDSpinDown.c"|' -e "s|\"$work\"|\"$cwd\"|" \
    -e 's|^\(\t\.file 1 ".*\)\\\\\(HDDSpinDown\.c"\)$|\1/\2|' HDDSpinDown.s
"$root/tools/leb128_bytes.py" HDDSpinDown.s
"${as[@]}" -o HDDSpinDown.o HDDSpinDown.s

"$ld" -EL -m shlelf_nto -dynamic-linker /usr/lib/ldqnx.so.2 -z now -z nocombreloc --gc-sections -o HDDSpinDown \
    crt1.o crti.o crtbegin.o HDDSpinDown.o "${needed[@]}" crtend.o crtn.o
