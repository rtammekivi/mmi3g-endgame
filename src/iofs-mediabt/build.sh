#!/usr/bin/env bash
set -euo pipefail
root=$(cd "$(dirname "$0")/../.." && pwd)
fw=$root/firmware
original=$fw/3gp-k0942/MU9498_efs-system_41/pss/pssbss/usr/lib/iofs-mediabt.so
sdk=$("$root/tools/qnxsdk.sh")
out=${1:?usage: build.sh <outdir>}
src=$root/src/iofs-mediabt
so=$root/layout/so
image=$out/image
bu=$BINUTILS_2_16_1
ld=$BINUTILS_2_18/ld/ld-new
as=("$bu/gas/as-new" -little)
variant=(--defsym VARIANT_a=1 --defsym VARIANT_le=1 --defsym VARIANT_startup=1)
pic=(--defsym __PIC__=1)
rm -rf "$out"
mkdir -p "$out"
cd "$out"
"$root/tools/fwasm.sh" "$original" iofs-mediabt - "$out"

for name in crti crtn crtbegin crtend; do
    sed '/__set_fpscr/d' "$sdk/$name.s" > $name.s
    "${as[@]}" "${pic[@]}" "${variant[@]}" --defsym SHARED=1 -o $name.o $name.s
done

stub() {
    local lib=$1 soname
    shift
    soname=$("$root/tools/sostub.py" --sizes-from "$root/layout/iofs-mediabt.imports" "$@" "$lib" stub.s)
    "${as[@]}" -o stub.o stub.s
    "$ld" -EL -m shlelf_nto -shared -soname "$soname" "${map[@]}" -o "$soname" stub.o
}
map=()
stub "$so/3gp-k0942/libgcf_core.so"
stub "$so/3gp-k0942/libtools_common.so"
stub "$so/3gp-k0942/libxml2.so.1"
stub "$so/libecpp-ne.so.4"
stub "$so/3gp-k0942/libc.so.2"
for lib in libpal_core libparsercreator libsac; do
    map=(--version-script $lib.map)
    stub "$so/3gp-k0942/$lib.so" --version-script $lib.map
done
libs=(libpal_core.so libparsercreator.so libgcf_core.so libtools_common.so libsac.so libxml2.so.1 libecpp-ne.so.4
    libc.so.2)

objects=($(awk '$1=="object" {print $2}' "$root/layout/iofs-mediabt.link"))
mkdir -p objs
"${as[@]}" --isa=sh3e -o objs/slog.o "$QNX_SLOG/slog-mux.s"
gcc=$GCC_3_4_4/gcc
for name in "${objects[@]}"; do
    sibcall=-fno-optimize-sibling-calls
    case $name in
        slog) continue ;;
        devio | mediafs | fs | fsys) sibcall= ;;
    esac
    "$gcc/xgcc" -B"$gcc/" -m4 -ml -fno-leading-underscore -nostdinc -I"$QNX_INCLUDE" \
        -D__LANGUAGE_C -D_LANGUAGE_C -D__QNX__ -D__QNXNTO__ -D__unix__ -D__unix -D__ELF__ -D__SH__ -D__SH4__ \
        -D__sh__ -D__LITTLEENDIAN__ -O2 -fPIC $sibcall -frename-registers -fno-gcse -fno-regmove -fno-rerun-cse-after-loop \
        -fno-strict-aliasing -falign-functions=2 -falign-jumps=1 -falign-labels=1 -falign-loops=1 -fno-ident \
        -I"$src" -S -o objs/$name.s "$src/$name.c"
    python3 -I "$root/tools/unitext.py" objs/$name.s $name "$root/layout/iofs-mediabt.strings"
    "${as[@]}" --isa=sh3e -o objs/$name.o objs/$name.s
done

python3 -I "$root/tools/linkso.py" --objects objs "$image" "$root/layout/iofs-mediabt.link" units
sed -i '/^\t\.section \.comment$/,$d' units/unit0.s
{
    printf '\t.section .comment\n'
    for ((i = 0; i < 9; i++)); do
        printf '\t.byte 0\n\t.asciz "GCC: (GNU) 3.4.4"\n'
    done
    printf '\t.section .ident\n\t.asciz "$IQ$"\n'
} >> units/unit0.s
for u in units/unit*.s; do
    "${as[@]}" --isa=sh3e --no-pad-sections -o "${u%.s}.o" "$u"
done
inputs=(units/unit0.o)
i=1
for name in "${objects[@]}"; do
    case $name in
        slog) inputs+=("${libs[@]}") ;;
        *)
            [ ! -s units/redefine.txt ] || sh4-unknown-linux-gnu-objcopy $(cat units/redefine.txt) objs/$name.o
            [ ! -s units/addsym-$name.txt ] || sh4-unknown-linux-gnu-objcopy $(cat units/addsym-$name.txt) objs/$name.o
            ;;
    esac
    inputs+=(objs/$name.o units/unit$i.o)
    i=$((i + 1))
done

"$ld" -EL -m shlelf_nto -shared -soname libiofsmediabt.so -z now -z nocombreloc -s -o iofs-mediabt.so \
    crti.o crtbegin.o "${inputs[@]}" crtend.o crtn.o
cmp "$original" iofs-mediabt.so
