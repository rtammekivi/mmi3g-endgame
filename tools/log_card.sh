#!/usr/bin/env bash
set -euo pipefail

root=$(cd "$(dirname "$0")/.." && pwd)
[ $# -eq 1 ] || { echo "usage: log_card.sh <card directory>" >&2; exit 1; }
card=$1
repo=https://github.com/DrGER2/MMI3G-Navdb-Unblocker.git
rev=ca27a5fb088dc1c018e135ed5b13bf29a5cc246a
cache=$root/.cache/navdb-unblocker

if [ "$(git -C "$cache" rev-parse HEAD 2>/dev/null)" != "$rev" ]; then
    rm -rf "$cache"
    git init -q "$cache"
    git -C "$cache" fetch -q --depth 1 "$repo" "$rev"
    git -C "$cache" checkout -q FETCH_HEAD
fi

font=$(nix build --no-link --print-out-paths --inputs-from "$root" nixpkgs#dejavu_fonts.minimal)/share/fonts/truetype/DejaVuSans.ttf
mkdir -p "$card/bin" "$card/lib"
nix shell --inputs-from "$root" nixpkgs#imagemagick -c magick -size 800x480 xc:black \
    -fill 'rgb(20,120,50)' -draw 'rectangle 0,0 800,90' -font "$font" -fill white \
    -pointsize 44 -annotate +40+62 'A2DP logs' -pointsize 64 -annotate +40+220 'Copied' \
    -pointsize 30 -annotate +40+320 'Press any button, then remove the card.' -depth 8 "PNG24:$card/lib/logs-done.png"
cp "$cache/script/bin/showScreen" "$card/bin/showScreen"
python3 -I "$root/tools/copie_scr.py" "$root/tools/a2dp_logs.sh" "$card/copie_scr.sh"
