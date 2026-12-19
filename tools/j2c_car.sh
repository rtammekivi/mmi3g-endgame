#!/usr/bin/env bash
# usage: tools/j2c_car.sh [test...] inside nix develop; push the files of out/j2c/car/j2c to /fs/tmpfs/j2c/ and run ksh /fs/tmpfs/j2c/run.sh
set -euo pipefail
root=$(cd "$(dirname "$0")/.." && pwd)
rt=$root/src/j2c/rt
out=$root/out/j2c/car
pkg=$out/j2c

if [ $# -eq 0 ]; then
    set -- $(cd "$root/src/j2c/tests" && ls *.java | sed 's/\.java$//')
fi
python3 "$root/tools/j2c_test.py" "$@" || echo "host tests failed; packaging anyway"

rm -rf "$out"
mkdir -p "$out/obj" "$pkg"
cd "$out/obj"

mkdir -p classes
for t in "$@"; do
    d=$root/out/j2c/$t
    [ -f "$d/gen_000.c" ] || { echo "skip $t: not translated"; continue; }
    "$root/tools/j2c_sh4.sh" "$d" "$out/obj/$t"
    cp "$out/obj/$t" "$pkg/$t"
    cp "$d/expected.txt" "$pkg/$t.expected"
    cp -r "$d/classes/." classes/
    echo "built $t"
done

(cd classes && zip -qr "$pkg/tests.jar" .)
unzip -Z1 "$root/out/lsd/orig.jar" | grep -E '^(java|javax|com/ibm)/.*\.class$' > boot.list
(mkdir -p boot && cd boot && unzip -q "$root/out/lsd/orig.jar" $(cat ../boot.list) && zip -qr "$pkg/boot.jar" .)
cp "$rt/car/run.sh" "$pkg/run.sh"
ls -la "$pkg"
