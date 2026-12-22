#!/usr/bin/env bash
set -euo pipefail
root=$(cd "$(dirname "$0")/../.." && pwd)
. "$root/tools/fw.sh" "${2:?usage: build.sh <outdir> <firmware>}"
if ! command -v sh4-unknown-linux-gnu-objcopy >/dev/null; then
    exec nix develop "$root" -c bash "$0" "$@"
fi
original=$root/firmware/${FW_TREE}efs-system_41/usr/bin/srv-drvflsh
src=$root/src/libcpp
out=${1:?usage: build.sh <outdir> <firmware>}
gcc=$GCC_3_3_QNX/gcc
inc=$QNX_INCLUDE
rm -rf "$out"
mkdir -p "$out"
cd "$out"

objs=()
for f in "$src"/*.cpp; do
    name=$(basename "$f" .cpp)
    "$gcc/xgcc" -B"$gcc/" -m4 -ml -fno-builtin -fno-delayed-branch -nostdinc -nostdinc++ -isystem "$inc/cpp/c" \
        -isystem "$inc/cpp" -idirafter "$inc" -D__QNX__ -D__QNXNTO__ -D__NO_INLINE__ -D__unix__ -D__unix -D__ELF__ \
        -D__SH__ -D__SH4__ -D__sh__ -D__LITTLEENDIAN__ -O2 -fno-ident -S -o $name.s "$f"
    printf '\t.ident\t"GCC: (GNU) 3.3.1 (qnx-nto)"\n' >> $name.s
    python3 -I "$root/tools/lsda_uleb128.py" $name.s
    "$BINUTILS_2_13_2_1/gas/as-new" -little -o $name.o $name.s
    objs+=($name.o)
done

fail=0
while read -r addr name; do
    result=$(python3 -I "$root/tools/objmatch.py" "$original" $name.o "$addr" | tail -1)
    echo "$name: $result"
    case $result in
        "0 of "*|*" of 0 "*) fail=1 ;;
        *) [ "$(echo "$result" | awk '{print $1}')" = "$(echo "$result" | awk '{print $3}')" ] || fail=1 ;;
    esac
done < "$root/layout/libcpp.cobjects"
[ $fail -eq 0 ] || exit 1
"$BINUTILS_2_16_1/binutils/ar" rc libcpp.a "${objs[@]}"
echo "libcpp.a: ${#objs[@]} objects, placed code identical to $original"
