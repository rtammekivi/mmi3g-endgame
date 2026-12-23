#!/usr/bin/env bash
set -euo pipefail
root=$(cd "$(dirname "$0")/../.." && pwd)
. "$root/tools/fw.sh" "${2:?usage: build.sh <outdir> <firmware>}"
fw_place mnt/ifs-root/usr/bin/snoopy
src=$root/src/snoopy
sdk=$("$root/tools/qnxsdk.sh")
inc=$QNX_INCLUDE
out=${1:?usage: build.sh <outdir> <firmware>}
bu=$BINUTILS_2_16_1
as=("$bu/gas/as-new" -little)
ld=$bu/ld/ld-new
g34=$GCC_3_4_4/gcc
variant=(--defsym VARIANT_a=1 --defsym VARIANT_le=1 --defsym VARIANT_startup=1)
pic=(--defsym __PIC__=1)
qnxdefs=(-D__QNX__ -D__QNXNTO__ -D__unix__ -D__unix -D__ELF__ -D__SH__ -D__SH4__ -D__sh__ -D__LITTLEENDIAN__)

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
"${as[@]}" --isa=sh4 -o slog.o "$sdk/slog-1.17-nopic.s"

libgcc=()
for f in sdivsi3_i4 set_fpscr; do
    "${as[@]}" --isa=sh4 --defsym L_$f=1 -o _$f.o "$sdk/lib1funcs-3.4.s"
    sh4-unknown-linux-gnu-objcopy --strip-symbol L_$f _$f.o
    libgcc+=(_$f.o)
done
"$bu/binutils/ar" rc libgcc.a "${libgcc[@]}"

echo "resmgr_detach 360" > libc.sizes
for so in libecpp-ne.so.4 libc.so.2; do
    tac "$root/layout/so/$so" > "$so.spec"
    "$root/tools/sostub.py" --sizes-from libc.sizes "$so.spec" "$so.s" > /dev/null
    "${as[@]}" -o "$so.o" "$so.s" 2> /dev/null
    "$ld" -EL -m shlelf_nto -shared -soname "$so" -o "$so" "$so.o"
done

read -ra flags < <(sed -n 's|^/\* cflags: \(.*\) \*/$|\1|p' "$src/snoopy.c")
"$g34/xgcc" -B"$g34/" -m4 -ml -fno-leading-underscore -nostdinc -D__LANGUAGE_C -D_LANGUAGE_C -I"$inc" "${qnxdefs[@]}" \
    "${flags[@]}" -S -o snoopy.s "$src/snoopy.c"
"${as[@]}" --isa=sh4 -o snoopy.o snoopy.s

"$ld" -EL -m shlelf_nto -dynamic-linker /usr/lib/ldqnx.so.2 -z now -z nocombreloc -o snoopy.elf \
    crt1.o crti.o crtbegin.o snoopy.o libecpp-ne.so.4 libgcc.a libc.so.2 slog.o crtend.o crtn.o
python3 "$root/tools/qnx_info.py" --paddr $fw_paddr --size $fw_size --usage "$src/snoopy.use" snoopy.elf snoopy \
    NAME=snoopy DATE=2008-04-30WEDT-14:14:42 TOOLBOX_VERSION=T08.05 QNX_VERSION=MOMENTICS_6_3_2 'QNX_LABEL=D:\projects\SPOT\Spot_Trunk\Trunk\Toolbox_products\sh4-qnx-m632-3.4.4-osz-ntr-rel' GCC_VERSION=3_4_4 CPU=SH4
