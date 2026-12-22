#!/usr/bin/env bash
set -euo pipefail

root=$(cd "$(dirname "$0")/.." && pwd)
usage='usage: release.sh <package> <card> <zip>'
pkg=$("$root/tools/fw_pkg.sh" "${1:?$usage}" hnav)
card=$(cd "${2:?$usage}" && pwd)
zip=$(realpath -m "${3:?$usage}")
name=$(basename "$zip" .zip)

command -v xdelta3 > /dev/null || { echo "xdelta3 not found (nix shell nixpkgs#xdelta)" >&2; exit 1; }
(cd "$pkg" && sha256sum -c --quiet "$root/layout/fw.sha256") || { echo "$pkg: not the stock K0257_6 update (layout/fw.sha256)" >&2; exit 1; }
want=$(cut -c67- "$root/layout/fw.sha256" | LC_ALL=C sort)
have=$(cd "$card" && find . -type f | sed 's,^\./,,' | LC_ALL=C sort)
[ "$want" = "$have" ] || { diff <(echo "$want") <(echo "$have") >&2; echo "$card: files differ from the stock update" >&2; exit 1; }

tmp=$(mktemp -d)
trap 'rm -rf "$tmp"' EXIT
out=$tmp/$name
mkdir -p "$out/patches"
cp "$root/layout/fw.sha256" "$out/stock.sha256"
(cd "$card" && echo "$want" | while read -r f; do sha256sum "$f"; done) > "$out/card.sha256"
echo "$want" | while read -r f; do
    cmp -s "$pkg/$f" "$card/$f" && continue
    mkdir -p "$out/patches/$(dirname "$f")"
    xdelta3 -e -9 -S none -s "$pkg/$f" "$card/$f" "$out/patches/$f.xdelta"
done
install -m 755 "$root/tools/release_apply.sh" "$out/apply.sh"
sed 's/$/\r/' "$root/tools/release_apply.bat" > "$out/apply.bat"
cp "$root/version.txt" "$out/version.txt"

rm -f "$zip"
mkdir -p "$(dirname "$zip")"
(cd "$tmp" && python3 -I -m zipfile -c "$zip" "$name")
echo "$zip: $(cd "$out/patches" && find . -name '*.xdelta' | sed 's,^\./,,;s,\.xdelta$,,' | tr '\n' ' ')"
