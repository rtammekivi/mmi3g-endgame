#!/usr/bin/env bash
set -euo pipefail

usage='usage: fetch_src.sh <file> <sha256> <url>...'
file=${1:?$usage}
sha=${2:?$usage}
shift 2
[ $# -gt 0 ] || { echo "$usage" >&2; exit 1; }

ok() { echo "$sha  $1" | sha256sum -c --status 2>/dev/null; }
[ ! -f "$file" ] || ! ok "$file" || exit 0

mkdir -p "$(dirname "$file")"
tmp=$(mktemp "$file.XXXXXX")
trap 'rm -f "$tmp"' EXIT
for wait in 0 5 20; do
    sleep "$wait"
    for url in "$@"; do
        if curl -sSfL --connect-timeout 20 --max-time 300 -o "$tmp" "$url"; then
            if ok "$tmp"; then
                chmod 644 "$tmp"
                mv "$tmp" "$file"
                exit 0
            fi
            echo "$url: wrong checksum ($(stat -c %s "$tmp") bytes)" >&2
        fi
    done
done
echo "$file: no download matches $sha" >&2
exit 1
