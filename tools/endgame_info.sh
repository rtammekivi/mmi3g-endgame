#!/usr/bin/env bash
set -euo pipefail
root=$(cd "$(dirname "$0")/.." && pwd)
usage='usage: endgame_info.sh <package> <outdir> <firmware>'
pkg=$("$root/tools/fw_pkg.sh" "${1:?$usage}" "${3:?$usage}")
. "$root/tools/fw.sh" "$3"
out=${2:?$usage}
mkdir -p "$out"
version=$(sed -n 's/^ifs-root=//p' "$root/$FW_VERSION")
base=$(sed -n 's/^release = "\([^"]*\)".*/\1/p' "$pkg/metainfo2.txt")
[ -n "$version" ] && [ -n "$base" ] || { echo "endgame_info.sh: no version or base release" >&2; exit 1; }
top=$(git -C "$root" rev-parse --show-toplevel 2>/dev/null) || top=
if [ -n "${ENDGAME_BUILD:-}" ]; then
    build=$ENDGAME_BUILD
elif [ -n "$top" ] && [ "$(realpath "$top")" = "$(realpath "$root")" ]; then
    build=$(git -C "$root" rev-parse --short=7 HEAD)
    git -C "$root" diff --quiet HEAD -- || build="$build-dirty"
else
    build=unknown
fi
printf 'version=%s\nbase=%s\nbuild=%s\n' "$version" "$base" "$build" > "$out/endgame.txt"
