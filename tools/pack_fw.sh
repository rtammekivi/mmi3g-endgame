#!/usr/bin/env bash
set -euo pipefail

root=$(cd "$(dirname "$0")/.." && pwd)
usage='usage: pack_fw.sh <package> <outdir> {ifs|efs}:<path>=<file>... {ifs|efs}+:<new path>=<file>... ifs-:<path>...'
pkg=$("$root/tools/fw_pkg.sh" "${1:?$usage}")
out=${2:?$usage}
shift 2
ifs=MU9308/ifs-root/41/default/ifs-root.ifs
efs=MU9308/efs-system/41/default/efs-system.efs

[ -f "$pkg/metainfo2.txt" ] && [ -f "$pkg/$ifs" ] && [ -f "$pkg/$efs" ] || { echo "no K0257_6 update at $pkg (research/SOURCE.md: Setup)" >&2; exit 1; }
(cd "$pkg" && sha256sum -c --quiet "$root/layout/fw.sha256") || { echo "$pkg: not the stock K0257_6 update (layout/fw.sha256)" >&2; exit 1; }

ifs_args=() ifs_new=() ifs_del=() efs_args=() efs_new=()
for a in "$@"; do
    case $a in
        ifs-:*) ifs_del+=("${a#ifs-:}"); continue ;;
    esac
    [ -f "${a#*=}" ] || { echo "${a#*=}: missing" >&2; exit 1; }
    case $a in
        ifs:*) ifs_args+=("${a#ifs:}") ;;
        ifs+:*) ifs_new+=("${a#ifs+:}") ;;
        efs:*) efs_args+=("${a#efs:}") ;;
        efs+:*) efs_new+=("${a#efs+:}") ;;
        *) echo "$usage" >&2; exit 1 ;;
    esac
done

rm -rf "$out"
mkdir -p "$out/card"
cp -a "$pkg/metainfo2.txt" "$pkg/MU9307" "$pkg/MU9308" "$out/card/"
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
links=$out/ifs/tree/mnt/ifs-root/etc/system/ifs-root_symlinks.cfg
chmod u+w "$links"
for f in "${ifs_del[@]}"; do
    grep -q "] /$f\(=.*\)\?$" "$out/ifs/ifs.build" || { echo "$f: not in ifs-root" >&2; exit 1; }
    sed -i "\|] /$f\(/[^=]*\)\?\(=.*\)\?$|d" "$out/ifs/ifs.build"
    case $f in
        mnt/ifs-root/*) sed -i "\|^/mnt/ifs-root,/${f#mnt/ifs-root/}\(/[^,]*\)\?,|d" "$links" ;;
    esac
done
mtime=$(sed -n 's/^# root mtime \([0-9]*\)$/\1/p' "$out/ifs/ifs.build")
for a in "${ifs_new[@]}"; do
    f=${a%%=*}
    ! grep -q "] /$f=" "$out/ifs/ifs.build" || { echo "$f: already in ifs-root" >&2; exit 1; }
    grep -q "] /$(dirname "$f")$" "$out/ifs/ifs.build" || { echo "$f: no such directory in ifs-root" >&2; exit 1; }
    cp "${a#*=}" "$out/ifs/tree/$f"
    perms=0666
    [ ! -x "${a#*=}" ] || perms=0777
    sed -i "\|] /$(dirname "$f")$|a [uid=0 gid=0 mtime=$mtime perms=$perms] /$f=$out/ifs/tree/$f" "$out/ifs/ifs.build"
    case $f in
        mnt/ifs-root/*) echo "/mnt/ifs-root,/${f#mnt/ifs-root/},/${f#mnt/ifs-root/}" >> "$links" ;;
    esac
done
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
[ "$(stat -c %s "$out/card/$efs")" -le "$(stat -c %s "$pkg/$efs")" ] || { echo "efs-system: $(stat -c %s "$out/card/$efs") bytes, over its $(stat -c %s "$pkg/$efs")-byte flash slot" >&2; exit 1; }
meta=("ifs-root=$out/card/$ifs" "efs-system=$out/card/$efs")
while IFS== read -r key value; do
    case $key in
        release) meta+=("release=$value") ;;
        ifs-root|efs-system) meta+=("version:$key=$value") ;;
        *) echo "version.txt: unknown key $key" >&2; exit 1 ;;
    esac
done < "$root/version.txt"
python3 -I "$root/tools/fw_metainfo.py" "$out/card/metainfo2.txt" MU9308 "${meta[@]}"

echo "$out/card/: $((${#ifs_args[@]} + ${#ifs_new[@]})) ifs-root and $((${#efs_args[@]} + ${#efs_new[@]})) efs-system files from source"
