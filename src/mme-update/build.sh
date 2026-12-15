#!/usr/bin/env bash
set -euo pipefail
root=$(cd "$(dirname "$0")/../.." && pwd)
ifs=$root/firmware/3gh-k0257/0257_6---5th_3_MU9308_ifs-root_41
original=$ifs/mnt/ifs-root/usr/bin/mme-update
sdk=$("$root/tools/qnxsdk.sh")
out=${1:?usage: build.sh <outdir>}
gen=$out/gen
image=$out/image
link=$root/layout/mme-update.link
cobjects=$root/layout/mme-update.cobjects
bu=$BINUTILS_2_16_1
as=("$bu/gas/as-new" -little)
ld=$bu/ld/ld-new

rm -rf "$out"
mkdir -p "$out/units" "$out/c" "$out/objs"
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
g34=$GCC_3_4_4/gcc
lgflags=(-m4 -ml -fno-leading-underscore -nostdinc -I"$root/src/ndr/libgcc" -I"$GCC_3_4_4_SRC/gcc"
         -I"$GCC_3_4_4_SRC/gcc/config" -I"$GCC_3_4_4_SRC/include" -isystem "$g34/ginclude" -I"$inc" "${qnxdefs[@]}"
         -DIN_GCC -DIN_LIBGCC2 -D__GCC_FLOAT_NOT_NEEDED -Dinhibit_libc -O2 -fno-delayed-branch -fno-regmove -w)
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
    src=${src//\$OPENQNX/$OPENQNX}
    src=${src//\$QNX_SLOG/$QNX_SLOG}
    case $src in
        libgcc2:*) src=${src//+/ } ;;
    esac
    case $src in
        lib1funcs:*)
            printf '\t.set\t%s,1\n' "${src#lib1funcs:}" | cat - "$sdk/lib1funcs-3.4.s" > "c/$name.s"
            "${as[@]}" --isa=sh4 --no-pad-sections -o "c/$name.o" "c/$name.s"
            echo "$name c/$name.o $addr$sections" >> cplace.txt
            continue ;;
        divdi)
            "$g34/xgcc" -B"$g34/" "${lgflags[@]}" -S -o "c/$name.s" "$GCC_3_3_QNX_SRC/gcc/config/sh/divdi.c"
            "${as[@]}" --isa=sh4 -o "c/$name.o" "c/$name.s"
            echo "$name c/$name.o $addr$sections" >> cplace.txt
            continue ;;
        libgcc2:*)
            parts=()
            for l in ${src#libgcc2:}; do
                "$g34/xgcc" -B"$g34/" "${lgflags[@]}" -DL_$l -S -o "c/${name}_$l.s" "$GCC_3_4_4_SRC/gcc/libgcc2.c"
                "${as[@]}" --isa=sh4 -o "c/${name}_$l.o" "c/${name}_$l.s"
                parts+=("c/${name}_$l.o")
            done
            "$ld" -EL -r -o "c/$name.o" "${parts[@]}"
            rm "${parts[@]}"
            echo "$name c/$name.o $addr$sections" >> cplace.txt
            continue ;;
    esac
    case $src in /*) path=$src ;; *) path=$root/$src ;; esac
    [ -n "$flags" ] || flags=$(sed -n 's|^/\* cflags: \(.*\) \*/$|\1|p' "$path" | head -1)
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
    "$cc/xgcc" -B"$cc/" -m4 -ml -fno-leading-underscore "${qnxdefs[@]}" -I"$(dirname "$path")" "${cflags[@]}" \
        -S -o "c/$name.s" "$path"
    "${as[@]}" --isa=sh4 "${asflags[@]}" -o "c/$name.o" "c/$name.s"
    sh4-unknown-linux-gnu-objcopy -R .comment -R .ident "${redef[@]}" "c/$name.o"
    echo "$name c/$name.o $addr$sections" >> cplace.txt
done < <(cat "$cobjects" 2>/dev/null || true)
if [ -s cplace.txt ]; then
    : > real.txt
    python3 -I "$root/tools/cplace.py" --real real.txt "$link" cplace.txt c
    while read -r name obj rest; do
        grep '^object ' "c/$name.place" >> cobjects.txt
        awk '$1=="place" {print $2, $3, $4}' "c/$name.place" >> placement.txt
        echo "$name $obj" >> members.txt
        awk '$1=="extern" {print $2, $3}' "c/$name.place" >> extern.txt
        ln -sf "$out/$obj" objs/
    done < cplace.txt
fi
order=$(python3 -I "$root/tools/link_order.py" "$link" cobjects.txt members.txt link.txt)
"$root/tools/fwasm.sh" "$original" mme-update link.txt "$out"
shopt -s nullglob
objs=(c/*.o)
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
"$ld" -EL -m shlelf_nto -dynamic-linker /usr/lib/ldqnx.so.2 -z now -z nocombreloc -o mme-update.elf \
    crt1.o crti.o crtbegin.o "${inputs[@]}" crtend.o crtn.o
python3 "$root/tools/qnx_info.py" --paddr 0x0cf54000 --size 45056 --data-paddr --fill-bss \
    --no-final-newline --usage "$root/src/mme-update/mme-update.use" mme-update.elf mme-update NAME=mme-update \
    DATE=2008/03/04_16-15-10_UTC HOST=OEKAP692 USER=NPatil PLABEL=PL_qnx_vdev-medialaunch_08102A QNX_VERSION=630 \
    QNX_LABEL=RL_qnx_os_630SP2_PSP10_08101A GCC_VERSION=3.4.4 CPU=sh
