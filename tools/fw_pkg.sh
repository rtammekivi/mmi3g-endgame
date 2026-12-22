#!/usr/bin/env bash
set -euo pipefail
root=$(cd "$(dirname "$0")/.." && pwd)
usage='usage: fw_pkg.sh <package> [<firmware>]'
pkg=${1:?$usage}
. "$root/tools/fw.sh" "${2:-hnav}"
if [ ! -e "$pkg" ] && [ "$(realpath -m "$pkg")" = "$root/$FW_PKG_LINK" ]; then
    nix build --out-link "$root/$FW_PKG_LINK" "$root#$FW_PKG_ATTR" >&2
fi
echo "$pkg"
