#!/usr/bin/env bash
set -euo pipefail
root=$(cd "$(dirname "$0")/.." && pwd)
name=${1:?usage: matchsrc.sh <binary-name> <source.c> [lines]}
src=$2
lines=${3:-40}
case $name in
    mme-becker|io-media-nvidia) path=sbin/$name ;;
    PSSBSSProcess) path=usr/bin/$name ;;
    MMI3GApplication) path=usr/apps/$name ;;
esac
bin=$root/firmware/3gh-k0257/0257_6---5th_3_MU9308_ifs-root_41/mnt/ifs-root/$path
gen=$root/out/build-hnav/$name/gen
files="$src $(sed -n 's|^#include "\(.*\)"|\1|p' "$src" | sed "s|^|$(dirname "$src")/|")"
labels=$(cat $files | tr '\n' ' ' | grep -oE '[A-Za-z_][A-Za-z0-9_]*\([^;{]*\)[^;{(]*__asm__ *\( *"[A-Za-z0-9_]+"' | sed -E 's/^([A-Za-z_][A-Za-z0-9_]*)\(.*__asm__ *\( *"([A-Za-z0-9_]+)"$/\1=\2/' || true)
fn=
for f in $(grep -E '^[A-Za-z_][^;(]*[ *][A-Za-z_][A-Za-z0-9_]*\([^;]*$' "$src" | grep -oE '[A-Za-z_][A-Za-z0-9_]*\(' | tr -d '('); do
    l=$(printf '%s\n' $labels | sed -n "s/^$f=//p" | head -1)
    [ -n "$l" ] && f=$l
    if awk -v n="$f" '$1=="slot" && $5==n {found=1} END {exit !found}' "$gen/layout.txt"; then fn=$f; break; fi
done
[ -n "$fn" ] || { echo "no function of the layout defined in $src" >&2; exit 1; }
addr=$(awk -v n="$fn" '$1=="slot" && $5==n {print $3}' "$gen/layout.txt")
flags=$(sed -n 's|^\s*/[/*]\s*asmtree-cflags:\s*\(.*\)\*/.*|\1|p' "$src" | head -1)
end=$(awk -v n="$fn" '$1=="slot" && $5==n {print $4}' "$gen/layout.txt")
syms=$(python3 -I "$root/tools/pool.py" "$bin" "$gen" "$addr" "$end" | awk 'NF>=4 && $4 !~ /^0x/ && $2==".long" {print $4"=0x"$3}' | sort -u)
named=$({ cat $files | grep -oE '\b(FUN|d|s)_[0-9a-f]{8}\b' || true; } | sort -u | { grep -vx "$fn" || true; } | sed -E 's/^.*_([0-9a-f]{8})$/&=0x\1/')
extra=$(sed -n 's|^\s*/[/*]\s*asmtree-syms:\s*\(.*\)\*/.*|\1|p' "$src" | head -1)
python3 -I "$root/tools/match.py" "$bin" "$addr" "$src" "$fn" $(printf '%s\n' $syms $named $extra | sort -u) --flags="$flags" | head -n "$lines"
