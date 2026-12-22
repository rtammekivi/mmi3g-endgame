#!/usr/bin/env bash
set -euo pipefail
root=$(cd "$(dirname "$0")/../.." && pwd)
. "$root/tools/fw.sh" "${2:?usage: build.sh <outdir> <firmware>}"
fw_place mnt/ifs-root/usr/bin/ejecthandler
libc=$root/layout/so/libc.so.2
src=$root/src/ejecthandler
sdk=$("$root/tools/qnxsdk.sh")
out=${1:?usage: build.sh <outdir> <firmware>}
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
    sed -e '/^\t\.section \.note,/{N;d}' -e '/^\t\.\(global\|hidden\)\t__\(dso_handle\|set_fpscr\)$/d' "$sdk/$name.s" \
        > "$name.s"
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
for so in "$root/layout/so/libgf.so.1" "$root/layout/so/libFF-T2K.so.2" "$root/layout/so/libsocket.so.2" \
    "$root/layout/so/libecpp-ne.so.4" "$libc"; do
    name=$(basename "$so")
    "$root/tools/sostub.py" --sizes-from "$root/layout/so/sdk2.sizes" "$so" "$name.s" > /dev/null
    "${as[@]}" -o "$name.o" "$name.s" 2> /dev/null
    "$ld" -EL -m shlelf_nto -shared -soname "$name" -o "$name" "$name.o"
    needed+=("$name")
done

"$gcc344/xgcc" -B"$gcc344/" -m4 -ml -fno-leading-underscore -nostdinc -I"$QNX_INCLUDE" "${qnxdefs[@]}" -Os \
    -fno-zero-initialized-in-bss -fno-crossjumping -fno-rerun-cse-after-loop -fno-strict-aliasing \
    -S -o ejecthandler.s "$src/ejecthandler.c"
"${as[@]}" -o ejecthandler.o ejecthandler.s

"$ld" -EL -m shlelf_nto -dynamic-linker /usr/lib/ldqnx.so.2 -z now -z nocombreloc -o ejecthandler.elf \
    crt1.o crti.o crtbegin.o ejecthandler.o "${needed[@]}" crtend.o crtn.o
"$root/tools/qnx_info.py" --paddr $fw_paddr --size $fw_size --load-paddr --fill-bss --usage-raw "$src/ejecthandler.use" \
    ejecthandler.elf ejecthandler
