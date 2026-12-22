#!/usr/bin/env bash
set -euo pipefail

root=$(cd "$(dirname "$0")/.." && pwd)
cd "$root"
ver=$(sed -n 's/^ifs-root=//p' version.txt)
tag=v$ver

zips=()
for fw in hnav bnav; do
    . tools/fw.sh "$fw"
    for key in ifs-root efs-system; do
        [ "$(sed -n "s/^$key=//p" "$FW_VERSION")" = "$ver" ] || { echo "$FW_VERSION: $key is not $ver (version.txt)" >&2; exit 1; }
    done
    release=$(tools/release_name.sh "$fw")
    zip=$FW_OUT/$release.zip
    [ -f "$zip" ] || { echo "$zip: missing; run make release $fw first" >&2; exit 1; }
    python3 -I -c 'import sys, zipfile; sys.stdout.buffer.write(zipfile.ZipFile(sys.argv[1]).read("metainfo2.txt"))' "$zip" |
        tr -d '\r' | grep -x "release = \"$release\"" > /dev/null || { echo "$zip: not built as $release" >&2; exit 1; }
    zips+=("$zip")
    zip=$FW_OUT/${FW_NAME}_restore.zip
    [ -f "$zip" ] || { echo "$zip: missing; run make restore $fw first" >&2; exit 1; }
    zips+=("$zip")
done
git diff --quiet HEAD -- || { echo "uncommitted changes" >&2; exit 1; }
git fetch -q origin main
[ "$(git rev-parse HEAD)" = "$(git rev-parse origin/main)" ] || { echo "HEAD is not origin/main; push first" >&2; exit 1; }
! git rev-parse -q --verify "refs/tags/$tag" > /dev/null || { echo "$tag already exists; bump version.txt" >&2; exit 1; }

changes=$(awk -v h="## $ver" '$0 == h { on = 1; next } /^## / { on = 0 } on' CHANGELOG.md | sed '/./,$!d')
[ -n "$changes" ] || { echo "CHANGELOG.md: no section \"## $ver\"" >&2; exit 1; }

notes=$(mktemp)
trap 'rm -f "$notes"' EXIT
printf '%s\n\n> [!WARNING]\n> Pick the zip for your unit:\n> - HNav_endgame_%s.zip: 3G High\n> - BNav_endgame_%s.zip: 3G Basic\n>\n> The restore zips go back to the stock firmware.\n>\n> The BNav zips have not been tested on a real unit.\n' "$changes" "$ver" "$ver" > "$notes"

git tag "$tag"
git push origin "$tag"
gh release create "$tag" "${zips[@]}" --prerelease --title "mmi3g-endgame $ver" --notes-file "$notes"
