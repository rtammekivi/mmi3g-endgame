#!/usr/bin/env bash
set -euo pipefail

root=$(cd "$(dirname "$0")/.." && pwd)
usage='usage: stock_release.sh <firmware> <new package dir>'
. "$root/tools/fw.sh" "${1:?$usage}"
out=${2:?$usage}
[ ! -e "$out" ] || { echo "$out already exists" >&2; exit 1; }

tmp=$(mktemp -d)
trap 'rm -rf "$tmp"' EXIT
curl -sSfL --retry 5 --retry-all-errors -o "$tmp/restore.zip" \
    "https://github.com/rtammekivi/mmi3g-endgame/releases/download/stock/${FW_NAME}_restore.zip"
mkdir -p "$out"
unzip -q "$tmp/restore.zip" -d "$out"
python3 -I "$root/tools/fw_metainfo.py" "$out/metainfo2.txt" "$FW_MU" common:checkIfNotEqual=
(cd "$out" && sha256sum -c --quiet "$root/$FW_PKG_SUMS")
echo "$out: stock $FW_NAME, identical to $FW_PKG_SUMS"
