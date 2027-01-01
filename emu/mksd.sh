#!/usr/bin/env bash
set -euo pipefail
cd "$(dirname "$0")/.."
src=${1:-out/build-hnav-eu/fw/card}
img=${2:-out/emu-hnav-eu/sd-card.img}
mb=${SD_MB:-256}
[ -f "$src/metainfo2.txt" ] || [ -f "$src/copie_scr.sh" ] || { echo "mksd: no metainfo2.txt or copie_scr.sh in $src" >&2; exit 1; }
mkdir -p "$(dirname "$img")"
img=$(realpath "$img")
part=$(mktemp)
trap 'rm -f "$part"' EXIT
rm -f "$img"
truncate -s "${mb}M" "$img"
truncate -s $(((mb - 1) * 1024 * 1024)) "$part"
nix shell nixpkgs#dosfstools nixpkgs#mtools nixpkgs#util-linux -c bash -c '
  set -e
  echo "2048,,c" | sfdisk -q "$1"
  mkfs.vfat -F 32 -n UPDATE "$2" > /dev/null
  cd "$3"
  for f in *; do mcopy -s -i "$2" "$f" ::/; done
  dd if="$2" of="$1" bs=1M seek=1 conv=notrunc status=none
' _ "$img" "$part" "$src"
echo "$img"
