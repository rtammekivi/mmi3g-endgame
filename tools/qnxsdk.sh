#!/usr/bin/env bash
set -euo pipefail
root=$(cd "$(dirname "$0")/.." && pwd)
key=$(cat "$root"/qnx/libgcc/*.s "$root"/qnx/crt/*.s "$root"/qnx/slog/*.s | sha256sum | cut -c1-16)
dir=$root/.cache/qnx-sdk/$key
if [ ! -d "$dir" ]; then
    mkdir -p "$root/.cache/qnx-sdk"
    tmp=$(mktemp -d "$root/.cache/qnx-sdk/tmp.XXXXXX")
    cp "$root"/qnx/libgcc/*.s "$root"/qnx/crt/*.s "$root"/qnx/slog/*.s "$tmp/"
    mv "$tmp" "$dir" 2>/dev/null || rm -rf "$tmp"
fi
echo "$dir"
