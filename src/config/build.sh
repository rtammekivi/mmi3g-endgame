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
cp "$src/PSSBSSProcess.sh" "$out/"
if [ "$fw_id" = hnav ]; then
    cp "$src/lsd.sh" "$src/mme_data.sql" "$src/pss.cfg" "$src/vdev-logvolmgr.sh" "$src/endgame-qr.png" "$out/"
    cp "$ifs/mnt/ifs-root/usr/bin/vdev-logvolmgr" "$out/vdev-logvolmgr"
    chmod 0755 "$out/vdev-logvolmgr"
    sed 's/^BSS_A2DP.AdditionalDecoders = 0, 0x[0-9A-F]*$/&, 2, 0x80018C83E800/' "$src/pss.cfg" > "$out/pss_aac.cfg"
    grep -qx 'BSS_A2DP.AdditionalDecoders = 0, 0x[0-9A-F]*, 2, 0x80018C83E800' "$out/pss_aac.cfg"
    cfgs=(pss pss_aac)
else
    sed 's/-Xmo16384k \(.*\) -Xmx18432k/-Xmo6144k \1 -Xmx8192k/' "$src/lsd.sh" > "$out/lsd.sh"
    grep -q -- '-Xmo6144k .* -Xmx8192k' "$out/lsd.sh"
    sed "s|^--\(INSERT INTO slots.*VALUES('/dev/wms/player\)1'|\110'|" "$efs/mme/db/mme_data.sql" > "$out/mme_data.sql"
    grep -q "^INSERT INTO slots.*VALUES('/dev/wms/player10', 1, '', 9 );" "$out/mme_data.sql"
    sed -e 's/^BSS_A2DP.UseInternalSbcDecoder = NO$/BSS_A2DP.UseInternalSbcDecoder = YES/' \
        -e '/^BSS_A2DP.AdditionalDecoders = /d' \
        -e 's/^BSS_A2DP.AudioSink1 .* STREAM$/&, SRC_Config1/' \
        -e 's/^\(BSS_A2DP.SRC_Config1_frequencies *=\).*/\1 44100/' "$src/pss.cfg" > "$out/pss.cfg"
    grep -qx 'BSS_A2DP.UseInternalSbcDecoder = YES' "$out/pss.cfg"
    grep -q '^BSS_A2DP.AudioSink1 .* STREAM, SRC_Config1$' "$out/pss.cfg"
    grep -q '^BSS_A2DP.SRC_Config1_frequencies *= 44100$' "$out/pss.cfg"
    cp "$src/endgame-qr-basic.png" "$out/endgame-qr.png"
    cfgs=(pss)
fi
for c in "${cfgs[@]}"; do
    sed -e 's/^MonitorService.LogFileSize = -1$/MonitorService.LogFileSize = 600000\nMonitorService.LogFileCount = 5/' \
        -e 's|^MonitorService.LogFileName = /hbsystem/multicore/temic/0$|MonitorService.LogFileName = /tmp/psslog|' \
        -e 's/^MonitorService.MonitoringEnable = 0$/MonitorService.MonitoringEnable = 1/' "$out/$c.cfg" > "$out/${c}_mon.cfg"
    grep -qx 'MonitorService.LogFileSize = 600000' "$out/${c}_mon.cfg"
    grep -qx 'MonitorService.LogFileCount = 5' "$out/${c}_mon.cfg"
    grep -qx 'MonitorService.LogFileName = /tmp/psslog' "$out/${c}_mon.cfg"
    grep -qx 'MonitorService.MonitoringEnable = 1' "$out/${c}_mon.cfg"
done
stock=$(sed -n 's/^version = //p' "$ifs/mnt/ifs-root/etc/version/ifs-root-version.txt")
iv=$(sed -n 's/^ifs-root=//p' "$root/$FW_VERSION")
ev=$(sed -n 's/^efs-system=//p' "$root/$FW_VERSION")
sed "s/^version = $stock\$/version = $iv/" "$ifs/mnt/ifs-root/etc/version/ifs-root-version.txt" > "$out/ifs-root-version.txt"
sed "s/^version = $stock\$/version = $ev/" "$efs/etc/version/efs-system-version.txt" > "$out/efs-system-version.txt"
sed -e "s/^ifs-root-version = $stock\$/ifs-root-version = $iv/" -e "s/^efs-system-version = $stock\$/efs-system-version = $ev/" \
    "$efs/etc/version/MainUnit-version.txt" > "$out/MainUnit-version.txt"
grep -qx "version = $iv" "$out/ifs-root-version.txt"
grep -qx "version = $ev" "$out/efs-system-version.txt"
grep -qx "ifs-root-version = $iv" "$out/MainUnit-version.txt"
grep -qx "efs-system-version = $ev" "$out/MainUnit-version.txt"
