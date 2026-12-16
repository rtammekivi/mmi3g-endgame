#!/usr/bin/env bash
# usage: tools/j2c_hmi.sh [outdir] inside nix develop: the HMI (out/lsd/orig.jar, from tools/lsd.py gen) translated and built for the MMI as <outdir>/lsd-j2c
set -euo pipefail
root=$(cd "$(dirname "$0")/.." && pwd)
out=$(realpath -m "${1:-$root/out/j2c/hmi}")
gen=$root/out/j2c/lsd
[ -f "$root/out/lsd/orig.jar" ] || { echo "out/lsd/orig.jar missing: run tools/lsd.py gen --no-decompile" >&2; exit 1; }
mkdir -p "$out" "$gen"
rm -f "$out/lsd-j2c"
python3 "$root/tools/j2c.py" --cp "$root/out/lsd/orig.jar" --main de/dreisoft/lsd/LSD --out "$gen" | tail -1
"$root/tools/j2c_sh4.sh" "$gen" "$out/lsd-j2c" 2>&1 | grep -v 'warning' || true
[ -x "$out/lsd-j2c" ]
ls -la "$out/lsd-j2c"
