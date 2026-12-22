#!/usr/bin/env bash
set -euo pipefail
root=$(cd "$(dirname "$0")/.." && pwd)
usage="usage: fwasm.sh <firmware binary> <name> <link.txt or -> <outdir>"
bin=${1:?$usage} name=${2:?$usage} prune=${3:?$usage} out=${4:?$usage}
bodies=$root/layout/$name.bodies
key=$(cat "$bin" "$bodies" "$root/layout/$name.link" "$root/tools/asmtree.py" "$root/tools/asmsrc.py" | sha256sum | cut -c1-16)
of=$name-$(sha256sum < "$bin" | cut -c1-8)
cache=$root/.cache/fwasm/$of-$key
if [ ! -d "$cache" ]; then
    mkdir -p "$root/.cache/fwasm"
    tmp=$(mktemp -d "$root/.cache/fwasm/tmp.XXXXXX")
    python3 -I "$root/tools/asmtree.py" gen --incbin "$bin" "$bodies" "$tmp/fwgen" > /dev/null
    python3 -I "$root/tools/asmsrc.py" split "$tmp/fwgen" "$bodies" "$root/layout/$name.link" "$tmp/asm" > /dev/null
    rm -rf "$root/.cache/fwasm/$of"-*
    mv "$tmp/asm" "$cache" 2>/dev/null || [ -d "$cache" ]
    rm -rf "$tmp"
fi
mkdir -p "$out"
rm -rf "$out/asm"
cp -a --reflink=auto "$cache" "$out/asm"
[ "$prune" = - ] || python3 -I "$root/tools/asmsrc.py" prune "$out/asm" "$prune" > /dev/null
python3 -I "$root/tools/asmsrc.py" gen "$out/asm" "$out/gen" "$out/image"
python3 -I "$root/tools/asmtree.py" build "$out/gen" "$out/image" 2>&1 | grep -v 'LOAD segment with RWX' >&2 || true
[ -f "$out/image" ]
