#!/usr/bin/env bash
set -euo pipefail

root=$(cd "$(dirname "$0")/.." && pwd)
stage=${1:?usage: mkifs.sh <stage-dir from ifs_tree.py> <out.ifs>}
dst=$(realpath -m "${2:?usage: mkifs.sh <stage-dir from ifs_tree.py> <out.ifs>}")
mtime=$(sed -n 's/^# root mtime \([0-9]*\)$/\1/p' "$stage/ifs.build")
[ -n "$mtime" ] || { echo "$stage/ifs.build: no root mtime" >&2; exit 1; }

cd "$stage"
SOURCE_DATE_EPOCH=$mtime mkifs ifs.build "$dst.mkifs"
python3 -I "$root/tools/ifs_fixup.py" "$dst.mkifs" "$dst" ifs.fixups
rm "$dst.mkifs"
