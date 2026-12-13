#!/usr/bin/env bash
set -euo pipefail
root=$(cd "$(dirname "$0")/../.." && pwd)
out=${1:?usage: build.sh <outdir>}
rm -rf "$out"
mkdir -p "$out"
python3 -I "$root/tools/dsp_patch.py" "$root/firmware/3gh-k0257/0257_6---5th_3_MU9308_efs-system_41/etc/NvDspCodecs.elf" \
    "$root/src/NvDspCodecs/patches.txt" "$out/NvDspCodecs.elf"
