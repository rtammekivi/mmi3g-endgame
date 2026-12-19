#!/usr/bin/env bash
set -euo pipefail

here=$(cd "$(dirname "$0")" && pwd)
usage='usage: apply.sh <stock HNav_EU_K0257_6_D1 update> <card dir>'
stock=$(cd "${1:?$usage}" && pwd)
card=${2:?$usage}

if command -v sha256sum > /dev/null; then sha=(sha256sum); else sha=(shasum -a 256); fi
command -v xdelta3 > /dev/null || { echo "xdelta3 not found: install it (apt install xdelta3, brew install xdelta)" >&2; exit 1; }
[ ! -e "$card" ] || { echo "$card already exists" >&2; exit 1; }
(cd "$stock" && "${sha[@]}" -c --quiet "$here/stock.sha256") || { echo "$stock: not the stock HNav_EU_K0257_6_D1 update (the folder with metainfo2.txt, MU9307 and MU9308)" >&2; exit 1; }

mkdir -p "$card"
card=$(cd "$card" && pwd)
while read -r _ f; do
    mkdir -p "$card/$(dirname "$f")"
    if [ -f "$here/patches/$f.xdelta" ]; then
        xdelta3 -d -s "$stock/$f" "$here/patches/$f.xdelta" "$card/$f"
    else
        cp "$stock/$f" "$card/$f"
    fi
done < "$here/card.sha256"
(cd "$card" && "${sha[@]}" -c --quiet "$here/card.sha256") || { echo "$card: does not match card.sha256" >&2; exit 1; }
echo "$card: copy its contents to the root of an empty FAT32 SD card"
