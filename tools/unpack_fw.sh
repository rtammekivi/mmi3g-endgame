#!/usr/bin/env bash
set -euo pipefail

root=$(cd "$(dirname "$0")/.." && pwd)
usage='usage: unpack_fw.sh <package> <firmware dir>'
pkg=$("$root/tools/fw_pkg.sh" "${1:?$usage}")
dest=${2:?$usage}
prefix=3gh-k0257/0257_6---5th_3_MU9308_

[ -f "$pkg/metainfo2.txt" ] || { echo "no K0257_6 update at $pkg (research/SOURCE.md: Setup)" >&2; exit 1; }
(cd "$pkg" && sha256sum -c --quiet "$root/layout/fw.sha256") || { echo "$pkg: not the stock K0257_6 update (layout/fw.sha256)" >&2; exit 1; }
[ ! -L "$dest" ] || { echo "$dest is a symlink; remove it to unpack the update there" >&2; exit 1; }

for part in ifs-root:ifs ifs-emg:ifs efs-system:efs; do
    name=${part%:*} kind=${part#*:}
    out=$dest/$prefix${name}_41
    rm -rf "$out"
    mkdir -p "$(dirname "$out")"
    python3 -I "$root/tools/${kind}_extract.py" "$pkg/MU9308/$name/41/default/$name.$kind" "$out" > /dev/null
done

want=$(cut -d' ' -f3- "$root/layout/firmware.sha256" | LC_ALL=C sort)
have=$(cd "$dest" && find -L 3gh-k0257 -type f | LC_ALL=C sort)
if [ "$want" != "$have" ]; then
    diff <(echo "$want") <(echo "$have") | head -20 >&2
    echo "$dest: unpacked files differ from layout/firmware.sha256" >&2
    exit 1
fi
(cd "$dest" && sha256sum -c --quiet "$root/layout/firmware.sha256")
echo "$dest/3gh-k0257: ifs-root, ifs-emg and efs-system unpacked, identical to layout/firmware.sha256"
