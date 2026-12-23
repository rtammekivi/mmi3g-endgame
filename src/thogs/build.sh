#!/usr/bin/env bash
set -euo pipefail
root=$(cd "$(dirname "$0")/../.." && pwd)
. "$root/tools/fw.sh" "${2:?usage: build.sh <outdir> <firmware>}"
fw_place mnt/ifs-root/usr/bin/thogs
src=$root/src/thogs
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
for f in sdivsi3_i4 set_fpscr udivsi3_i4; do
    "${as[@]}" --isa=sh4 --defsym L_$f=1 -o _$f.o "$sdk/lib1funcs-3.4.s"
    sh4-unknown-linux-gnu-objcopy --strip-symbol L_$f _$f.o
    libgcc+=(_$f.o)
done
"${as[@]}" --isa=sh4 -o _floatdisf.o "$sdk/_floatdisf.s"
lgflags=(-m4 -ml -fno-leading-underscore -nostdinc -I"$root/src/ndr/libgcc" -I"$GCC_3_4_4_SRC/gcc"
         -I"$GCC_3_4_4_SRC/gcc/config" -I"$GCC_3_4_4_SRC/include" -isystem "$g34/ginclude" -I"$inc" "${qnxdefs[@]}"
         -DIN_GCC -DIN_LIBGCC2 -D__GCC_FLOAT_NOT_NEEDED -Dinhibit_libc -O2 -fno-delayed-branch -fno-regmove -w)
"$g34/xgcc" -B"$g34/" "${lgflags[@]}" -S -o divdi.s "$GCC_3_3_QNX_SRC/gcc/config/sh/divdi.c"
"${as[@]}" --isa=sh4 -o divdi.o divdi.s
for f in udivmoddi4 clz; do
    "$g34/xgcc" -B"$g34/" "${lgflags[@]}" -DL_$f -S -o _$f.s "$GCC_3_4_4_SRC/gcc/libgcc2.c"
    "${as[@]}" --isa=sh4 -o _$f.o _$f.s
done
"$bu/binutils/ar" rc libgcc.a "${libgcc[@]}" _floatdisf.o divdi.o _udivmoddi4.o _clz.o

for so in libecpp-ne.so.4 libc.so.2; do
    "$root/tools/sostub.py" --sizes-from "$root/layout/so/sdk3.sizes" "$root/layout/so/$so" "$so.s" > /dev/null
    "${as[@]}" -o "$so.o" "$so.s" 2> /dev/null
    "$ld" -EL -m shlelf_nto -shared -soname "$so" -o "$so" "$so.o"
done

objs=()
for path in "$src"/{main.cc,SignalHandler.cc,THBVector.cc,tbox_log.c,proc_utils.c,tbox_spot_commander.c,tbox_partitions.c}; do
    name=$(basename "${path%.*}")
    case $path in
        *.cc) flags=(-nostdinc++ -I"$inc/cpp/c" -I"$inc/cpp") ;;
        *) flags=(-D__LANGUAGE_C -D_LANGUAGE_C) ;;
    esac
    read -ra unit < <(sed -n 's|^/\* cflags: \(.*\) \*/$|\1|p' "$path")
    "$g34/xgcc" -B"$g34/" -m4 -ml -fno-leading-underscore -nostdinc "${flags[@]}" -I"$inc" "${qnxdefs[@]}" "${unit[@]}" \
        -S -o "$name.s" "$path"
    "${as[@]}" --isa=sh4 -o "$name.o" "$name.s"
    objs+=("$name.o")
done

"$ld" -EL -m shlelf_nto -dynamic-linker /usr/lib/ldqnx.so.2 -z now -z nocombreloc -o thogs.elf \
    crt1.o crti.o crtbegin.o "${objs[@]}" libecpp-ne.so.4 libgcc.a libc.so.2 slog.o crtend.o crtn.o
python3 "$root/tools/qnx_info.py" --paddr $fw_paddr --size $fw_size --usage "$src/thogs.use" thogs.elf thogs \
    NAME=thogs DATE=2008-10-28WEST-13:33:07 TOOLBOX_VERSION=T08.11 QNX_VERSION=MOMENTICS_6_3_2 QNX_LABEL=RL_qnx_os_632_PSP3_08432A GCC_VERSION=3_4_4 CPU=SH4
