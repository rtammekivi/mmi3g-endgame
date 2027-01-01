#!/usr/bin/env bash
set -euo pipefail

root=$(cd "$(dirname "$0")/.." && pwd)
cd "$root"
tag=${1:?usage: publish.sh <pushed tag, v<version>>}
ver=${tag#v}
sha=$(git rev-parse -q --verify "refs/tags/$tag^{commit}") || { echo "$tag: no such tag" >&2; exit 1; }

tmp=$(mktemp -d)
trap 'rm -rf "$tmp"' EXIT

run=$(gh run list --workflow build.yml --branch main --event push --status success --commit "$sha" --limit 1 --json databaseId --jq '.[].databaseId')
[ -n "$run" ] || { echo "$sha: no successful main build; tag the commit of a tested nightly" >&2; exit 1; }
gh run download "$run" -D "$tmp/zips"

zips=()
for unit in HNav_EU HNav_US HNav_CN BNav_EU; do
    release=${unit}_endgame_$ver
    zip=$(find "$tmp/zips" -name "$release.zip")
    [ -f "$zip" ] || { echo "run $run: no $release.zip; $sha was not built as $ver" >&2; exit 1; }
    unzip -p "$zip" metainfo2.txt | tr -d '\r' | grep -x "release = \"$release\"" > /dev/null || { echo "$zip: not built as $release" >&2; exit 1; }
    zips+=("$zip")
done
card=$(find "$tmp/zips" -name CarPlay_identity_card.zip)
[ -f "$card" ] || { echo "run $run: no CarPlay_identity_card.zip" >&2; exit 1; }
zips+=("$card")

gh api -H 'Accept: application/vnd.github.raw+json' 'repos/{owner}/{repo}/contents/CHANGELOG.md?ref=main' > "$tmp/changelog"
changes=$(awk -v h="## $ver" '$0 == h { on = 1; next } /^## / { on = 0 } on' "$tmp/changelog" | sed '/./,$!d')
[ -n "$changes" ] || { echo "CHANGELOG.md on main: nothing under \"## $ver\"" >&2; exit 1; }
printf '%s\n\n> [!WARNING]\n> Pick the zip for your unit:\n> - BNav_EU_endgame_%s.zip: 3G Basic\n> - HNav_CN_endgame_%s.zip: 3G High CN\n> - HNav_EU_endgame_%s.zip: 3G High EU\n> - HNav_US_endgame_%s.zip: 3G High US\n>\n> CarPlay_identity_card.zip is not firmware: it is the SD card that installs your own CarPlay identity (its README.txt).\n>\n> To go back to the stock firmware, use the zips in the [stock release](https://github.com/rtammekivi/mmi3g-endgame/releases/tag/stock).\n>\n> The BNav_EU, HNav_CN and HNav_US zips have not been tested on a real unit.\n' "$changes" "$ver" "$ver" "$ver" "$ver" > "$tmp/notes.md"

gh release create "$tag" "${zips[@]}" --verify-tag --latest --title "mmi3g-endgame $ver" --notes-file "$tmp/notes.md"
