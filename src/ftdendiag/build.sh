#!/usr/bin/env bash
set -euo pipefail
root=$(cd "$(dirname "$0")/../.." && pwd)
libc=$root/layout/so/libc.so.2
src=$root/src/ftdendiag
sdk=$("$root/tools/qnxsdk.sh")
out=${1:?usage: build.sh <outdir>}
bu=$BINUTILS_2_16_1
gcc=$GCC_2_95_3/gcc
as=("$bu/gas/as-new" -little)
ld=$bu/ld/ld-new
variant=(--defsym VARIANT_a=1 --defsym VARIANT_le=1 --defsym VARIANT_startup=1)
pic=(--defsym __PIC__=1 --defsym __pic__=1)
qnxdefs=(-D__QNX__ -D__QNXNTO__ -D__unix__ -D__unix -D__ELF__ -D__SH__ -D__SH4__ -D__sh__ -D__LITTLEENDIAN__)
rm -rf "$out"
mkdir -p "$out"
cd "$out"

sdk_obj() {
    local name=$1 abs=$2
    shift 2
    sed -e 's|/home/osbuild/|/home/oscomp/|' \
        -e '/^\t\.\(global\|hidden\)\t__\(dso_handle\|set_fpscr\)$/d' "$sdk/$name.s" > "$name.s"
    "${as[@]}" "$@" -o "$name.o" "$name.s"
    sh4-unknown-linux-gnu-objcopy --strip-symbol SHARED "$name.o"
    if [ "$abs" = abs ]; then
        sh4-unknown-linux-gnu-objcopy --add-symbol '*ABS*=0,local' "$name.o"
    fi
}
sdk_obj crt1 abs "${variant[@]}"
sdk_obj crti - "${pic[@]}" "${variant[@]}" --defsym SHARED=1
sdk_obj crtn - "${pic[@]}" "${variant[@]}" --defsym SHARED=1
sdk_obj crtbegin abs "${pic[@]}" "${variant[@]}" --defsym SHARED=1
sdk_obj crtend abs "${pic[@]}" "${variant[@]}" --defsym SHARED=1
"${as[@]}" --isa=sh3e -o libgcc1.o "$sdk/libgcc1.s"
sh4-unknown-linux-gnu-objcopy --add-symbol '*ABS*=0,local' libgcc1.o
"$bu/binutils/ar" rc libgcc.a libgcc1.o
sed -e '1i\\t.file\t"slog.c"' -e 's/\$IQ: slog.c,v 1.17 \$/$IQ$/' -e '/^\t\.global\t__slog_mux$/d' \
    -e 's/__slog_mux/mux.78/g' \
    "$sdk/slog-1.17-nopic.s" > slog.s
"${as[@]}" --isa=sh3e -o slog.o slog.s
sh4-unknown-linux-gnu-objcopy --add-symbol '*ABS*=0,local' slog.o

"$root/tools/sostub.py" "$libc" libc.s > /dev/null
"${as[@]}" -o libc.o libc.s
"$ld" -EL -m shlelf_nto -shared -soname libc.so.2 -o libc.so.2 libc.o

"$gcc/xgcc" -B"$gcc/" -m4 -ml -fno-leading-underscore "${qnxdefs[@]}" -nostdinc -I"$QNX_INCLUDE" \
    -O1 -fno-delayed-branch -fno-omit-frame-pointer -S -o ftdendiag.s "$src/ftdendiag.c"
"${as[@]}" --isa=sh3e -o ftdendiag.o ftdendiag.s

"$ld" -EL -m shlelf_nto -dynamic-linker /usr/lib/ldqnx.so.2 -z now -o ftdendiag \
    crt1.o crti.o crtbegin.o ftdendiag.o libgcc.a libc.so.2 slog.o crtend.o crtn.o
