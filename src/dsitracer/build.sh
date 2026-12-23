#!/usr/bin/env bash
set -euo pipefail
root=$(cd "$(dirname "$0")/../.." && pwd)
out=${1:?usage: build.sh <outdir>}
rm -rf "$out"
mkdir -p "$out"
python3 "$root/tools/dsitracer.py" build --lsd "$root/out/build-hnav/lsd/lsd.jar"
python3 "$root/tools/dsitracer.py" jar
cp "$root/out/dsitracer/DSITracer.jar" "$out/DSITracer.jar"
