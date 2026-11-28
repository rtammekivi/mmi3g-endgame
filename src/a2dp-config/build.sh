#!/usr/bin/env bash
set -euo pipefail
root=$(cd "$(dirname "$0")/../.." && pwd)
efs=$root/firmware/3gh-k0257/0257_6---5th_3_MU9308_efs-system_41
out=${1:?usage: build.sh <outdir>}
rm -rf "$out"
mkdir -p "$out"
cp "$root/src/a2dp-config/pss.cfg" "$root/src/a2dp-config/PSSBSSProcess.sh" "$out/"
old="--INSERT INTO slots(path,zoneid, name, slottype) VALUES('/dev/wms/player1', 1, '', 9 );"
[ "$(grep -cxF -- "$old" "$efs/mme/db/mme_data.sql")" = 1 ]
sed "s|^--INSERT INTO slots(path,zoneid, name, slottype) VALUES('/dev/wms/player1', 1, '', 9 );\$|INSERT INTO slots(path,zoneid, name, slottype) VALUES('/dev/wms/player10', 1, '', 9 );|" \
    "$efs/mme/db/mme_data.sql" > "$out/mme_data.sql"
! cmp -s "$efs/mme/db/mme_data.sql" "$out/mme_data.sql"
[ "$(grep -cx '## images reside in file-system' "$efs/lsd/lsd.sh")" = 1 ]
sed '/^## images reside in file-system$/i VMOPTIONS="$VMOPTIONS -Dmedia.config.bt=installed"' "$efs/lsd/lsd.sh" > "$out/lsd.sh"
grep -qx 'VMOPTIONS="$VMOPTIONS -Dmedia.config.bt=installed"' "$out/lsd.sh"
ifs=$root/firmware/3gh-k0257/0257_6---5th_3_MU9308_ifs-root_41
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
