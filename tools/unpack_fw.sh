#!/usr/bin/env bash
set -euo pipefail

root=$(cd "$(dirname "$0")/.." && pwd)
usage='usage: unpack_fw.sh <package> <firmware dir> <firmware>'
. "$root/tools/fw.sh" "${3:?$usage}"
pkg=$("$root/tools/fw_pkg.sh" "${1:?$usage}" "$fw_id")
dest=${2:?$usage}

[ -f "$pkg/metainfo2.txt" ] || { echo "no $FW_NAME update at $pkg (research/SOURCE.md: Setup)" >&2; exit 1; }
(cd "$pkg" && sha256sum -c --quiet "$root/$FW_PKG_SUMS") || { echo "$pkg: not the stock $FW_NAME update ($FW_PKG_SUMS)" >&2; exit 1; }
[ ! -L "$dest" ] || { echo "$dest is a symlink; remove it to unpack the update there" >&2; exit 1; }

for part in ifs-root:ifs ifs-emg:ifs efs-system:efs; do
    name=${part%:*} kind=${part#*:}
    out=$dest/$FW_TREE${name}_41
    rm -rf "$out"
    mkdir -p "$(dirname "$out")"
    python3 -I "$root/tools/${kind}_extract.py" "$pkg/$FW_MU/$name/41/default/$name.$kind" "$out" > /dev/null
done

top=${FW_TREE%%/*}
want=$(cut -d' ' -f3- "$root/$FW_SUMS" | LC_ALL=C sort)
have=$(cd "$dest" && find -L "$top" -type f | LC_ALL=C sort)
if [ "$want" != "$have" ]; then
    diff <(echo "$want") <(echo "$have") | head -20 >&2
    echo "$dest: unpacked files differ from $FW_SUMS" >&2
    exit 1
fi
(cd "$dest" && sha256sum -c --quiet "$root/$FW_SUMS")
echo "$dest/$top: ifs-root, ifs-emg and efs-system unpacked, identical to $FW_SUMS"
