#!/usr/bin/env bash
# usage: tools/j2c_host.sh <j2c output dir> <executable>   (inside nix develop): host build, objects cached by content
set -euo pipefail
root=$(cd "$(dirname "$0")/.." && pwd)
gen=$(cd "$1" && pwd)
exe=$(realpath -m "$2")
rt=$root/src/j2c/rt
obj=$exe.obj
mkdir -p "$obj"
export obj rt gen root
printf '%s\n' "$rt"/*.c "$gen"/gen*.c "$gen"/jni_fake.c | xargs -P "${J2C_JOBS:-$(nproc)}" -I{} bash -c '
    s={}
    h=$(cat "$s" "$rt"/*.h "$gen"/gen.h | sha1sum | cut -c1-16)
    o=$obj/$(basename "$s" .c).$h.o
    [ -e "$o" ] || { rm -f "$obj/$(basename "$s" .c)".*.o; gcc -c ${J2C_CFLAGS:--O1 -g} -std=gnu99 -fwrapv -fno-strict-aliasing -w -I"$rt" -I"$gen" -I"$root/src/libsysutil/include" "$s" -o "$o.tmp" && mv "$o.tmp" "$o"; }'
objs=()
for s in "$rt"/*.c "$gen"/gen*.c "$gen"/jni_fake.c; do
    h=$(cat "$s" "$rt"/*.h "$gen"/gen.h | sha1sum | cut -c1-16)
    objs+=("$obj/$(basename "$s" .c).$h.o")
done
gcc "${objs[@]}" -lm -lz -pthread -ldl -rdynamic -o "$exe"
