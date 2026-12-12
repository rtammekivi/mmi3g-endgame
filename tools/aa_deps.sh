#!/usr/bin/env bash
set -euo pipefail

root=$(cd "$(dirname "$0")/.." && pwd)
cache=$root/.cache

fetch() {
    local dir=$cache/$1 repo=$2 rev=$3
    if [ "$(git -C "$dir" rev-parse HEAD 2>/dev/null)" != "$rev" ]; then
        rm -rf "$dir"
        git init -q "$dir"
        git -C "$dir" fetch -q --depth 1 "$repo" "$rev"
        git -C "$dir" checkout -q FETCH_HEAD
    fi
}

fetch mbedtls https://github.com/Mbed-TLS/mbedtls.git 068ff080b369adfac81509f9b57b2afabaf82dc5
fetch aasdk https://github.com/f1xpl/aasdk.git 046b3b381595509d0939fa84b14a90978f46ff63

python3 -I - "$cache/mbedtls/library/x509.c" <<'PY'
import sys
p = sys.argv[1]
s = open(p).read()
old = """    if (len != year_len + 10 &&
        !(len == year_len + 11 && (*p)[(len - 1)] == 'Z')) {"""
new = """    if (len != year_len + 10 &&
        !(len == year_len + 11 && (*p)[(len - 1)] == 'Z') &&
        !(len == year_len + 15 && ((*p)[year_len + 10] == '+' || (*p)[year_len + 10] == '-'))) {"""
if new not in s:
    assert old in s, "x509.c time check not found"
    open(p, "w").write(s.replace(old, new))
PY
