#!/usr/bin/env bash
set -euo pipefail

root=$(cd "$(dirname "$0")/.." && pwd)
cd "$root"
ver=$(sed -n 's/^ifs-root=//p' version.txt)
zip=${1:-out/build/mmi3g-endgame-$ver.zip}
tag=v$ver
usage="usage: publish.sh [zip] (default out/build/mmi3g-endgame-$ver.zip from make release)"

[ -f "$zip" ] || { echo "$zip: missing; run make release first. $usage" >&2; exit 1; }
[ "$(sed -n 's/^efs-system=//p' version.txt)" = "$ver" ] || { echo "version.txt: ifs-root and efs-system differ" >&2; exit 1; }
python3 -I -c 'import sys, zipfile; sys.stdout.buffer.write(zipfile.ZipFile(sys.argv[1]).read(sys.argv[2]))' \
    "$zip" "$(basename "$zip" .zip)/version.txt" | cmp -s - version.txt || { echo "$zip: built from another version.txt" >&2; exit 1; }
git diff --quiet HEAD -- || { echo "uncommitted changes" >&2; exit 1; }
git fetch -q origin main
[ "$(git rev-parse HEAD)" = "$(git rev-parse origin/main)" ] || { echo "HEAD is not origin/main; push first" >&2; exit 1; }
! git rev-parse -q --verify "refs/tags/$tag" > /dev/null || { echo "$tag already exists; bump version.txt" >&2; exit 1; }

notes=$(mktemp)
trap 'rm -f "$notes"' EXIT
cat > "$notes" <<EOF
Card version $ver (ifs-root and efs-system) for the MMI 3G High with HNav_EU_K0257_6_D1 (A4 B8, A5, Q5). The zip
holds patches against the stock update, not the firmware.

1. Download "B8 firmware package to 0257_6.rar" from the
   [A5OC firmware thread](https://www.a5oc.com/threads/mmi-3g-3gp-navigation-6-36-0-and-firmware-updates-currently-2023-europe.176144/)
   and extract it.
2. Extract $(basename "$zip") and run \`bash apply.sh "<extracted>/0257_6 - 5th" card\` (Linux, macOS or WSL, with
   \`xdelta3\` installed). It refuses anything but the exact stock files and checks the card it writes.
3. Copy the contents of \`card\` to the root of an empty FAT32 SD card and flash it from the red engineering menu
   ([FLASHING.md](https://github.com/rtammekivi/mmi3g-endgame/blob/$tag/FLASHING.md)).

Back to stock: flash the extracted \`0257_6 - 5th\` folder as it is, the same way. The update offers a module whose
version differs from the installed one, and stock is 1076.
EOF

git tag "$tag"
git push origin "$tag"
gh release create "$tag" "$zip" --title "mmi3g-endgame $ver" --notes-file "$notes"
