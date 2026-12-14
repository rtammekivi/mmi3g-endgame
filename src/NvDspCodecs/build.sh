#!/usr/bin/env bash
set -euo pipefail
root=$(cd "$(dirname "$0")/../.." && pwd)
out=${1:?usage: build.sh <outdir>}
orig=$root/firmware/3gh-k0257/0257_6---5th_3_MU9308_efs-system_41/etc/NvDspCodecs.elf
rm -rf "$out"
mkdir -p "$out"
python3 -I "$root/tools/dsp_patch.py" "$orig" "$root/src/NvDspCodecs/patches.txt" "$out/NvDspCodecs720.elf"
cat "$root/src/NvDspCodecs/patches.txt" "$root/src/NvDspCodecs/patches-800.txt" > "$out/patches-800.txt"
python3 -I "$root/tools/dsp_patch.py" "$orig" "$out/patches-800.txt" "$out/NvDspCodecs.elf"
