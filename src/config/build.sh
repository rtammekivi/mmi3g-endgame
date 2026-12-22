#!/usr/bin/env bash
set -euo pipefail
root=$(cd "$(dirname "$0")/../.." && pwd)
. "$root/tools/fw.sh" "${2:?usage: build.sh <outdir> <firmware>}"
src=$root/src/config
ifs=$root/firmware/${FW_TREE}ifs-root_41
efs=$root/firmware/${FW_TREE}efs-system_41
out=${1:?usage: build.sh <outdir> <firmware>}
rm -rf "$out"
mkdir -p "$out"
cp "$src/lsd.sh" "$src/mme_data.sql" "$src/PSSBSSProcess.sh" "$src/pss.cfg" "$out/"
iv=$(sed -n 's/^ifs-root=//p' "$root/$FW_VERSION")
ev=$(sed -n 's/^efs-system=//p' "$root/$FW_VERSION")
sed "s/^version = 1076\$/version = $iv/" "$ifs/mnt/ifs-root/etc/version/ifs-root-version.txt" > "$out/ifs-root-version.txt"
sed "s/^version = 1076\$/version = $ev/" "$efs/etc/version/efs-system-version.txt" > "$out/efs-system-version.txt"
sed -e "s/^ifs-root-version = 1076\$/ifs-root-version = $iv/" -e "s/^efs-system-version = 1076\$/efs-system-version = $ev/" \
    "$efs/etc/version/MainUnit-version.txt" > "$out/MainUnit-version.txt"
grep -qx "version = $iv" "$out/ifs-root-version.txt"
grep -qx "version = $ev" "$out/efs-system-version.txt"
grep -qx "ifs-root-version = $iv" "$out/MainUnit-version.txt"
grep -qx "efs-system-version = $ev" "$out/MainUnit-version.txt"
