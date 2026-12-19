#!/usr/bin/env bash
set -euo pipefail
cd "$(dirname "$0")/.."
ifs=${1:-out/build/fw/card/MU9308/ifs-root/41/default/ifs-root.ifs}
[ -f "$ifs" ] || ifs=fw/MU9308/ifs-root/41/default/ifs-root.ifs
qemu=$(nix build --no-link --print-out-paths .#qemu-mmi3g)/bin/qemu-system-sh4
exec "$qemu" -M mmi3g -kernel "$ifs" -display none -serial null -serial mon:stdio "${@:2}"
