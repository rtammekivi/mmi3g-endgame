#!/usr/bin/env bash
set -euo pipefail

usage='usage: card_zip.sh <card> <zip> < <file list>'
card=${1:?$usage}
zip=${2:?$usage}

rm -f "$zip"
mkdir -p "$(dirname "$zip")"
python3 -I -c '
import shutil, sys, zipfile
with zipfile.ZipFile(sys.argv[1], "w") as z:
    for f in sys.stdin.read().split():
        i = zipfile.ZipInfo(f, (1980, 1, 1, 0, 0, 0))
        i.compress_type = zipfile.ZIP_DEFLATED
        with open(sys.argv[2] + "/" + f, "rb") as src, z.open(i, "w") as dst:
            shutil.copyfileobj(src, dst)
' "$zip" "$card"
python3 -I -m zipfile -t "$zip" > /dev/null
