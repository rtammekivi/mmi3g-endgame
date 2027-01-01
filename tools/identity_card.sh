#!/usr/bin/env bash
set -euo pipefail

root=$(cd "$(dirname "$0")/.." && pwd)
usage='usage: identity_card.sh <card directory> [zip]'
card=${1:?$usage}
zip=${2:-}
[ -z "$zip" ] || [ ! -e "$card" ] || { echo "$card: the zip needs a new directory" >&2; exit 1; }
show=$root/out/build-hnav-eu/showScreen/showScreen
[ -f "$show" ] || { echo "$show missing: make showScreen" >&2; exit 1; }

font=$(nix build --no-link --print-out-paths --inputs-from "$root" nixpkgs#dejavu_fonts.minimal)/share/fonts/truetype/DejaVuSans.ttf
mkdir -p "$card/bin" "$card/lib"
screen() {
    nix shell --inputs-from "$root" nixpkgs#imagemagick -c magick -size 800x480 xc:black \
        -fill "$2" -draw 'rectangle 0,0 800,90' -font "$font" -fill white \
        -pointsize 44 -annotate +40+62 'CarPlay identity' -pointsize 64 -annotate +40+220 "$3" \
        -pointsize 30 -interline-spacing 14 -annotate +40+310 "$4" -depth 8 "PNG24:$card/lib/identity-$1.png"
}
screen done 'rgb(20,120,50)' 'Installed' 'Remove the card and delete the two files from it.'
screen missing 'rgb(160,30,30)' 'Files missing' 'The card needs certificate.p7b and identity.pk8.'
screen invalid 'rgb(160,30,30)' 'Files not valid' 'The key does not fit the certificate.'
screen firmware 'rgb(160,30,30)' 'Not installed' 'This firmware has no CarPlay.'
screen fail 'rgb(160,30,30)' 'Not installed' 'The files could not be copied to the unit.'
cp "$show" "$card/bin/showScreen"
python3 -I "$root/tools/copie_scr.py" "$root/tools/carplay_identity.sh" "$card/copie_scr.sh"
sed 's/$/\r/' "$root/tools/carplay_identity.txt" > "$card/README.txt"
if [ -n "$zip" ]; then
    files=$(cd "$card" && find . -type f | sed 's,^\./,,' | LC_ALL=C sort)
    ! grep -iE '\.(p7b|pk8|pem|key|der|crt|cer)$' <<< "$files" || { echo "$card: holds an identity" >&2; exit 1; }
    "$root/tools/card_zip.sh" "$card" "$zip" <<< "$files"
fi
echo "$card: add certificate.p7b and identity.pk8 next to copie_scr.sh"
