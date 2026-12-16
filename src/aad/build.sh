#!/usr/bin/env bash
set -euo pipefail
root=$(cd "$(dirname "$0")/../.." && pwd)
src=$root/src/aad
sdk=$("$root/tools/qnxsdk.sh")
out=${1:?usage: build.sh <outdir>}
"$root/tools/aa_deps.sh"
mbedtls=$root/.cache/mbedtls
bu=$BINUTILS_2_16_1
as=("$bu/gas/as-new" -little)
ld=$bu/ld/ld-new
cc=$GCC_3_4_4/gcc
variant=(--defsym VARIANT_a=1 --defsym VARIANT_le=1 --defsym VARIANT_startup=1)
pic=(--defsym __PIC__=1)
qnxdefs=(-D__LANGUAGE_C -D_LANGUAGE_C -D__QNX__ -D__QNXNTO__ -D__unix__ -D__unix -D__ELF__ -D__SH__ -D__SH4__ -D__sh__
         -D__LITTLEENDIAN__)
cflags=(-m4 -ml -O2 -std=gnu99 -fno-leading-underscore -nostdinc -I"$QNX_INCLUDE" "${qnxdefs[@]}" -I"$src"
        -I"$mbedtls/include" -DMBEDTLS_CONFIG_FILE='"tls_config.h"')

rm -rf "$out"
mkdir -p "$out/obj/mbedtls"
cd "$out/obj"

"${as[@]}" "${variant[@]}" -o crt1.o "$sdk/crt1.s"
for name in crti crtn crtbegin crtend; do
    "${as[@]}" "${pic[@]}" "${variant[@]}" -o $name.o "$sdk/$name.s"
done
for name in _udivsi3_i4 _sdivsi3_i4 _movstr_i4 _udivmoddi4 _ashldi3 divdi; do
    "${as[@]}" --isa=sh4 -o $name.o "$sdk/$name.s"
done
"$bu/binutils/ar" rc libgcc.a _udivsi3_i4.o _sdivsi3_i4.o _movstr_i4.o _udivmoddi4.o _ashldi3.o divdi.o

libs=()
for name in libusbdi.so.2 libsocket.so.2 libasound.so.2 libc.so.2; do
    python3 -I "$root/tools/sostub.py" "$root/layout/so/$name" "$name.s" > /dev/null
    "${as[@]}" -o "$name.o" "$name.s"
    "$ld" -EL -m shlelf_nto -shared -soname "$name" -o "$name" "$name.o"
    libs+=("$name")
done

compile() {
    "$cc/xgcc" -B"$cc/" "${cflags[@]}" "${@:3}" -S -o "$2.s" "$1"
    "${as[@]}" --isa=sh4 -o "$2.o" "$2.s"
}

for c in "$mbedtls"/library/*.c; do
    compile "$c" mbedtls/"$(basename "$c" .c)" -w
done
"$bu/binutils/ar" rc libmbedtls.a mbedtls/*.o

python3 -I "$root/tools/hu_cert.py" "$root/.cache/aasdk/src/Messenger/Cryptor.cpp" hu_cert.c
compile hu_cert.c hu_cert
for c in aa pb gps ch5 rgi media iom usb main feed feedrm audio audiocfg focus resample wavbuf wavrm player stall mixroute aaudio iomplay vidctl aafeed vcapctl avclock tlsbench; do
    compile "$src/$c.c" $c -Wall -I"$root/src/dspwatch"
done
: > dspcode.inc
compile "$root/src/dspwatch/tsapi.c" tsapi -w -I"$root/src/dspwatch" -I.

link() {
    local bin=$1
    shift
    "$ld" -EL -m shlelf_nto -dynamic-linker /usr/lib/ldqnx.so.2 -z now -z nocombreloc -s -o "$out/$bin" \
        crt1.o crti.o crtbegin.o "$@" libgcc.a "${libs[@]}" crtend.o crtn.o
}
link aad main.o usb.o aa.o pb.o gps.o ch5.o rgi.o media.o iom.o feed.o feedrm.o avclock.o tsapi.o audio.o audiocfg.o focus.o resample.o wavbuf.o wavrm.o player.o stall.o mixroute.o hu_cert.o libmbedtls.a
link iomplay iomplay.o iom.o
link vidctl vidctl.o
link aafeed aafeed.o
link vcapctl vcapctl.o
link tlsbench tlsbench.o libmbedtls.a
link aaudio aaudio.o mixroute.o iom.o
python3 -I "$src/icons.py" "$out"
