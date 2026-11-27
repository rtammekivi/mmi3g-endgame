#!/usr/bin/env bash
set -euo pipefail

root=$(cd "$(dirname "$0")/.." && pwd)
name=${1:?usage: treebuild.sh <binary-name> <outdir>}
out=${2:?usage: treebuild.sh <binary-name> <outdir>}
case $name in
    io-media-nvidia) path=sbin/$name ;;
    MMI3GApplication) path=usr/apps/$name ;;
    *) echo "unknown binary $name" >&2; exit 1 ;;
esac
firmware=$root/firmware/3gh-k0257/0257_6---5th_3_MU9308_ifs-root_41/mnt/ifs-root/$path
gen=$out/gen
bodies=$root/layout/$name.bodies
[ -f "$bodies" ] || { echo "no $bodies (tools/ghidra/FuncBodies.java on the analysed project)" >&2; exit 1; }

tree() {
    python3 -I "$root/tools/asmtree.py" build "$gen" "$@" 2> >(grep -v 'RWX permissions' >&2)
}
sources() {
    ls "$1"/*.c "$1"/*.cc "$1"/*.S 2>/dev/null || true
}

if [ ! -f "$gen/layout.txt" ] || [ "$bodies" -nt "$gen/layout.txt" ] || [ "$root/tools/asmtree.py" -nt "$gen/layout.txt" ]; then
    rm -rf "$gen"
    mode=
    [ "$(stat -c%s "$firmware")" -le 16000000 ] || mode=--incbin
    python3 -I "$root/tools/asmtree.py" gen $mode "$firmware" "$bodies" "$gen"
fi

tree "$out/$name.orig"
cmp "$firmware" "$out/$name.orig"
echo "== orig: generated tree only, identical to the firmware"

tree "$out/$name.ref" $(sources "$root/src/$name")
echo "== ref: tree + src/$name (reference sources) vs orig"
python3 -I "$root/tools/fdiff.py" "$gen" "$out/$name.orig" "$out/$name.ref" ${DIS:+--dis}

