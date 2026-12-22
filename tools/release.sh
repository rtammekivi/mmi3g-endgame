#!/usr/bin/env bash
set -euo pipefail

root=$(cd "$(dirname "$0")/.." && pwd)
usage='usage: release.sh <package> <card> <zip>'
pkg=$("$root/tools/fw_pkg.sh" "${1:?$usage}" hnav)
card=$(cd "${2:?$usage}" && pwd)
zip=$(realpath -m "${3:?$usage}")

(cd "$pkg" && sha256sum -c --quiet "$root/layout/fw.sha256") || { echo "$pkg: not the stock K0257_6 update (layout/fw.sha256)" >&2; exit 1; }
want=$(cut -c67- "$root/layout/fw.sha256" | LC_ALL=C sort)
have=$(cd "$card" && find . -type f | sed 's,^\./,,' | LC_ALL=C sort)
[ "$want" = "$have" ] || { diff <(echo "$want") <(echo "$have") >&2; echo "$card: files differ from the stock update" >&2; exit 1; }

rm -f "$zip"
mkdir -p "$(dirname "$zip")"
echo "$want" | python3 -I -c '
import shutil, sys, zipfile
with zipfile.ZipFile(sys.argv[1], "w") as z:
    for f in sys.stdin.read().split():
        i = zipfile.ZipInfo(f, (1980, 1, 1, 0, 0, 0))
        i.compress_type = zipfile.ZIP_DEFLATED
        with open(sys.argv[2] + "/" + f, "rb") as src, z.open(i, "w") as dst:
            shutil.copyfileobj(src, dst)
' "$zip" "$card"
python3 -I -m zipfile -t "$zip" > /dev/null
echo "$zip: $(echo "$want" | while read -r f; do cmp -s "$pkg/$f" "$card/$f" || echo "$f"; done | tr '\n' ' ')"
