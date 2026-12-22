fw_id=${1:?usage: . tools/fw.sh <firmware>}
[ -f "$root/layout/$fw_id.fw" ] || { echo "$fw_id: no layout/$fw_id.fw" >&2; exit 1; }
. "$root/layout/$fw_id.fw"
fw_place() {
    local p
    p=$(awk -v p="$1" '$1 == p { print $2, $3 }' "$root/layout/$fw_id.place")
    [ -n "$p" ] || { echo "$1: not in layout/$fw_id.place" >&2; exit 1; }
    fw_paddr=${p% *} fw_size=${p#* }
}
