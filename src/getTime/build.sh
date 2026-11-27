#!/usr/bin/env bash
set -euo pipefail
root=$(cd "$(dirname "$0")/../.." && pwd)
original=$root/firmware/3gh-k0257/0257_6---5th_3_MU9308_efs-system_41/usr/bin/getTime
libc=$root/firmware/3gh-k0257/0257_6---5th_3_MU9308_ifs-root_41/proc/boot/libc.so.2
src=$root/src/getTime
sdk=$("$root/tools/qnxsdk.sh")
out=${1:?usage: build.sh <outdir>}
bu=$BINUTILS_2_16_1
gcc295=$GCC_2_95_3/gcc
gcc344=$GCC_3_4_4/gcc
as=("$bu/gas/as-new" -little)
ld=$bu/ld/ld-new
variant=(--defsym VARIANT_a=1 --defsym VARIANT_le=1 --defsym VARIANT_startup=1)
pic=(--defsym __PIC__=1)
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
sdk_obj crti - "${pic[@]}" "${variant[@]}"
sdk_obj crtn - "${pic[@]}" "${variant[@]}"
sdk_obj crtbegin abs "${pic[@]}" "${variant[@]}"
sdk_obj crtend abs "${pic[@]}" "${variant[@]}"
sdk_obj libgcc1 abs --isa=sh3e
"$bu/binutils/ar" rc libgcc.a libgcc1.o

"$root/tools/sostub.py" --sizes-from "$original" "$libc" libc.s > /dev/null
"${as[@]}" -o libc.o libc.s
"$ld" -EL -m shlelf_nto -shared -soname libc.so.2 -o libc.so.2 libc.o

"$gcc295/xgcc" -B"$gcc295/" -m4 -ml -fno-leading-underscore -O0 -S -o getTime.s "$src/getTime.c"
"${as[@]}" -o getTime.o getTime.s
"$gcc344/xgcc" -B"$gcc344/" -m4 -ml -fno-leading-underscore -O2 -fPIC -fno-omit-frame-pointer \
    -falign-functions=1 -falign-jumps=1 -falign-labels=1 -falign-loops=1 \
    -fno-regmove -frename-registers -fno-gcse -fno-defer-pop -S -o hbsystime_shm.s "$src/hbsystime_shm.c"
"${as[@]}" --defsym __PIC__=1 --defsym __pic__=1 -o hbsystime_shm.o hbsystime_shm.s

"$ld" -EL -m shlelf_nto -dynamic-linker /usr/lib/ldqnx.so.2 -z now -o getTime \
    crt1.o crti.o crtbegin.o getTime.o hbsystime_shm.o libgcc.a libc.so.2 crtend.o crtn.o
