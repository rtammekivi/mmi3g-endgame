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

changes=$(awk -v h="## $ver" '$0 == h { on = 1; next } /^## / { on = 0 } on' CHANGELOG.md | sed '/./,$!d')
[ -n "$changes" ] || { echo "CHANGELOG.md: no section \"## $ver\"" >&2; exit 1; }

notes=$(mktemp)
trap 'rm -f "$notes"' EXIT
printf '%s\n\n[Install](https://github.com/rtammekivi/mmi3g-endgame/blob/%s/INSTALL.md)\n' "$changes" "$tag" > "$notes"

git tag "$tag"
git push origin "$tag"
gh release create "$tag" "$zip" --title "mmi3g-endgame $ver" --notes-file "$notes"
