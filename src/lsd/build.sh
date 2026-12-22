#!/usr/bin/env bash
set -euo pipefail
root=$(cd "$(dirname "$0")/../.." && pwd)
out=${1:?usage: build.sh <outdir> <firmware>}
export LSD_FW=${2:?usage: build.sh <outdir> <firmware>}
work=$root/out/lsd
[ "$LSD_FW" = hnav ] || work+=-$LSD_FW
rm -rf "$out"
mkdir -p "$out"
python3 "$root/tools/lsd.py" ref
python3 "$root/tools/lsd.py" build
python3 "$root/tools/lsd.py" jxe --vendor
cp "$work/lsd.jxe" "$out/lsd.jxe"
cp "$work/lsd.jar" "$out/lsd.jar"
