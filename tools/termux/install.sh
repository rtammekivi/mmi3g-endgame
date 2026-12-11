#!/data/data/com.termux/files/usr/bin/sh
set -e
src=/sdcard/Download/mmi
pkg install -y socat netcat-openbsd net-tools
cp "$src/mmi" "$PREFIX/bin/mmi"
chmod +x "$PREFIX/bin/mmi"
date > "$src/installed.txt"
echo
echo "mmi installed: mmi shell | run | log | pull | relay"
