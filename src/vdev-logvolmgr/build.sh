#!/usr/bin/env bash
set -euo pipefail
root=$(cd "$(dirname "$0")/../.." && pwd)
. "$root/tools/libgcc34.sh"
. "$root/tools/fw.sh" "${2:?usage: build.sh <outdir> <firmware>}"
fw_place mnt/ifs-root/usr/bin/vdev-logvolmgr
ifs=$root/firmware/${FW_TREE}ifs-root_41
original=$ifs/mnt/ifs-root/usr/bin/vdev-logvolmgr
src=$root/src/vdev-logvolmgr
sdk=$("$root/tools/qnxsdk.sh")
out=${1:?usage: build.sh <outdir> <firmware>}
gen=$out/gen
image=$out/image
link=$root/layout/vdev-logvolmgr.link
cobjects=$root/layout/vdev-logvolmgr.cobjects
bu=$BINUTILS_2_16_1
as=("$bu/gas/as-new" -little)
ld=$bu/ld/ld-new

rm -rf "$out"
mkdir -p "$out/units" "$out/c" "$out/cs" "$out/objs"
cd "$out"

variant=(--defsym VARIANT_a=1 --defsym VARIANT_le=1 --defsym VARIANT_startup=1)
pic=(--defsym __PIC__=1)
sdk_obj() {
    local name=$1 abs=$2 note=$3
    shift 3
    if [ "$note" = nonote ]; then
        sed '/^\t\.section \.note,/{N;d}' "$sdk/$name.s" > "$name.s"
    else
        cp "$sdk/$name.s" "$name.s"
    fi
    "${as[@]}" "$@" -o "$name.o" "$name.s"
    if [ "$abs" = abs ]; then
        sh4-unknown-linux-gnu-objcopy --add-symbol '*ABS*=0,local' "$name.o"
    fi
}
sdk_obj crt1 abs nonote "${variant[@]}"
sdk_obj crti - note "${pic[@]}" "${variant[@]}" --defsym SHARED=1
sdk_obj crtn - note "${pic[@]}" "${variant[@]}" --defsym SHARED=1
sdk_obj crtbegin abs note "${pic[@]}" "${variant[@]}" --defsym SHARED=1
sdk_obj crtend abs note "${pic[@]}" "${variant[@]}" --defsym SHARED=1
"${as[@]}" --isa=sh3e -o slog.o "$sdk/slog-1.17-nopic.s"

: > members.txt
: > cobjects.txt
: > extern.txt
: > placement.txt
: > cplace.txt
awk '$1=="export" {print $2}' "$link" | sort -u > exports.txt
qnxdefs=(-D__QNX__ -D__QNXNTO__ -D__unix__ -D__unix -D__ELF__ -D__SH__ -D__SH4__ -D__sh__ -D__LITTLEENDIAN__)
cc=("$GCC_3_4_4/gcc/xgcc" -B"$GCC_3_4_4/gcc/" -m4 -ml -fno-leading-underscore "${qnxdefs[@]}" -nostdinc -I"$src"
    -I"$QNX_INCLUDE" -D__LANGUAGE_C -D_LANGUAGE_C)
lvmflags=(-O3 -fno-regmove -fomit-frame-pointer)
while read -r kind file flags; do
    case $kind in ''|'#'*) continue ;; esac
    case $file in libgcc34:*)
        name=c_${kind}_${file#libgcc34:}
        libgcc34 "${file#libgcc34:}" "c/$name" sh4
        echo "$name c/$name.o $kind $flags" >> cplace.txt
        continue ;;
    esac
    base=$(basename "${file%.*}")
    [ -n "$flags" ] || flags="${lvmflags[*]}"
    "${cc[@]}" $flags -ffunction-sections -S -o "cs/$base.s" "$root/$file"
    : > "cs/$base.syms"
    python3 -I "$root/tools/splitfuncs.py" --data=0x080659cc --lits="cs/$base.lits.s" "cs/$base.s" cs exports.txt \
        "$link" "cs/$base.syms" > "cs/$base.split"
    "${as[@]}" --isa=sh4 -o "cs/$base.lits.o" "cs/$base.lits.s"
    while read -r n o a; do
        "${as[@]}" --isa=sh4 -o "$o" "${o%.o}.s"
        echo "$n $o $a" >> cplace.txt
    done < "cs/$base.split"
    python3 -I "$root/tools/litresolve.py" "$original" "cs/$base.lits.o" $(awk '{print $2}' "cs/$base.split") |
        while read -r o args; do
            sh4-unknown-linux-gnu-objcopy $args "$o"
        done
done < "$cobjects"
if [ -s cplace.txt ]; then
    sh4-unknown-linux-gnu-nm -g --defined-only slog.o | awk '{print $3}' > real.txt
    python3 -I "$root/tools/cplace.py" --real real.txt "$link" cplace.txt c
    while read -r name obj at rest; do
        awk -v at="$at" '$1=="object" {print $0 (/ \.text / ? "" : " .text " at " " at)}' "c/$name.place" >> cobjects.txt
        awk '$1=="place" {print $2, $3, $4}' "c/$name.place" >> placement.txt
        echo "$name $obj" >> members.txt
        awk '$1=="extern" {print $2, $3}' "c/$name.place" >> extern.txt
        ln -sf "$out/$obj" objs/
    done < cplace.txt
fi
order=$(python3 -I "$root/tools/link_order.py" "$link" cobjects.txt members.txt link.txt)
"$root/tools/fwasm.sh" "$original" vdev-logvolmgr link.txt "$out"
shopt -s nullglob
objs=(cs/c_*.o)
: > defined.txt
: > undefined.txt
if [ ${#objs[@]} -gt 0 ]; then
    python3 -I "$root/tools/pss_alias.py" placement.txt extern.txt "${objs[@]}" | while read -r o args; do
        sh4-unknown-linux-gnu-objcopy $args "$o"
    done
    sh4-unknown-linux-gnu-nm --defined-only "${objs[@]}" | awk 'NF==3 {print $3}' | sort -u > defined.txt
    sh4-unknown-linux-gnu-nm -u "${objs[@]}" | awk 'NF==2 {print $2}' | sort -u > undefined.txt
fi
sort -u extern.txt | awk 'NR==FNR {def[$1]=1; next} FILENAME=="undefined.txt" {und[$1]=1; next} ($1 in und) && !($1 in def)' \
    defined.txt undefined.txt - > need.txt
python3 "$root/tools/linkasm.py" --objects objs --placement placement.txt --need-file need.txt \
    "$image" "$gen" link.txt units
for u in units/unit*.s; do
    "${as[@]}" --isa=sh2a-or-sh4 --no-pad-sections -o "${u%.s}.o" "$u"
done

python3 "$root/tools/soshdr.py" --sizes-from "$original" "$ifs/mnt/ifs-root/usr/lib/libsocket.so.2" libsocket.so.2
python3 "$root/tools/soshdr.py" --sizes-from "$original" "$ifs/proc/boot/libc.so.2" libc.so.2

inputs=()
for x in $order; do
    case $x in
        @SOCKET) inputs+=(libsocket.so.2) ;;
        @LIBC) inputs+=(libc.so.2) ;;
        *) inputs+=("$x") ;;
    esac
done
"$ld" -EL -m shlelf_nto -dynamic-linker /usr/lib/ldqnx.so.2 -z now -z nocombreloc -o vdev-logvolmgr.elf \
    crt1.o crti.o crtbegin.o "${inputs[@]}" slog.o crtend.o crtn.o
python3 "$root/tools/qnx_info.py" --paddr $fw_paddr --size $fw_size --data-paddr --fill-bss --usage "$root/src/vdev-logvolmgr/vdev-logvolmgr.use" \
    vdev-logvolmgr.elf vdev-logvolmgr NAME=vdev-logvolmgr DATE=2008/09/10_11-23-08_UTC HOST=OEHHOBRUEGGMANN \
    USER=OBrueggmann PLABEL=PL_qnx_vdev-logvolmgr_08373A QNX_VERSION=632 QNX_LABEL=RL_qnx_os_632_PSP3_08204A \
    GCC_VERSION=3.4.4 CPU=sh
