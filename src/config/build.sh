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
cp "$src/lsd.sh" "$src/mme_data.sql" "$src/PSSBSSProcess.sh" "$src/pss.cfg" "$src/vdev-logvolmgr.sh" "$src/endgame-qr.png" "$out/"
cp "$ifs/mnt/ifs-root/usr/bin/vdev-logvolmgr" "$out/vdev-logvolmgr"
chmod 0755 "$out/vdev-logvolmgr"
sed 's/^BSS_A2DP.AdditionalDecoders = 0, 0x[0-9A-F]*$/&, 2, 0x80018C83E800/' "$src/pss.cfg" > "$out/pss_aac.cfg"
grep -qx 'BSS_A2DP.AdditionalDecoders = 0, 0x[0-9A-F]*, 2, 0x80018C83E800' "$out/pss_aac.cfg"
for c in pss pss_aac; do
    sed -e 's/^MonitorService.LogFileSize = -1$/MonitorService.LogFileSize = 600000\nMonitorService.LogFileCount = 5/' \
        -e 's|^MonitorService.LogFileName = /hbsystem/multicore/temic/0$|MonitorService.LogFileName = /tmp/psslog|' \
        -e 's/^MonitorService.MonitoringEnable = 0$/MonitorService.MonitoringEnable = 1/' "$out/$c.cfg" > "$out/${c}_mon.cfg"
    grep -qx 'MonitorService.LogFileSize = 600000' "$out/${c}_mon.cfg"
    grep -qx 'MonitorService.LogFileCount = 5' "$out/${c}_mon.cfg"
    grep -qx 'MonitorService.LogFileName = /tmp/psslog' "$out/${c}_mon.cfg"
    grep -qx 'MonitorService.MonitoringEnable = 1' "$out/${c}_mon.cfg"
done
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
