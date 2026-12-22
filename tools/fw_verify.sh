#!/usr/bin/env bash
set -euo pipefail
root=$(cd "$(dirname "$0")/.." && pwd)
usage='usage: fw_verify.sh <card> <firmware> [<image>=<component that may differ>...]'
card=${1:?$usage}
. "$root/tools/fw.sh" "${2:?$usage}"
shift 2
declare -A may
for a in "$@"; do
    may[${a%%=*}]+="${may[${a%%=*}]:+, }${a#*=}"
    may[metainfo2.txt]+="${may[metainfo2.txt]:+, }${a#*=}"
done
status=0 differs=0
while read -r sum path; do
    if [ "$(sha256sum < "$card/$path" | cut -d' ' -f1)" = "$sum" ]; then
        continue
    fi
    differs=$((differs + 1))
    if [ -n "${may[$path]:-}" ]; then
        echo "$path: differs from stock (holds ${may[$path]}, see its -verify), not failing"
    else
        echo "$path: differs from stock" >&2
        status=1
    fi
done < "$root/$FW_PKG_SUMS"
[ $differs -ne 0 ] || echo "$card/: identical to stock"
exit $status
