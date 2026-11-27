#!/usr/bin/env bash
set -euo pipefail
root=$(cd "$(dirname "$0")/.." && pwd)
spec=$root/layout/qnx-sdk.park
key=$(cat "$spec" "$root/tools/parkgen.py" "$root"/qnx/libgcc/*.s | sha256sum | cut -c1-16)
dir=$root/.cache/qnx-sdk/$key
if [ ! -d "$dir" ]; then
    mkdir -p "$root/.cache/qnx-sdk"
    tmp=$(mktemp -d "$root/.cache/qnx-sdk/tmp.XXXXXX")
    cp "$root"/qnx/libgcc/*.s "$tmp/"
    python3 -I "$root/tools/parkgen.py" "$root/firmware" "$spec" "$tmp"
    mv "$tmp" "$dir" 2>/dev/null || rm -rf "$tmp"
fi
echo "$dir"
