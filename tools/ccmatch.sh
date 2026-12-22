#!/usr/bin/env bash
set -euo pipefail
usage="usage: ccmatch.sh [-g 3.3|3.4|q3.3|2.95|nto2.95] [-b binary] [-d function]... [-v] <source.c> <address> [cflags...]
Compiles source.c with function sections and compares each function, in source order, with the firmware binary
(a component with layout/<binary>[.hnav].bodies, default PSSBSSProcess) starting at address (hex). Default compiler: the
patched GCC 3.3.5; cflags default to the Harman set."
root=$(cd "$(dirname "$0")/.." && pwd)
if ! command -v sh4-unknown-linux-gnu-objcopy >/dev/null; then
    exec nix develop "$root" -c bash "$0" "$@"
fi
gcc=3.3
bin=PSSBSSProcess
dis=()
verbose=
while getopts g:b:d:vh opt; do
    case $opt in
        g) gcc=$OPTARG ;;
        b) bin=$OPTARG ;;
        d) dis+=(--dis "$OPTARG") ;;
        v) verbose=-v ;;
        *) echo "$usage" >&2; exit 1 ;;
    esac
done
shift $((OPTIND - 1))
[ $# -ge 2 ] || { echo "$usage" >&2; exit 1; }
src=$1 addr=$2
shift 2
[ $# -gt 0 ] || set -- -Os -fno-reorder-blocks -fno-regmove
case $gcc in
    3.3) G=$GCC_3_3_5/gcc ;;
    3.4) G=$GCC_3_4_4/gcc ;;
    q3.3) G=$GCC_3_3_QNX/gcc ;;
    2.95) G=$GCC_2_95_3/gcc ;;
    nto2.95) G=$GCC_2_95_3_QNX_NTO/gcc ;;
    *) echo "unknown compiler $gcc" >&2; exit 1 ;;
esac
G=${CCMATCH_GCC:-$G}
inc=(-nostdinc -I"$QNX_INCLUDE" -D__LANGUAGE_C -D_LANGUAGE_C -D__QNX__
     -D__QNXNTO__ -D__unix__ -D__unix -D__ELF__ -D__SH__ -D__SH4__ -D__sh__ -D__LITTLEENDIAN__)
case $gcc in q3.3) inc+=(-D__GNUC__=3 -D__GNUC_MINOR__=3 -D__GNUC_PATCHLEVEL__=5) ;; esac
tmp=$(mktemp -d)
trap 'rm -rf "$tmp"' EXIT
isa=sh4
case " $* " in *" -m4a "*) isa=sh4a ;; esac
"$G/xgcc" -B"$G/" -m4 -ml -fno-leading-underscore "${inc[@]}" -ffunction-sections -fdelayed-branch "$@" \
    -S -o "$tmp/f.s" "$src"
"$BINUTILS_2_16_1/gas/as-new" --isa=$isa -little -o "$tmp/f.o" "$tmp/f.s"
orig=$(sed -n "s/^$bin\.orig := //p" "$root"/src/*/build.mk)
bodies=$root/layout/$bin.hnav.bodies
[ -f "$bodies" ] || bodies=$root/layout/$bin.bodies
python3 -I "$root/tools/objmatch.py" $verbose "${dis[@]}" --bodies "$bodies" \
    "$root/firmware/$(sed -n 's/^FW_TREE=//p' "$root/layout/hnav.fw")$orig" "$tmp/f.o" "$addr"
