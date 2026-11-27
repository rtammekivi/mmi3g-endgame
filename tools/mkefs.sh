#!/usr/bin/env bash
set -euo pipefail

root=$(cd "$(dirname "$0")/.." && pwd)
stage=${1:?usage: mkefs.sh <stage-dir from efs_tree.py> <out.efs>}
dst=$(realpath -m "${2:?usage: mkefs.sh <stage-dir from efs_tree.py> <out.efs>}")
mtime=$(sed -n 's/^# root mtime \([0-9]*\)$/\1/p' "$stage/efs.build")
[ -n "$mtime" ] || { echo "$stage/efs.build: no root mtime" >&2; exit 1; }

cd "$stage"
SOURCE_DATE_EPOCH=$mtime mkefs -t ffs3 efs.build "$dst"
