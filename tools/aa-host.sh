#!/usr/bin/env bash
set -euo pipefail
root=$(cd "$(dirname "$0")/.." && pwd)
out=$root/out/aa-host
"$root/tools/aa_deps.sh"
mbedtls=$root/.cache/mbedtls
mkdir -p "$out/obj"
python3 -I "$root/tools/hu_cert.py" "$root/.cache/aasdk/src/Messenger/Cryptor.cpp" "$out/obj/hu_cert.c"
usb=$(nix build --no-link --print-out-paths nixpkgs#libusb1.dev | head -1)
PKG_CONFIG_PATH=$usb/lib/pkgconfig exec nix shell nixpkgs#gcc nixpkgs#gnumake nixpkgs#pkg-config -c \
    make -C "$out/obj" -f "$root/tools/aa-host/Makefile" ROOT="$root" OUT="$out" MBEDTLS="$mbedtls" "$@"
