#!/usr/bin/env bash
set -euo pipefail

root=$(cd "$(dirname "$0")/.." && pwd)
usage() {
    echo "usage: ghidra.sh decompile <binary> <addr>...   # C for functions at addresses (no auto-analysis)" >&2
    echo "       ghidra.sh export <binary> <out.c>         # full analysis, C for every function" >&2
    echo "       ghidra.sh pic <binary.so> <out.c>         # resolve PIC calls/GOT refs in an export (done by export)" >&2
    exit 1
}
[ $# -ge 2 ] || usage
cmd=$1
bin=$(realpath "$2")
shift 2
name=$(basename "$bin")
proj=$root/out/ghidra
mkdir -p "$proj"

pic() {
    nix shell --inputs-from "$root" nixpkgs#python3 -c \
        python3 -I "$root/tools/ghidra_pic.py" "$1" "$2" "$2.tmp" && mv "$2.tmp" "$2"
}

headless() {
    nix shell --inputs-from "$root" nixpkgs#ghidra -c ghidra-analyzeHeadless "$@"
}

case $cmd in
    decompile)
        [ $# -ge 1 ] || usage
        if [ -d "$proj/$name.rep" ]; then
            src=(-process "$name")
        else
            src=(-import "$bin" -processor 'SuperH4:LE:32:default')
        fi
        headless "$proj" "$name" "${src[@]}" -noanalysis -scriptPath "$root/tools/ghidra" \
            -postScript DecompileAt.java "$@" 2>&1 |
            awk '/DecompileAt.java> /{on=1} /^(INFO|WARN|ERROR) /&&!/DecompileAt.java> /{on=0} on' |
            sed -e 's/^INFO  DecompileAt.java> //' -e 's/ (GhidraScript) *$//'
        ;;
    export)
        [ $# -eq 1 ] || usage
        out=$(realpath -m "$1")
        pname=$(basename "$out" .c)
        if [ -d "$proj/$pname-full.rep" ]; then
            src=(-process -noanalysis)
        else
            src=(-import "$bin" -processor 'SuperH4:LE:32:default' -analysisTimeoutPerFile 900
                ${GHIDRA_PRESCRIPT:+-preScript "$GHIDRA_PRESCRIPT"})
        fi
        headless "$proj" "$pname-full" "${src[@]}" \
            -scriptPath "$root/tools/ghidra" -postScript FindFunctions.java -postScript ExportC.java "$out" \
            > "$proj/$pname-export.log" 2>&1
        if [ "$(od -An -tu2 -j16 -N2 "$bin" | tr -d ' ')" = 3 ]; then
            pic "$bin" "$out"
        fi
        echo "$out"
        ;;
    pic)
        [ $# -eq 1 ] || usage
        pic "$bin" "$(realpath "$1")"
        ;;
    *) usage ;;
esac
