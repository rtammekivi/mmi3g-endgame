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
done
git diff --quiet HEAD -- || { echo "uncommitted changes" >&2; exit 1; }
git fetch -q origin main
[ "$(git rev-parse HEAD)" = "$(git rev-parse origin/main)" ] || { echo "HEAD is not origin/main; push first" >&2; exit 1; }
! git rev-parse -q --verify "refs/tags/$tag" > /dev/null || { echo "$tag already exists; bump version.txt" >&2; exit 1; }

changes=$(awk -v h="## $ver" '$0 == h { on = 1; next } /^## / { on = 0 } on' CHANGELOG.md | sed '/./,$!d')
[ -n "$changes" ] || { echo "CHANGELOG.md: no section \"## $ver\"" >&2; exit 1; }

notes=$(mktemp)
trap 'rm -f "$notes"' EXIT
printf '%s\n\n> [!WARNING]\n> The update does not check which firmware the unit runs: install `HNav_endgame_%s.zip` only over HNav_EU_K0257_6_D1 and `BNav_endgame_%s.zip` only over BNav_EU_K0260_1_D1, or over an earlier mmi3g-endgame release on them. See [Install](https://github.com/rtammekivi/mmi3g-endgame/blob/%s/INSTALL.md).\n' "$changes" "$ver" "$ver" "$tag" > "$notes"

git tag "$tag"
git push origin "$tag"
gh release create "$tag" "${zips[@]}" --title "mmi3g-endgame $ver" --notes-file "$notes"
