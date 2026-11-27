#!/usr/bin/env bash
set -euo pipefail

root=$(cd "$(dirname "$0")/.." && pwd)
for f in "$root"/.cache/src/*.tar.* "$root"/.cache/src/*.iso; do
    [ -f "$f" ] && nix-store --add-fixed sha256 "$f"
done
