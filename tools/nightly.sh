#!/usr/bin/env bash
set -euo pipefail

usage='usage: nightly.sh <commit> <HNav_EU zip> <HNav_US zip> <HNav_CN zip> <BNav_EU zip> <CarPlay_identity_card zip>'
sha=${1:?$usage}
shift
[ $# = 5 ] || { echo "$usage" >&2; exit 1; }

old=$(gh api 'repos/{owner}/{repo}/git/matching-refs/tags/nightly' --jq '.[] | select(.ref == "refs/tags/nightly") | .object.sha')
if [ -n "$old" ]; then
    status=$(gh api "repos/{owner}/{repo}/compare/$old...$sha" --jq .status)
    [ "$status" != behind ] || { echo "nightly is already at the newer $old"; exit 0; }
fi

tmp=$(mktemp -d)
trap 'rm -rf "$tmp"' EXIT
for zip in "$@"; do
    unit=$(basename "$zip")
    if [ "$unit" = CarPlay_identity_card.zip ]; then
        cp "$zip" "$tmp/"
        continue
    fi
    unit=${unit%%_endgame_*}
    case $unit in HNav_EU | HNav_US | HNav_CN | BNav_EU) ;; *) echo "$zip: not a release zip" >&2; exit 1 ;; esac
    cp "$zip" "$tmp/${unit}_endgame_nightly.zip"
done
for unit in HNav_EU HNav_US HNav_CN BNav_EU; do
    [ -f "$tmp/${unit}_endgame_nightly.zip" ] || { echo "no $unit zip" >&2; exit 1; }
done

[ -f "$tmp/CarPlay_identity_card.zip" ] || { echo "no CarPlay_identity_card zip" >&2; exit 1; }

cat > "$tmp/notes.md" <<EOF
The latest build of \`main\`, from $sha. Replaced on every merge.

> [!WARNING]
> Built automatically and not tested on a real unit.
>
> Pick the zip for your unit:
> - BNav_EU_endgame_nightly.zip: 3G Basic
> - HNav_CN_endgame_nightly.zip: 3G High CN
> - HNav_EU_endgame_nightly.zip: 3G High EU
> - HNav_US_endgame_nightly.zip: 3G High US
>
> CarPlay_identity_card.zip is not firmware: it is the SD card that installs your own CarPlay identity (its README.txt).
>
> To go back to the stock firmware, use the zips in the [stock release](https://github.com/rtammekivi/mmi3g-endgame/releases/tag/stock).
EOF

title="Nightly ${sha:0:7} (untested)"
if [ -n "$old" ]; then
    gh api -X PATCH 'repos/{owner}/{repo}/git/refs/tags/nightly' -f sha="$sha" -F force=true > /dev/null
fi
if [ -n "$old" ] && gh release view nightly > /dev/null 2>&1; then
    gh release upload nightly "$tmp"/*.zip --clobber
    gh release edit nightly --prerelease --title "$title" --notes-file "$tmp/notes.md"
else
    gh release create nightly "$tmp"/*.zip --target "$sha" --prerelease --title "$title" --notes-file "$tmp/notes.md"
fi
