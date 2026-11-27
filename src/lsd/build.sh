#!/usr/bin/env bash
set -euo pipefail
root=$(cd "$(dirname "$0")/../.." && pwd)
out=${1:?usage: build.sh <outdir>}
rm -rf "$out"
mkdir -p "$out"
python3 "$root/tools/lsd.py" ref
python3 "$root/tools/lsd.py" build
python3 "$root/tools/lsd.py" jxe --vendor
cp "$root/out/lsd/lsd.jxe" "$out/lsd.jxe"
cp "$root/out/lsd/lsd.jar" "$out/lsd.jar"
