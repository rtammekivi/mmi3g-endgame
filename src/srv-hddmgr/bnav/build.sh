#!/usr/bin/env bash
set -euo pipefail
root=$(cd "$(dirname "$0")/../../.." && pwd)
. "$root/tools/fw.sh" "${2:?usage: build.sh <outdir> <firmware>}"
fw_place mnt/ifs-root/usr/bin/srv-hddmgr
ifs=$root/firmware/${FW_TREE}ifs-root_41
original=$ifs/mnt/ifs-root/usr/bin/srv-hddmgr
src=$root/src/srv-hddmgr
sdk=$("$root/tools/qnxsdk.sh")
out=${1:?usage: build.sh <outdir> <firmware>}
bu=$BINUTILS_2_16_1
gcc=$GCC_3_4_4/gcc
as=("$bu/gas/as-new" -little)
ld=$bu/ld/ld-new
variant=(--defsym VARIANT_a=1 --defsym VARIANT_le=1 --defsym VARIANT_startup=1)
pic=(--defsym __PIC__=1)
qnxdefs=(-D__QNX__ -D__QNXNTO__ -D__unix__ -D__unix -D__ELF__ -D__SH__ -D__SH4__ -D__sh__ -D__LITTLEENDIAN__)
rm -rf "$out"
mkdir -p "$out"
cd "$out"

sdk_obj() {
    local name=$1 abs=$2
    shift 2
    "${as[@]}" "$@" -o "$name.o" "$sdk/$name.s"
    if [ "$abs" = abs ]; then
        sh4-unknown-linux-gnu-objcopy --add-symbol '*ABS*=0,local' "$name.o"
    fi
}
sdk_obj crt1 abs "${variant[@]}"
sdk_obj crti - "${pic[@]}" "${variant[@]}" --defsym SHARED=1
sdk_obj crtn - "${pic[@]}" "${variant[@]}" --defsym SHARED=1
sdk_obj crtbegin abs "${pic[@]}" "${variant[@]}" --defsym SHARED=1
sdk_obj crtend abs "${pic[@]}" "${variant[@]}" --defsym SHARED=1
"${as[@]}" --isa=sh4 -o slog.o "$sdk/slog-1.17-nopic.s"
for f in sdivsi3_i4 udivsi3_i4 set_fpscr; do
    "${as[@]}" --isa=sh4 --defsym L_$f=1 -o _$f.o "$sdk/lib1funcs-3.4.s"
    sh4-unknown-linux-gnu-objcopy --strip-symbol L_$f _$f.o
done
"$bu/binutils/ar" rc libgcc.a _sdivsi3_i4.o _udivsi3_i4.o _set_fpscr.o

for l in usr/lib/libsocket.so.2 lib/libecpp-ne.so.4; do
    python3 -I "$root/tools/soshdr.py" --sizes-from "$original" "$ifs/mnt/ifs-root/$l" "$(basename "$l")"
done
python3 -I "$root/tools/soshdr.py" --sizes-from "$original" "$ifs/proc/boot/libc.so.2" libc.so.2

python3 -I "$root/tools/parkgen.py" "$original" "$root/layout/srv-hddmgr.park" .
hddflags=(-Os -fno-omit-frame-pointer -fno-strict-aliasing -fno-crossjumping -fno-rerun-cse-after-loop
    -ffunction-sections -fdata-sections)
cc() {
    local name=$1 file=$2
    shift 2
    "$gcc/xgcc" -B"$gcc/" -m4 -ml -fno-leading-underscore -nostdinc -I"$src" -I"$QNX_INCLUDE" "${qnxdefs[@]}" \
        "${hddflags[@]}" "$@" -S -o "$name.s" "$src/$file"
    python3 -I "$root/tools/splicefn.py" "$name.s" park
    "${as[@]}" --isa=sh4 -o "$name.o" "$name.s"
}
cc main main.c -fno-unit-at-a-time
cc confparser bnav/confparser.c
cc hddmgrio bnav/hddmgrio.c -fno-unit-at-a-time
cc timestamp timestamp.c -fno-unit-at-a-time
cc state bnav/state.c -fno-unit-at-a-time -fno-data-sections
"${as[@]}" --isa=sh4 --no-pad-sections -o state.o state.s

"$ld" -EL -m shlelf_nto -dynamic-linker /usr/lib/ldqnx.so.2 -z now -z nocombreloc --gc-sections -o srv-hddmgr.elf \
    crt1.o crti.o crtbegin.o main.o confparser.o hddmgrio.o timestamp.o state.o libsocket.so.2 libecpp-ne.so.4 libgcc.a \
    libc.so.2 slog.o crtend.o crtn.o
python3 "$root/tools/qnx_info.py" --paddr $fw_paddr --size $fw_size --load-paddr --fill-bss \
    --usage-raw "$src/srv-hddmgr.use" srv-hddmgr.elf srv-hddmgr
