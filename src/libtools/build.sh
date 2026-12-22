#!/usr/bin/env bash
set -euo pipefail
root=$(cd "$(dirname "$0")/../.." && pwd)
. "$root/tools/fw.sh" "${2:?usage: build.sh <outdir> <firmware>}"
fw_place mnt/ifs-root/usr/lib/libtools.so
ifs=$root/firmware/${FW_TREE}ifs-root_41
original=$ifs/mnt/ifs-root/usr/lib/libtools.so
sdk=$("$root/tools/qnxsdk.sh")
out=${1:?usage: build.sh <outdir> <firmware>}
src=$root/src/libtools
gen=$out/gen
image=$out/image
bu=$BINUTILS_2_16_1
ld=$bu/ld/ld-new
as=("$bu/gas/as-new" -little)
variant=(--defsym VARIANT_a=1 --defsym VARIANT_le=1 --defsym VARIANT_startup=1)
pic=(--defsym __PIC__=1)

fetch() {
    local name=$1 url=$2 sha=$3 tarball=$root/.cache/src/$(basename "$2")
    [ ! -d "$root/.cache/$name" ] || return 0
    mkdir -p "$root/.cache/src"
    [ -f "$tarball" ] || curl -sSfL -o "$tarball" "$url"
    echo "$sha  $tarball" | sha256sum -c --quiet
    rm -rf "$root/.cache/$name.tmp"
    mkdir -p "$root/.cache/$name.tmp"
    tar -C "$root/.cache/$name.tmp" -xzf "$tarball"
    mv "$root/.cache/$name.tmp/$name" "$root/.cache/$name"
    rmdir "$root/.cache/$name.tmp"
}
fetch zlib-1.2.2 https://zlib.net/fossils/zlib-1.2.2.tar.gz \
    ebb6f4ded5d95b9c4915c60b53926e4268c4ff06079a4ee15b1714df16d61881

rm -rf "$out"
mkdir -p "$out"
cd "$out"
zsrc=$out/zlib-1.2.2
cp -r "$root/.cache/zlib-1.2.2" "$zsrc"
patch -s -d "$zsrc" -p1 < "$src/zlib-1.2.2.patch"
[ ! -f "$root/layout/libtools.park" ] || python3 -I "$root/tools/parkgen.py" "$original" "$root/layout/libtools.park" fw
"$root/tools/fwasm.sh" "$original" libtools - "$out"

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

objects=($(awk '$1=="object" {print $2}' "$root/layout/libtools.link"))
mkdir -p objs
gcc=$GCC_3_4_4/gcc
zlib=" adler32 compress crc32 deflate infback inffast inflate inftrees trees uncompr zutil "
for name in "${objects[@]}"; do
    case $name in libgcc | @*) continue ;; esac
    if [[ $zlib == *" $name "* ]]; then
        c=("$zsrc/$name.c" -I"$zsrc" -funit-at-a-time)
    else
        c=("$src/$name.c" -I"$src" -fno-unit-at-a-time)
    fi
    "$gcc/xgcc" -B"$gcc/" -m4 -ml -fno-leading-underscore -nostdinc -I"$QNX_INCLUDE" \
        -D__LANGUAGE_C -D_LANGUAGE_C -D__QNX__ -D__QNXNTO__ -D__unix__ -D__unix -D__LITTLEENDIAN__ -D__SH__ \
        -fno-omit-frame-pointer -falign-functions=1 -falign-jumps=1 -falign-labels=1 -falign-loops=1 \
        -Os -fPIC -ffunction-sections -fno-gcse -fno-zero-initialized-in-bss -S -o objs/$name.s "${c[@]}"
    sed -i -e 's/^\t\.section\t\.data\.rel.*/\t.section\t.data.rel.local,"aw",@progbits/' \
        -e 's/^\t\.data$/\t.section\t.data.rel.local,"aw",@progbits/' objs/$name.s
    "${as[@]}" --isa=sh4 -o objs/$name.o objs/$name.s
done

python3 -I "$root/tools/linkso.py" --objects objs "$image" "$root/layout/libtools.link" units
for u in units/unit*.s; do
    "${as[@]}" --isa=sh4 --no-pad-sections -o "${u%.s}.o" "$u"
done
inputs=(units/unit0.o)
i=1
for name in "${objects[@]}"; do
    case $name in
        libgcc) inputs+=(libpal_core.so libm.so.2 libasound.so.2 libsocket.so.2 libgcc.a libc.so.2) ;;
        @*) ;;
        *)
            if [ -d "$out/fw/park" ]; then
                python3 -I "$root/tools/splicefn.py" objs/$name.s "$out/fw/park"
                "${as[@]}" --isa=sh4 -o objs/$name.o objs/$name.s
            fi
            [ ! -s units/redefine.txt ] || sh4-unknown-linux-gnu-objcopy $(cat units/redefine.txt) objs/$name.o
            [ ! -s units/addsym-$name.txt ] || sh4-unknown-linux-gnu-objcopy $(cat units/addsym-$name.txt) objs/$name.o
            inputs+=(objs/$name.o)
            ;;
    esac
    inputs+=(units/unit$i.o)
    i=$((i + 1))
done

{
    printf 'VERSION {\n    global:\n'
    awk '$1=="export" {print "        " $2 ";"}' "$root/layout/libtools.link"
    printf '    local:\n        *;\n};\n'
} > libtools.map
"$ld" -EL -m shlelf_nto -shared -soname libtools.so -z now -z nocombreloc \
    --version-script libtools.map -o libtools.elf \
    crti.o crtbegin.o "${inputs[@]}" crtend.o crtn.o
"$root/tools/mkifs_strip.py" --paddr $fw_paddr --size "$(stat -c %s "$original")" libtools.elf libtools.so
