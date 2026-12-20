#!/usr/bin/env bash
# usage: tools/j2c_sh4.sh <j2c output dir> <executable>   (inside nix develop): SH4 QNX build against the firmware libc
set -euo pipefail
root=$(cd "$(dirname "$0")/.." && pwd)
gen=$(cd "$1" && pwd)
exe=$(realpath -m "$2")
rt=$root/src/j2c/rt
sdk=$("$root/tools/qnxsdk.sh")
bu=$BINUTILS_2_16_1
as=("$bu/gas/as-new" -little)
ld=$bu/ld/ld-new
cc=$GCC_3_4_4/gcc
cflags=(-m4 -ml ${J2C_OPT:--Os -fomit-frame-pointer -fno-optimize-sibling-calls} -std=gnu99 -fwrapv -fno-strict-aliasing -fno-leading-underscore -nostdinc -I"$QNX_INCLUDE"
        -D__LANGUAGE_C -D_LANGUAGE_C -D__QNX__ -D__QNXNTO__ -D__unix__ -D__unix -D__ELF__ -D__SH__ -D__SH4__ -D__sh__
        -D__LITTLEENDIAN__ -I"$rt" -I"$gen" -I"$root/src/libsysutil/include")
obj=$exe.obj
rm -rf "$obj"
mkdir -p "$obj"
cd "$obj"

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
for name in libsocket.so.2 libm.so.2 libc.so.2; do
    python3 -I "$root/tools/sostub.py" "$root/layout/so/$name" "$name.s" > /dev/null
    "${as[@]}" -o "$name.o" "$name.s"
    "$ld" -EL -m shlelf_nto -shared -soname "$name" -o "$name" "$name.o"
    libs+=("$name")
done

mkdir zlib
tar -xf "$ZLIB_SRC" -C zlib --strip-components=1
srcs=("$rt"/*.c "$gen"/gen*.c)
for name in adler32 crc32 deflate inflate inftrees inffast trees zutil; do
    srcs+=("$obj/zlib/$name.c")
done
export cc
printf '%s\n' "${srcs[@]}" | xargs -P "${J2C_JOBS:-$(nproc)}" -I{} bash -c '
    b=$(basename {} .c)
    "$cc/xgcc" -B"$cc/" "$@" -S -o "$b.s" {} && '"${as[*]}"' --isa=sh4 -o "$b.o" "$b.s" && rm "$b.s"' _ "${cflags[@]}"
objs=()
for c in "${srcs[@]}"; do
    objs+=("$(basename "$c" .c).o")
done
"$ld" -EL -m shlelf_nto -dynamic-linker /usr/lib/ldqnx.so.2 -z now -z nocombreloc ${J2C_STRIP--s} -o "$exe" \
    crt1.o crti.o crtbegin.o "${objs[@]}" libgcc.a "${libs[@]}" crtend.o crtn.o
