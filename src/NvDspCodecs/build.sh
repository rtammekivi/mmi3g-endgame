#!/usr/bin/env bash
set -euo pipefail
root=$(cd "$(dirname "$0")/../.." && pwd)
. "$root/tools/fw.sh" "${2:?usage: build.sh <outdir> <firmware>}"
out=${1:?usage: build.sh <outdir> <firmware>}
orig=$root/firmware/${FW_TREE}efs-system_41/etc/NvDspCodecs.elf
rm -rf "$out"
mkdir -p "$out"
python3 -I "$root/tools/dsp_patch.py" "$orig" "$root/src/NvDspCodecs/patches.txt" "$out/NvDspCodecs720.elf"
cat "$root/src/NvDspCodecs/patches.txt" "$root/src/NvDspCodecs/patches-800.txt" > "$out/patches-800.txt"
python3 -I "$root/tools/dsp_patch.py" "$orig" "$out/patches-800.txt" "$out/NvDspCodecs.elf"
