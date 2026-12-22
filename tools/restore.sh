#!/usr/bin/env bash
set -euo pipefail

root=$(cd "$(dirname "$0")/.." && pwd)
usage='usage: restore.sh <package> <firmware> <zip>'
. "$root/tools/fw.sh" "${2:?$usage}"
pkg=$("$root/tools/fw_pkg.sh" "${1:?$usage}" "$fw_id")
zip=$(realpath -m "${3:?$usage}")

(cd "$pkg" && sha256sum -c --quiet "$root/$FW_PKG_SUMS") || { echo "$pkg: not the stock $FW_NAME update ($FW_PKG_SUMS)" >&2; exit 1; }
card=$(mktemp -d)
trap 'rm -rf "$card"' EXIT
IFS=, read -ra units <<< "$FW_CARD"
cp -rL "$pkg/metainfo2.txt" "${units[@]/#/$pkg/}" "$card/"
chmod -R u+w "$card"
python3 -I "$root/tools/fw_metainfo.py" "$card/metainfo2.txt" "$FW_MU" common:checkIfNotEqual=true

cut -c67- "$root/$FW_PKG_SUMS" | LC_ALL=C sort | "$root/tools/card_zip.sh" "$card" "$zip"
echo "$zip: stock $FW_NAME, metainfo2.txt with checkIfNotEqual"
