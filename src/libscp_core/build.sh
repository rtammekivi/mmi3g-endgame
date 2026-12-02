#!/usr/bin/env bash
set -euo pipefail
root=$(cd "$(dirname "$0")/../.." && pwd)
lib=$root/firmware/3gh-k0257/0257_6---5th_3_MU9308_ifs-root_41/mnt/ifs-root/usr/lib
original=$lib/libscp_core.so
sdk=$("$root/tools/qnxsdk.sh")
out=${1:?usage: build.sh <outdir>}
src=$root/src/libscp_core
image=$out/image
bu=$BINUTILS_2_16_1
ld=$bu/ld/ld-new
as=("$bu/gas/as-new" -little)
variant=(--defsym VARIANT_a=1 --defsym VARIANT_le=1 --defsym VARIANT_startup=1)
pic=(--defsym __PIC__=1)
rm -rf "$out"
mkdir -p "$out"
cd "$out"
[ ! -f "$root/layout/libscp_core.park" ] || python3 -I "$root/tools/parkgen.py" "$original" "$root/layout/libscp_core.park" fw
"$root/tools/fwasm.sh" "$original" libscp_core - "$out"

for name in crti crtn crtbegin crtend; do
    "${as[@]}" "${pic[@]}" "${variant[@]}" --defsym SHARED=1 -o $name.o "$sdk/$name.s"
done
"${as[@]}" --isa=sh3e "${pic[@]}" --defsym L_set_fpscr=1 -o _set_fpscr.o "$sdk/lib1funcs-3.4.s"
"$bu/binutils/ar" rc libgcc.a _set_fpscr.o

stub() {
    local lib=$1 soname
    shift
    soname=$("$root/tools/sostub.py" --sizes-from "$root/layout/so/sdk2.sizes" "$@" "$lib" stub.s)
    "${as[@]}" -o stub.o stub.s
    "$ld" -EL -m shlelf_nto -shared -soname "$soname" "${map[@]}" -o "$soname" stub.o
}
map=()
stub "$root/layout/so/libm.so.2"
stub "$root/layout/so/libasound.so.2"
stub "$root/layout/so/libsocket.so.2"
stub "$root/layout/so/libc.so.2"
map=(--version-script pal_core.map)
stub "$root/layout/so/libpal_core.so" --version-script pal_core.map
map=(--version-script parsercreator.map)
stub "$lib/libparsercreator.so" --version-script parsercreator.map
map=(--version-script tools.map)
stub "$lib/libtools.so" --version-script tools.map

objects=($(awk '$1=="object" {print $2}' "$root/layout/libscp_core.link"))
mkdir -p objs
gcc=$GCC_3_4_4/gcc
for name in "${objects[@]}"; do
    case $name in libgcc) continue ;; esac
    c=$src/$name.c
    [ -f "$c" ] || c=$root/src/libparsercreator/$name.c
    "$gcc/xgcc" -B"$gcc/" -m4 -ml -fno-leading-underscore -nostdinc -I"$QNX_INCLUDE" \
        -D__LANGUAGE_C -D_LANGUAGE_C -D__QNX__ -D__QNXNTO__ -D__unix__ -D__unix -D__LITTLEENDIAN__ -D__SH__ \
        -fno-omit-frame-pointer -falign-functions=1 -falign-jumps=1 -falign-labels=1 -falign-loops=1 \
        -Os -fPIC -ffunction-sections -fno-gcse -fno-unit-at-a-time -fno-zero-initialized-in-bss -I"$src" \
        -I"$root/src/libparsercreator" -I"$root/src/libpal_audio" -S -o objs/$name.s "$c"
    sed -i 's/^\t\.section\t\.data\.rel.*/\t.data/' objs/$name.s
    [ ! -d fw/park ] || python3 -I "$root/tools/splicefn.py" objs/$name.s fw/park
    "${as[@]}" --isa=sh3e -o objs/$name.o objs/$name.s
done

python3 -I "$root/tools/linkso.py" --objects objs "$image" "$root/layout/libscp_core.link" units
for u in units/unit*.s; do
    "${as[@]}" --isa=sh3e --no-pad-sections -o "${u%.s}.o" "$u"
done
inputs=(units/unit0.o)
i=1
for name in "${objects[@]}"; do
    case $name in
        libgcc)
            inputs+=(libpal_core.so libparsercreator.so libtools.so libm.so.2 libasound.so.2 libsocket.so.2 libgcc.a
                libc.so.2)
            ;;
        *)
            [ ! -s units/redefine.txt ] || sh4-unknown-linux-gnu-objcopy $(cat units/redefine.txt) objs/$name.o
            [ ! -s units/addsym-$name.txt ] || sh4-unknown-linux-gnu-objcopy $(cat units/addsym-$name.txt) objs/$name.o
            inputs+=(objs/$name.o)
            ;;
    esac
    inputs+=(units/unit$i.o)
    i=$((i + 1))
done

awk '$1=="export" {print $2}' "$root/layout/libscp_core.link" > exports.txt
{
    printf 'VERSION {\n    global:\n'
    sed 's/.*/        &;/' exports.txt
    printf '    local:\n        *;\n};\n'
} > libscp_core.map
"$ld" -EL -m shlelf_nto -shared -soname libscp_core.so -z now -z nocombreloc \
    --version-script libscp_core.map -o libscp_core.elf \
    crti.o crtbegin.o "${inputs[@]}" crtend.o crtn.o
"$root/tools/mkifs_strip.py" --paddr 0x08ef9000 --size "$(stat -c %s "$original")" libscp_core.elf libscp_core.so
