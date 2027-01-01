#!/usr/bin/env bash
set -euo pipefail
root=$(cd "$(dirname "$0")/.." && pwd)
out=$root/out/cp-host
mkdir -p "$out"
"$root/tools/cp_deps.sh"
cpl=$root/.cache/bmw-cic-mmi/cpl/src
nix shell nixpkgs#gcc -c gcc -O1 -g -Wall -fsanitize=address,undefined -I"$root/src/cpd" -I"$root/src/aad" -I"$cpl" -o "$out/cp_test" \
    "$root"/tools/cp-host/cp_test.c "$root"/src/cpd/{avcc,nmea,route,voice}.c "$root"/src/aad/{nav,resample,rgi}.c \
    "$cpl"/iap2/iap2_wire.c
"$out/cp_test"
