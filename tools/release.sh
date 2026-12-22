#!/usr/bin/env bash
set -euo pipefail

root=$(cd "$(dirname "$0")/.." && pwd)
usage='usage: release.sh <package> <firmware> <card> <zip> <endgame.txt>'
. "$root/tools/fw.sh" "${2:?$usage}"
pkg=$("$root/tools/fw_pkg.sh" "${1:?$usage}" "$fw_id")
card=$(cd "${3:?$usage}" && pwd)
zip=$(realpath -m "${4:?$usage}")
build=$(sed -n 's/^build=//p' "${5:?$usage}")
case $build in
    '' | unknown | *-dirty) echo "build $build: release from a clean checkout (ENDGAME_BUILD=<commit> without .git)" >&2; exit 1 ;;
esac

(cd "$pkg" && sha256sum -c --quiet "$root/$FW_PKG_SUMS") || { echo "$pkg: not the stock $FW_NAME update ($FW_PKG_SUMS)" >&2; exit 1; }
want=$(cut -c67- "$root/$FW_PKG_SUMS" | LC_ALL=C sort)
have=$(cd "$card" && find . -type f | sed 's,^\./,,' | LC_ALL=C sort)
[ "$want" = "$have" ] || { diff <(echo "$want") <(echo "$have") >&2; echo "$card: files differ from the stock update" >&2; exit 1; }
release=$("$root/tools/release_name.sh" "$fw_id")
tr -d '\r' < "$card/metainfo2.txt" | grep -x "release = \"$release\"" > /dev/null || { echo "$card: not built as $release" >&2; exit 1; }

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
