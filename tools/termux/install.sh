#!/data/data/com.termux/files/usr/bin/sh
set -e
src=$(cd "$(dirname "$0")" && pwd)
pkg install -y socat netcat-openbsd net-tools coreutils curl
cp "$src/mmi" "$PREFIX/bin/mmi"
chmod +x "$PREFIX/bin/mmi"
echo
echo "mmi installed: mmi shell | run | log | pull | push | bench | relay | update"
