#!/usr/bin/env bash
set -euo pipefail
root=$(cd "$(dirname "$0")/../.." && pwd)
. "$root/tools/libgcc34.sh"
. "$root/tools/fw.sh" "${2:?usage: build.sh <outdir> <firmware>}"
fw_place mnt/ifs-root/usr/bin/dev-adjmanager
ifs=$root/firmware/${FW_TREE}ifs-root_41
original=$ifs/mnt/ifs-root/usr/bin/dev-adjmanager
sdk=$("$root/tools/qnxsdk.sh")
out=${1:?usage: build.sh <outdir> <firmware>}
gen=$out/gen
image=$out/image
link=$root/layout/dev-adjmanager.link
cobjects=$root/layout/dev-adjmanager.cobjects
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
"${as[@]}" --isa=sh4 -o slog.o "$sdk/slog-1.17-nopic.s"

: > members.txt
: > cobjects.txt
: > extern.txt
: > placement.txt
: > cplace.txt
qnxdefs=(-D__QNX__ -D__QNXNTO__ -D__unix__ -D__unix -D__ELF__ -D__SH__ -D__SH4__ -D__sh__ -D__LITTLEENDIAN__)
inc=$QNX_INCLUDE
adjflags=(-O2 -fomit-frame-pointer -fno-regmove -fno-crossjumping)
awk '$1=="export" {print $2}' "$link" | sort -u > exports.txt
while read -r addr src rest; do
    case $addr in ''|'#'*) continue ;; esac
    name=c_$addr
    sections=
    flags=
    for f in $rest; do
        case $f in
            .*=*) sections+=" $f" ;;
            *) flags+=" $f" ;;
        esac
    done
    case $src in libgcc34:*)
        name+=_${src#libgcc34:}
        libgcc34 "${src#libgcc34:}" "c/$name" sh4
        echo "$name c/$name.o $addr$sections" >> cplace.txt
        continue ;;
    esac
    src=${src//\$OPENQNX/$OPENQNX}
    case $src in /*) path=$src ;; *) path=$root/$src ;; esac
    [ -n "$flags" ] || flags=$(sed -n 's|^/\* cflags: \(.*\) \*/$|\1|p' "$path" | head -1)
    [ -n "$flags" ] || flags="${adjflags[*]}"
    cc=$GCC_3_4_4/gcc
    cflags=()
    asflags=()
    redef=()
    for f in $flags; do
        case $f in
            -gcc=2.95) cc=$GCC_2_95_3/gcc ;;
            -nopad) asflags=(--no-pad-sections) ;;
            -redefine-sym=*) redef+=("--redefine-sym=${f#-redefine-sym=}") ;;
            *) cflags+=("$f") ;;
        esac
    done
    case $path in
        *.cc) cflags=(-nostdinc -nostdinc++ -I"$inc/cpp/c" -I"$inc/cpp" -I"$inc" "${cflags[@]}") ;;
        *) cflags=(-nostdinc -I"$inc" -D__LANGUAGE_C -D_LANGUAGE_C "${cflags[@]}") ;;
    esac
    if [ "$addr" = split ]; then
        base=$(basename "${path%.*}")
        "$cc/xgcc" -B"$cc/" -m4 -ml -fno-leading-underscore "${qnxdefs[@]}" -I"$(dirname "$path")" "${cflags[@]}" \
            -ffunction-sections -S -o "cs/$base.s" "$path"
        : > "cs/$base.syms"
        python3 -I "$root/tools/splitfuncs.py" --data=0x0804b408 --lits="cs/$base.lits.s" "cs/$base.s" cs exports.txt \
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
        continue
    fi
    "$cc/xgcc" -B"$cc/" -m4 -ml -fno-leading-underscore "${qnxdefs[@]}" -I"$(dirname "$path")" "${cflags[@]}" \
        -S -o "c/$name.s" "$path"
    "${as[@]}" --isa=sh4 "${asflags[@]}" -o "c/$name.o" "c/$name.s"
    sh4-unknown-linux-gnu-objcopy -R .comment -R .ident "${redef[@]}" "c/$name.o"
    echo "$name c/$name.o $addr$sections" >> cplace.txt
done < <(cat "$cobjects" 2>/dev/null || true)
if [ -s cplace.txt ]; then
    sh4-unknown-linux-gnu-nm -g --defined-only slog.o | awk 'NF==3 {print $3}' > real.txt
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
"$root/tools/fwasm.sh" "$original" dev-adjmanager link.txt "$out"
shopt -s nullglob
objs=(c/*.o cs/*.o)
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
for u in units/unit*.s units/align.s; do
    "${as[@]}" --isa=sh4 --no-pad-sections -o "${u%.s}.o" "$u"
done

python3 "$root/tools/soshdr.py" --sizes-from "$original" "$ifs/proc/boot/libc.so.2" libc.so.2

inputs=()
for x in $order; do
    case $x in
        @LIBS) inputs+=(libc.so.2) ;;
        *) inputs+=("$x") ;;
    esac
done
"$ld" -EL -m shlelf_nto -dynamic-linker /usr/lib/ldqnx.so.2 -z now -z nocombreloc -o dev-adjmanager.elf \
    crt1.o crti.o crtbegin.o units/align.o "${inputs[@]}" slog.o crtend.o crtn.o
python3 "$root/tools/qnx_info.py" --paddr $fw_paddr --size $fw_size --fill-bss --data-paddr --crlf --usage "$root/src/dev-adjmanager/dev-adjmanager.use" \
    dev-adjmanager.elf dev-adjmanager \
    NAME=dev-adjmanager DATE=2008/04/29_12-08-24_UTC HOST=OEKAP727 USER=WDoczkal PLABEL=PL_qnx_dev-adjmanager_08182A QNX_VERSION=632 QNX_LABEL=RL_qnx_os_632_PSP3_08154A GCC_VERSION=3.4.4 CPU=sh
