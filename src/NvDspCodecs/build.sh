#!/usr/bin/env bash
set -euo pipefail
root=$(cd "$(dirname "$0")/../.." && pwd)
. "$root/tools/fw.sh" "${2:?usage: build.sh <outdir> <firmware>}"
out=${1:?usage: build.sh <outdir> <firmware>}
orig=$root/firmware/${FW_TREE}efs-system_41/etc/NvDspCodecs.elf
rm -rf "$out"
mkdir -p "$out"
src=$root/src/NvDspCodecs
bu=$BINUTILS_TIC6X/bin/tic6x-elf
"$GCC_TIC6X/bin/tic6x-elf-gcc" -march=c64x -O2 -Wall -Wextra -Wno-missing-field-initializers -ffreestanding -fno-builtin \
    -mlong-calls -msdata=none -I"$src/pcipic" -S -o "$out/pcipic.s" "$src/pcipic/pcipic.c"
"$bu-as" -march=c64x -o "$out/pcipic.o" "$out/pcipic.s"
"$bu-as" -march=c64x -o "$out/entry.o" "$src/pcipic/entry.s"
"$bu-ld" --no-warn-rwx-segments -T "$src/pcipic/pcipic.ld" -o "$out/pcipic.elf" "$out/entry.o" "$out/pcipic.o"
"$bu-objcopy" -O binary "$out/pcipic.elf" "$out/pcipic.bin"
python3 -I "$root/tools/dsp_patch.py" "$orig" "$src/patches.txt" "$out/NvDspCodecs.elf" "$out/pcipic.bin" 8001be00
