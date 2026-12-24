#!/usr/bin/env bash
set -euo pipefail
root=$(cd "$(dirname "$0")/../.." && pwd)
. "$root/tools/fw.sh" "${2:?usage: build.sh <outdir> <firmware>}"
fw_place mnt/ifs-root/usr/bin/multicored
ifs=$root/firmware/${FW_TREE}ifs-root_41
original=$ifs/mnt/ifs-root/usr/bin/multicored
sdk=$("$root/tools/qnxsdk.sh")
out=${1:?usage: build.sh <outdir> <firmware>}
gen=$out/gen
image=$out/image
link=$root/layout/multicored.link
cobjects=$root/layout/multicored.cobjects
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
sdk_obj crti - note "${pic[@]}" "${variant[@]}"
sdk_obj crtn - note "${pic[@]}" "${variant[@]}"
sdk_obj crtbegin abs note "${pic[@]}" "${variant[@]}"
sdk_obj crtend abs note "${pic[@]}" "${variant[@]}"

: > members.txt
: > cobjects.txt
: > extern.txt
: > placement.txt
: > cplace.txt
qnxdefs=(-D__QNX__ -D__QNXNTO__ -D__unix__ -D__unix -D__ELF__ -D__SH__ -D__SH4__ -D__sh__ -D__LITTLEENDIAN__)
inc=$QNX_INCLUDE
awk '$1=="export" {print $2}' "$link" | sort -u > exports.txt
splitcc=("$GCC_3_4_4/gcc/xgcc" -B"$GCC_3_4_4/gcc/" -m4a -ml -fno-leading-underscore "${qnxdefs[@]}" -nostdinc
    -I"$root/src/multicored" -I"$inc" -D__LANGUAGE_C -D_LANGUAGE_C)
split() {
    local file=$1 base f flags=() redef=()
    shift
    base=$(basename "${file%.*}")
    for f in "$@"; do
        case $f in
            -redefine-sym=*) redef+=("--redefine-sym=${f#-redefine-sym=}") ;;
            *) flags+=("$f") ;;
        esac
    done
    [ ${#flags[@]} -gt 0 ] || flags=(-O2 -fno-regmove -fomit-frame-pointer)
    "${splitcc[@]}" "${flags[@]}" -ffunction-sections -S -o "cs/$base.s" "$root/$file"
    : > "cs/$base.syms"
    python3 -I "$root/tools/splitfuncs.py" --data=0x0805a894 --lits="cs/$base.lits.s" "cs/$base.s" cs exports.txt \
        "$link" "cs/$base.syms" > "cs/$base.split"
    "${as[@]}" --isa=sh4a -o "cs/$base.lits.o" "cs/$base.lits.s"
    while read -r n o a; do
        "${as[@]}" --isa=sh4a -o "$o" "${o%.o}.s"
        [ ${#redef[@]} -eq 0 ] || sh4-unknown-linux-gnu-objcopy "${redef[@]}" "$o"
        echo "$n $o $a" >> cplace.txt
    done < "cs/$base.split"
    python3 -I "$root/tools/litresolve.py" "$original" "cs/$base.lits.o" $(awk '{print $2}' "cs/$base.split") |
        while read -r o args; do
            sh4-unknown-linux-gnu-objcopy $args "$o"
        done
}
while read -r addr src rest; do
    case $addr in
        ''|'#'*) continue ;;
        split) split "$src" $rest; continue ;;
    esac
    name=c_$addr
    sections=
    flags=
    for f in $rest; do
        case $f in
            .*=*) sections+=" $f" ;;
            *) flags+=" $f" ;;
        esac
    done
    src=${src//\$OPENQNX/$OPENQNX}
    src=${src//\$QNX_SLOG/$QNX_SLOG}
    case $src in /*) path=$src ;; *) path=$root/$src ;; esac
    [ -n "$flags" ] || flags=$(sed -n 's|^/\* cflags: \(.*\) \*/$|\1|p' "$path" | head -1)
    cc=$GCC_3_4_4/gcc
    cpu=(-m4a)
    isa=sh4a
    cflags=()
    asflags=()
    for f in $flags; do
        case $f in
            -gcc=2.95) cc=$GCC_2_95_3/gcc cpu=(-m4) isa=sh3e ;;
            -nopad) asflags=(--no-pad-sections) ;;
            *) cflags+=("$f") ;;
        esac
    done
    case $path in
        *.cc) cflags=(-nostdinc -nostdinc++ -I"$inc/cpp/c" -I"$inc/cpp" -I"$inc" "${cflags[@]}") ;;
        *) cflags=(-nostdinc -I"$inc" -D__LANGUAGE_C -D_LANGUAGE_C "${cflags[@]}") ;;
    esac
    "$cc/xgcc" -B"$cc/" "${cpu[@]}" -ml -fno-leading-underscore "${qnxdefs[@]}" -I"$(dirname "$path")" "${cflags[@]}" \
        -S -o "c/$name.s" "$path"
    "${as[@]}" --isa=$isa "${asflags[@]}" -o "c/$name.o" "c/$name.s"
    sh4-unknown-linux-gnu-objcopy -R .comment -R .ident "c/$name.o"
    echo "$name c/$name.o $addr$sections" >> cplace.txt
done < <(cat "$cobjects" 2>/dev/null || true)
if [ -s cplace.txt ]; then
    python3 -I "$root/tools/cplace.py" "$link" cplace.txt c
    while read -r name obj rest; do
        grep '^object ' "c/$name.place" >> cobjects.txt
        awk '$1=="place" {print $2, $3, $4}' "c/$name.place" >> placement.txt
        echo "$name $obj" >> members.txt
        awk '$1=="extern" {print $2, $3}' "c/$name.place" >> extern.txt
        ln -sf "$out/$obj" objs/
    done < cplace.txt
fi
order=$(python3 -I "$root/tools/link_order.py" "$link" cobjects.txt members.txt link.txt)
"$root/tools/fwasm.sh" "$original" multicored link.txt "$out"
shopt -s nullglob
objs=(c/*.o cs/c_*.o)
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
    "${as[@]}" --isa=sh4a --no-pad-sections -o "${u%.s}.o" "$u"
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
"$ld" -EL -m shlelf_nto -dynamic-linker /usr/lib/ldqnx.so.2 -z now -z nocombreloc -o multicored.elf \
    crt1.o crti.o crtbegin.o "${inputs[@]}" crtend.o crtn.o
python3 "$root/tools/qnx_info.py" --paddr $fw_paddr --size $fw_size --data-paddr --fill-bss --usage "$root/src/multicored/multicored.use" \
    multicored.elf multicored NAME=multicored 'DESCRIPTION=Multicore daemon' DATE=2008/12/04-17:48:45- \
    STATE=Experimental HOST=oehhp022 USER=UVoelker GCC_VERSION=3.4.4 QNX_VERSION=630 \
    QNX_LABEL=RL_qnx_os_630SP2_PSP10_08064A
