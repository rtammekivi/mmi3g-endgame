#!/usr/bin/env bash
set -euo pipefail
root=$(cd "$(dirname "$0")/.." && pwd)
pkg=${1:?usage: fw_pkg.sh <package>}
if [ ! -e "$pkg" ] && [ "$(realpath -m "$pkg")" = "$root/fw" ]; then
    nix build --out-link "$root/fw" "$root#fw-k0257" >&2
fi
echo "$pkg"
