#!/usr/bin/env bash
set -euo pipefail
root=$(cd "$(dirname "$0")/.." && pwd)
usage='usage: verify.sh <file> <path in layout/firmware.sha256 or layout/sdcard.sha256> [<reason it may differ>]'
file=${1:?$usage}
path=${2:?$usage}
reason=${3:-}
case $path in
    sdcard/*) sums=layout/sdcard.sha256 ;;
    *) sums=layout/firmware.sha256 ;;
esac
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
