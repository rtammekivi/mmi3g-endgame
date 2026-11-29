#!/usr/bin/env bash
# Runtime link check of a shared object against firmware files: every NEEDED library is among them and every
# undefined symbol is defined by one of them (libraries and the executable that loads the object).
set -euo pipefail
usage='usage: socheck.sh <object> <firmware library or executable>...'
obj=${1:?$usage}
shift
[ $# -gt 0 ] || { echo "$usage" >&2; exit 1; }
re=sh4-unknown-linux-gnu-readelf
tmp=$(mktemp -d)
trap 'rm -rf "$tmp"' EXIT

dynsyms() {
    "$re" -D -s -W "$1" 2>/dev/null |
        awk '$2 ~ /^[0-9a-f]+$/ && NF >= 8 && !($7 == "UND" && $5 == "WEAK") { n = $NF ~ /^\(/ ? $(NF - 1) : $NF; sub(/@.*/, "", n); print $7, n }'
}

for f in "$@"; do
    dynsyms "$f" | awk '$1 != "UND" { print $2 }'
done | sort -u > "$tmp/defined"
dynsyms "$obj" | awk '$1 == "UND" { print $2 }' | sort -u > "$tmp/undefined"
"$re" -d -W "$obj" | sed -n 's/.*(NEEDED).*\[\(.*\)\]/\1/p' > "$tmp/needed"
for f in "$@"; do
    basename "$f"
    "$re" -d -W "$f" 2>/dev/null | sed -n 's/.*(SONAME).*\[\(.*\)\]/\1/p'
done | sort -u > "$tmp/present"

status=0
while read -r lib; do
    grep -qxF "$lib" "$tmp/present" || { echo "$obj: NEEDED $lib is not among the given files" >&2; status=1; }
done < "$tmp/needed"
missing=$(comm -23 "$tmp/undefined" "$tmp/defined")
if [ -n "$missing" ]; then
    echo "$obj: undefined:" $missing >&2
    status=1
fi
if "$re" -d -W "$obj" | grep -q '(TEXTREL)'; then
    echo "$obj: has text relocations" >&2
    status=1
fi
[ $status -ne 0 ] || echo "$obj: $(wc -l < "$tmp/undefined") undefined symbols resolve, NEEDED: $(tr '\n' ' ' < "$tmp/needed")"
exit $status
