#!/usr/bin/env bash
set -euo pipefail
root=$(cd "$(dirname "$0")/../.." && pwd)
src=$root/src/iofs-mediabt-3gh
so=$root/layout/so
img=$root/firmware/3gh-k0257/0257_6---5th_3_MU9308_ifs-root_41
ifs=$img/mnt/ifs-root
out=${1:?usage: build.sh <outdir>}
base=$out/base
bu=$BINUTILS_2_16_1
ld=$BINUTILS_2_18/ld/ld-new
as=("$bu/gas/as-new" -little)
gcc=$GCC_3_4_4/gcc
rm -rf "$out"
mkdir -p "$out"
"$root/src/iofs-mediabt/build.sh" "$base" > "$out/base.log" 2>&1 || { cat "$out/base.log" >&2; exit 1; }
cd "$out"

stub() {
    local lib=$1 soname
    shift
    soname=$("$root/tools/sostub.py" --sizes-from "$so/sdk1.sizes" "$@" "$lib" stub.s)
    "${as[@]}" -o stub.o stub.s 2> /dev/null
    "$ld" -EL -m shlelf_nto -shared -soname "$soname" "${map[@]}" -o "$soname" stub.o
}
map=()
stub "$so/libecpp-ne.so.4"
stub "$so/libc.so.2"
for lib in libpal_core libparsercreator libsac; do
    map=(--version-script $lib.map)
    stub "$so/$lib.so" --version-script $lib.map
done
libs=(libpal_core.so libparsercreator.so libsac.so libecpp-ne.so.4 libc.so.2)

"$gcc/xgcc" -B"$gcc/" -m4 -ml -fno-leading-underscore -nostdinc -I"$QNX_INCLUDE" \
    -D__LANGUAGE_C -D_LANGUAGE_C -D__QNX__ -D__QNXNTO__ -D__unix__ -D__unix -D__ELF__ -D__SH__ -D__SH4__ \
    -D__sh__ -D__LITTLEENDIAN__ -O2 -fPIC -fno-strict-aliasing -fno-ident -Wall -Werror \
    -I"$root/src/iofs-mediabt" -S -o port3gh.s "$src/port3gh.c"
"${as[@]}" --isa=sh3e -o port3gh.o port3gh.s

objects=($(awk '$1=="object" {print $2}' "$root/layout/iofs-mediabt.link"))
inputs=("$base/units/unit0.o")
i=1
for name in "${objects[@]}"; do
    case $name in
        slog) inputs+=(port3gh.o "${libs[@]}" "$base/objs/slog.o") ;;
        *) inputs+=("$base/objs/$name.o") ;;
    esac
    inputs+=("$base/units/unit$i.o")
    i=$((i + 1))
done
for sym in iofsmediabt_devio_mount str2ConnState; do
    found=0
    for i in "${!inputs[@]}"; do
        f=${inputs[$i]}
        case $f in port3gh.o | *.so | *.so.*) continue ;; esac
        sh4-unknown-linux-gnu-nm "$f" | grep -q " T $sym\$" || continue
        copy=3gp-$(basename "$f")
        [ "$f" = "$copy" ] || cp "$f" "$copy"
        sh4-unknown-linux-gnu-objcopy --redefine-sym $sym=${sym}_3gp "$copy"
        inputs[$i]=$copy
        found=$((found + 1))
    done
    [ $found -eq 1 ] || { echo "$sym: defined in $found objects" >&2; exit 1; }
done

"$ld" -EL -m shlelf_nto -shared -soname libiofsmediabt.so -z now -z nocombreloc -o linked.so \
    "$base/crti.o" "$base/crtbegin.o" "${inputs[@]}" "$base/crtend.o" "$base/crtn.o"
python3 -I "$src/port.py" linked.so iofs-mediabt.so
sh4-unknown-linux-gnu-strip iofs-mediabt.so
"$root/tools/socheck.sh" iofs-mediabt.so "$ifs/sbin/io-fs-media" "$ifs/usr/lib/libpal_core.so" \
    "$ifs/usr/lib/libparsercreator.so" "$ifs/usr/lib/libsac.so" "$ifs/lib/libecpp-ne.so.4" "$img/proc/boot/libc.so.2"
