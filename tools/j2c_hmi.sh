#!/usr/bin/env bash
# usage: tools/j2c_hmi.sh [jar] [outdir] inside nix develop: the HMI jar (out/build/lsd/lsd.jar, from make lsd) translated and built for the MMI as <outdir>/lsd-j2c
set -euo pipefail
root=$(cd "$(dirname "$0")/.." && pwd)
jar=$(realpath -m "${1:-$root/out/build/lsd/lsd.jar}")
out=$(realpath -m "${2:-$root/out/build/j2c}")
gen=$out/gen
[ -f "$jar" ] || { echo "$jar missing: run make lsd" >&2; exit 1; }
mkdir -p "$out" "$gen"
rm -f "$out/lsd-j2c"
python3 "$root/tools/j2c.py" --cp "$jar" --main de/dreisoft/lsd/LSD --out "$gen" | tail -1
"$root/tools/j2c_sh4.sh" "$gen" "$out/lsd-j2c" 2>&1 | grep -v 'warning' || true
[ -x "$out/lsd-j2c" ]
ls -la "$out/lsd-j2c"
