#!/usr/bin/env bash
set -euo pipefail
root=$(cd "$(dirname "$0")/../.." && pwd)
src=$root/src/config
ifs=$root/firmware/3gh-k0257/0257_6---5th_3_MU9308_ifs-root_41
efs=$root/firmware/3gh-k0257/0257_6---5th_3_MU9308_efs-system_41
out=${1:?usage: build.sh <outdir>}
rm -rf "$out"
mkdir -p "$out"
cp "$src/lsd.sh" "$src/mme_data.sql" "$src/PSSBSSProcess.sh" "$src/pss.cfg" "$out/"
sed -e 's/^BSS_A2DP.UseInternalSbcDecoder = NO$/BSS_A2DP.UseInternalSbcDecoder = YES/' \
    -e '/^BSS_A2DP.AdditionalDecoders = /d' \
    -e 's/^\(BSS_A2DP.AudioSink1   = .*, STREAM\)$/\1, SRC_Config1/' "$src/pss.cfg" > "$out/pss_pcm.cfg"
grep -qx 'BSS_A2DP.UseInternalSbcDecoder = YES' "$out/pss_pcm.cfg"
grep -qx 'BSS_A2DP.AudioSink1   = 0, 0, Sample, 3,   672, 20, 8192, 20, STREAM, SRC_Config1' "$out/pss_pcm.cfg"
! grep -q '^BSS_A2DP.AdditionalDecoders' "$out/pss_pcm.cfg"
iv=$(sed -n 's/^ifs-root=//p' "$root/version.txt")
ev=$(sed -n 's/^efs-system=//p' "$root/version.txt")
sed "s/^version = 1076\$/version = $iv/" "$ifs/mnt/ifs-root/etc/version/ifs-root-version.txt" > "$out/ifs-root-version.txt"
sed "s/^version = 1076\$/version = $ev/" "$efs/etc/version/efs-system-version.txt" > "$out/efs-system-version.txt"
sed -e "s/^ifs-root-version = 1076\$/ifs-root-version = $iv/" -e "s/^efs-system-version = 1076\$/efs-system-version = $ev/" \
    "$efs/etc/version/MainUnit-version.txt" > "$out/MainUnit-version.txt"
grep -qx "version = $iv" "$out/ifs-root-version.txt"
grep -qx "version = $ev" "$out/efs-system-version.txt"
grep -qx "ifs-root-version = $iv" "$out/MainUnit-version.txt"
grep -qx "efs-system-version = $ev" "$out/MainUnit-version.txt"
