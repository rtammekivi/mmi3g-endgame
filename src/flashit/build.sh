#!/usr/bin/env bash
set -euo pipefail
root=$(cd "$(dirname "$0")/../.." && pwd)
libc=$root/layout/so/libc.so.2
src=$root/src/flashit
original=$root/firmware/3gh-k0257/0257_6---5th_3_MU9308_ifs-root_41/mnt/ifs-root/usr/bin/flashit
sdk=$("$root/tools/qnxsdk.sh")
out=${1:?usage: build.sh <outdir>}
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
    sh4-unknown-linux-gnu-objcopy --add-symbol '*ABS*=0,local' "$@"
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
sdk_obj crti - note "${pic[@]}" "${variant[@]}" --defsym SHARED=1
sdk_obj crtn - note "${pic[@]}" "${variant[@]}" --defsym SHARED=1
sdk_obj crtbegin abs note "${pic[@]}" "${variant[@]}" --defsym SHARED=1
sdk_obj crtend abs note "${pic[@]}" "${variant[@]}" --defsym SHARED=1
for f in udivsi3_i4 set_fpscr; do
    "${as[@]}" --isa=sh4 --defsym L_$f=1 -o _$f.o "$sdk/lib1funcs-3.4.s"
    sh4-unknown-linux-gnu-objcopy --strip-symbol L_$f _$f.o
    add_abs _$f.o
done
"$bu/binutils/ar" rc libgcc.a _udivsi3_i4.o _set_fpscr.o

"$root/tools/sostub.py" --sizes-from "$root/layout/so/sdk2.sizes" "$libc" libc.s > /dev/null
"${as[@]}" -o libc.o libc.s
"$ld" -EL -m shlelf_nto -shared -soname libc.so.2 -o libc.so.2 libc.o

python3 -I "$root/tools/parkgen.py" "$original" "$root/layout/flashit.park" fw
units=(flashit)
for name in "${units[@]}"; do
    "$gcc344/xgcc" -B"$gcc344/" -m4 -ml -fno-leading-underscore -O2 -fomit-frame-pointer -fno-regmove \
        -I"$QNX_INCLUDE" -D__QNX__ -D__QNXNTO__ -D__SH__ -D__LITTLEENDIAN__ -D__unix__ \
        -D__ELF__ -S -o $name.s "$src/$name.c"
    python3 -I "$root/tools/strorder.py" $name.s "$original" fw/park
    python3 -I "$root/tools/splicefn.py" $name.s fw/park
    "${as[@]}" --isa=sh4 -o $name.o $name.s
    add_abs $name.o
done

"$ld" -EL -m shlelf_nto -dynamic-linker /usr/lib/ldqnx.so.2 -z now -z nocombreloc -o flashit.ld \
    crti.o crt1.o crtbegin.o "${units[@]/%/.o}" libgcc.a libc.so.2 crtend.o crtn.o
"$root/tools/qnx_info.py" --paddr 0x0d10d000 --size 0x3bac --pack --usage "$src/flashit.c" flashit.ld flashit \
    NAME=flashit DATE=2007/07/13_13-04-17_UTC HOST=OEKAN22I USER=BAchauer PLABEL=PL_qnx_flashit_07285A \
    QNX_VERSION=632 QNX_LABEL=RL_qnx_os_632a_PSP3_07283A GCC_VERSION=3.4.4 CPU=sh
