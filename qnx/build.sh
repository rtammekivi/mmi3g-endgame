#!/usr/bin/env bash
set -euo pipefail

root=$(cd "$(dirname "$0")/.." && pwd)
name=${1:?usage: build.sh <program> <outdir>}
out=${2:?usage: build.sh <program> <outdir>}
src=$root/qnx/$name
gcc=$GCC_3_3_5/gcc
cross=sh4-unknown-linux-gnu-
rm -rf "$out"
mkdir -p "$out"
"${cross}as" -little -o "$out/libc.o" "$root/qnx/libc.S"
"${cross}ld" -EL -m shlelf_linux -shared -soname libc.so.2 --hash-style=sysv -o "$out/libc.so.2" "$out/libc.o"
libs=("$out/libc.so.2")
if [ -f "$src/socket" ]; then
    "${cross}as" -little -o "$out/libsocket.o" "$root/qnx/libsocket.S"
    "${cross}ld" -EL -m shlelf_linux -shared -soname libsocket.so.2 --hash-style=sysv -o "$out/libsocket.so.2" "$out/libsocket.o"
    libs+=("$out/libsocket.so.2")
fi
"${cross}as" -little -o "$out/start.o" "$root/qnx/start.S"
objs=("$out/start.o")
for c in "$src"/*.c; do
    o=$out/$(basename "${c%.c}").o
    "$gcc/xgcc" -B"$gcc/" -m4 -ml -O2 -fno-leading-underscore -Wall -S -o "${o%.o}.s" "$c"
    "${cross}as" -little -o "$o" "${o%.o}.s"
    objs+=("$o")
done
"${cross}ld" -EL -m shlelf_linux -dynamic-linker /usr/lib/ldqnx.so.2 -z now -z norelro --hash-style=sysv \
    --build-id=none -Ttext-segment=0x08040000 -e _start -o "$out/$name" "${objs[@]}" "${libs[@]}"
"${cross}strip" "$out/$name"
"${cross}readelf" -ld "$out/$name" | grep -E 'NEEDED|interpreter|BIND_NOW|LOAD|Type'
ls -l "$out/$name"
