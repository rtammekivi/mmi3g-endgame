#!/usr/bin/env bash
set -euo pipefail

root=$(cd "$(dirname "$0")/.." && pwd)
usage='usage: pack_fw.sh <package> <outdir> <firmware> {ifs|efs}:<path>=<file>... efs+:<new path>=<file>...'
. "$root/tools/fw.sh" "${3:?$usage}"
pkg=$("$root/tools/fw_pkg.sh" "${1:?$usage}" "$fw_id")
out=${2:?$usage}
shift 3
ifs=$FW_MU/ifs-root/41/default/ifs-root.ifs
efs=$FW_MU/efs-system/41/default/efs-system.efs

[ -f "$pkg/metainfo2.txt" ] && [ -f "$pkg/$ifs" ] && [ -f "$pkg/$efs" ] || { echo "no $FW_NAME update at $pkg (research/SOURCE.md: Setup)" >&2; exit 1; }
(cd "$pkg" && sha256sum -c --quiet "$root/$FW_PKG_SUMS") || { echo "$pkg: not the stock $FW_NAME update ($FW_PKG_SUMS)" >&2; exit 1; }

ifs_args=() efs_args=() efs_new=()
for a in "$@"; do
    [ -f "${a#*=}" ] || { echo "${a#*=}: missing" >&2; exit 1; }
    case $a in
        ifs:*) ifs_args+=("${a#ifs:}") ;;
        efs:*) efs_args+=("${a#efs:}") ;;
        efs+:*) efs_new+=("${a#efs+:}") ;;
        *) echo "$usage" >&2; exit 1 ;;
    esac
done

rm -rf "$out"
mkdir -p "$out/card"
IFS=, read -ra units <<< "$FW_CARD"
cp -a "$pkg/metainfo2.txt" "${units[@]/#/$pkg/}" "$out/card/"
chmod -R u+w "$out/card"

stage() {
    local dir=$1; shift
    for a in "$@"; do
        f=$dir/tree/${a%%=*}
        [ -f "$f" ] || { echo "${a%%=*}: not in $dir" >&2; exit 1; }
        m=$(stat -c %Y "$f")
        chmod u+w "$f"
        cat "${a#*=}" > "$f"
        touch -d "@$m" "$f"
    done
}
python3 -I "$root/tools/ifs_tree.py" "$pkg/$ifs" "$out/ifs" > /dev/null
stage "$out/ifs" "${ifs_args[@]}"
"$root/tools/mkifs.sh" "$out/ifs" "$out/card/$ifs"
python3 -I "$root/tools/efs_tree.py" "$pkg/$efs" "$out/efs" > /dev/null
stage "$out/efs" "${efs_args[@]}"
for a in "${efs_new[@]}"; do
    f=${a%%=*}
    ! grep -q "] $f=" "$out/efs/efs.build" || { echo "$f: already in efs-system" >&2; exit 1; }
    grep -q "] $(dirname "$f")=" "$out/efs/efs.build" || { echo "$f: no such directory in efs-system" >&2; exit 1; }
    cp "${a#*=}" "$out/efs/new.$(basename "$f")"
    perms=0666
    [ ! -x "${a#*=}" ] || perms=0777
    sed -i "\|] $(dirname "$f")=|a [type=file uid=0 gid=0 perms=$perms] $f=$out/efs/new.$(basename "$f")" "$out/efs/efs.build"
done
"$root/tools/mkefs.sh" "$out/efs" "$out/card/$efs"
meta=("ifs-root=$out/card/$ifs" "efs-system=$out/card/$efs")
release=$("$root/tools/release_name.sh" "$fw_id")
meta+=("release=$release" "common:skipSaveTrainName=true" module:{ifs-root,efs-system}:checkUpdate=true)
while IFS== read -r key value; do
    case $key in
        release) ;;
        ifs-root|efs-system) meta+=("version:$key=$value") ;;
        *) echo "$FW_VERSION: unknown key $key" >&2; exit 1 ;;
    esac
done < "$root/$FW_VERSION"
python3 -I "$root/tools/fw_metainfo.py" "$out/card/metainfo2.txt" "$FW_MU" "${meta[@]}"

echo "$out/card/: ${#ifs_args[@]} ifs-root and $((${#efs_args[@]} + ${#efs_new[@]})) efs-system files from source"
