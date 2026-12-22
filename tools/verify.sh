#!/usr/bin/env bash
set -euo pipefail
root=$(cd "$(dirname "$0")/.." && pwd)
usage='usage: verify.sh <file> <path in a firmware'"'"'s sums file or layout/sdcard.sha256> [<reason it may differ>]'
file=${1:?$usage}
path=${2:?$usage}
reason=${3:-}
case $path in
    sdcard/*) sums=layout/sdcard.sha256 ;;
    *) sums=$(for d in "$root"/layout/*.fw; do (. "$d" && [ "${path#"$FW_TREE"}" = "$path" ] || echo "$FW_SUMS"); done) ;;
esac
[ -n "$sums" ] || { echo "$path: in no layout/*.fw tree" >&2; exit 1; }
want=$(awk -v p="$path" '$2 == p { print $1 }' "$root/$sums")
[ -n "$want" ] || { echo "$path: not in $sums" >&2; exit 1; }
got=$(sha256sum < "$file" | cut -d' ' -f1)
if [ "$got" = "$want" ]; then
    echo "${file##*/}: identical to $path"
elif [ -n "$reason" ]; then
    echo "${file##*/}: differs from $path ($reason), not failing"
else
    echo "${file##*/}: differs from $path" >&2
    exit 1
fi
