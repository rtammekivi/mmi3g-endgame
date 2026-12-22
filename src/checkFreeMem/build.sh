#!/usr/bin/env bash
set -euo pipefail
root=$(cd "$(dirname "$0")/../.." && pwd)
. "$root/tools/fw.sh" "${2:?usage: build.sh <outdir> <firmware>}"
fw_place mnt/ifs-root/usr/bin/checkFreeMem
libc=$root/layout/so/libc.so.2
src=$root/src/checkFreeMem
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
sdk_obj crti - note "${pic[@]}" "${variant[@]}" --defsym SHARED=1
sdk_obj crtn - note "${pic[@]}" "${variant[@]}" --defsym SHARED=1
sdk_obj crtbegin abs note "${pic[@]}" "${variant[@]}" --defsym SHARED=1
sdk_obj crtend abs note "${pic[@]}" "${variant[@]}" --defsym SHARED=1
sdk_obj libgcc1 abs note --isa=sh3e
sdk_obj _udivsi3_i4 abs note --isa=sh4
sdk_obj divdi abs note --isa=sh3 --no-pad-sections
sdk_obj _udivmoddi4 abs note --isa=sh4 --no-pad-sections
"$bu/binutils/ar" rc libgcc.a libgcc1.o _udivsi3_i4.o divdi.o _udivmoddi4.o
"${as[@]}" --isa=sh3e -o slog.o "$sdk/slog-1.17-nopic.s"

"$root/tools/sostub.py" --sizes-from "$root/layout/so/sdk2.sizes" "$libc" libc.s > /dev/null
"${as[@]}" -o libc.o libc.s
"$ld" -EL -m shlelf_nto -shared -soname libc.so.2 -o libc.so.2 libc.o

"$gcc295/xgcc" -B"$gcc295/" -m4 -ml -fno-leading-underscore -nostdinc -I"$QNX_INCLUDE" \
    -D__LANGUAGE_C -D_LANGUAGE_C -D__QNX__ -D__QNXNTO__ -D__unix__ -D__unix -D__ELF__ -D__SH__ -D__SH4__ \
    -D__sh__ -D__LITTLEENDIAN__ -O0 -S -o checkFreeMem.s "$src/checkFreeMem.c"
"${as[@]}" --isa=sh3e -o checkFreeMem.o checkFreeMem.s
sh4-unknown-linux-gnu-objcopy --add-symbol '*ABS*=0,local' checkFreeMem.o

"$ld" -EL -m shlelf_nto -dynamic-linker /usr/lib/ldqnx.so.2 -z now -z nocombreloc -o checkFreeMem.ld \
    crti.o crt1.o crtbegin.o checkFreeMem.o libgcc.a libc.so.2 slog.o crtend.o crtn.o
"$root/tools/qnx_info.py" --usemsg --note-size 0x20 --paddr $fw_paddr --size $fw_size --usage-raw "$src/checkFreeMem.use" \
    checkFreeMem.ld checkFreeMem
