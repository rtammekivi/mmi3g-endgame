#!/usr/bin/env bash
set -euo pipefail
root=$(cd "$(dirname "$0")/.." && pwd)
. "$root/tools/fw.sh" "${1:?usage: release_name.sh <firmware>}"
name=$(sed -n 's/^release=//p' "$root/$FW_VERSION")
ver=$(sed -n 's/^ifs-root=//p' "$root/$FW_VERSION")
[ -n "$name" ] && [ -n "$ver" ] || { echo "$FW_VERSION: no release or ifs-root" >&2; exit 1; }
echo "${FW_NAME%%_*}_${name}_$ver"
