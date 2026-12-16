#!/usr/bin/env bash
# usage: tools/j2c_car.sh [test...] inside nix develop; push the files of out/j2c/car/j2c to /fs/tmpfs/j2c/ and run ksh /fs/tmpfs/j2c/run.sh
set -euo pipefail
root=$(cd "$(dirname "$0")/.." && pwd)
rt=$root/src/j2c/rt
sdk=$("$root/tools/qnxsdk.sh")
out=$root/out/j2c/car
pkg=$out/j2c
bu=$BINUTILS_2_16_1
as=("$bu/gas/as-new" -little)
ld=$bu/ld/ld-new
cc=$GCC_3_4_4/gcc
cflags=(-m4 -ml -O2 -std=gnu99 -fwrapv -fno-strict-aliasing -fno-leading-underscore -nostdinc -I"$QNX_INCLUDE"
        -D__LANGUAGE_C -D_LANGUAGE_C -D__QNX__ -D__QNXNTO__ -D__unix__ -D__unix -D__ELF__ -D__SH__ -D__SH4__ -D__sh__
        -D__LITTLEENDIAN__)

if [ $# -eq 0 ]; then
    set -- $(cd "$root/src/j2c/tests" && ls *.java | sed 's/\.java$//')
fi
python3 "$root/tools/j2c_test.py" "$@" || echo "host tests failed; packaging anyway"

rm -rf "$out"
mkdir -p "$out/obj" "$pkg"
cd "$out/obj"

"${as[@]}" --defsym VARIANT_a=1 --defsym VARIANT_le=1 --defsym VARIANT_startup=1 -o crt1.o "$sdk/crt1.s"
for name in crti crtn crtbegin crtend; do
    "${as[@]}" --defsym __PIC__=1 --defsym VARIANT_a=1 --defsym VARIANT_le=1 --defsym VARIANT_startup=1 \
        -o $name.o "$sdk/$name.s"
done
for name in _udivsi3_i4 _sdivsi3_i4 _movstr_i4 _ashldi3 _floatdisf; do
    "${as[@]}" --isa=sh4 -o $name.o "$sdk/$name.s"
done
"$cc/xgcc" -B"$cc/" "${cflags[@]}" -S -o libgcc2.s "$rt/car/libgcc2.c"
"${as[@]}" --isa=sh4 -o libgcc2.o libgcc2.s
"$bu/binutils/ar" rc libgcc.a _udivsi3_i4.o _sdivsi3_i4.o _movstr_i4.o _ashldi3.o _floatdisf.o libgcc2.o

libs=()
for name in libm.so.2 libc.so.2; do
    python3 -I "$root/tools/sostub.py" "$root/layout/so/$name" "$name.s" > /dev/null
    "${as[@]}" -o "$name.o" "$name.s"
    "$ld" -EL -m shlelf_nto -shared -soname "$name" -o "$name" "$name.o"
    libs+=("$name")
done

mkdir -p classes
for t in "$@"; do
    d=$root/out/j2c/$t
    [ -f "$d/gen.c" ] || { echo "skip $t: not translated"; continue; }
    mkdir -p "$t"
    objs=()
    for c in "$rt/rt.c" "$rt/natives.c" "$d/gen.c"; do
        b=$t/$(basename "$c" .c)
        "$cc/xgcc" -B"$cc/" "${cflags[@]}" -I"$rt" -I"$d" -S -o "$b.s" "$c"
        "${as[@]}" --isa=sh4 -o "$b.o" "$b.s"
        objs+=("$b.o")
    done
    "$ld" -EL -m shlelf_nto -dynamic-linker /usr/lib/ldqnx.so.2 -z now -z nocombreloc -s -o "$pkg/$t" \
        crt1.o crti.o crtbegin.o "${objs[@]}" libgcc.a "${libs[@]}" crtend.o crtn.o
    cp "$d/expected.txt" "$pkg/$t.expected"
    cp -r "$d/classes/." classes/
    echo "built $t"
done

(cd classes && zip -qr "$pkg/tests.jar" .)
unzip -Z1 "$root/out/lsd/orig.jar" | grep -E '^(java|javax|com/ibm)/.*\.class$' > boot.list
(mkdir -p boot && cd boot && unzip -q "$root/out/lsd/orig.jar" $(cat ../boot.list) && zip -qr "$pkg/boot.jar" .)
cp "$rt/car/run.sh" "$pkg/run.sh"
ls -la "$pkg"
