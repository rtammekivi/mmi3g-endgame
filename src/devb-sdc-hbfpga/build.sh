#!/usr/bin/env bash
set -euo pipefail
root=$(cd "$(dirname "$0")/../.." && pwd)
. "$root/tools/fw.sh" "${2:?usage: build.sh <outdir> <firmware>}"
fw_place mnt/ifs-root/usr/bin/devb-sdc-hbfpga
ifs=$root/firmware/${FW_TREE}ifs-root_41
original=$ifs/mnt/ifs-root/usr/bin/devb-sdc-hbfpga
sdk=$("$root/tools/qnxsdk.sh")
out=${1:?usage: build.sh <outdir> <firmware>}
gen=$out/gen
image=$out/image
link=$root/layout/devb-sdc-hbfpga.link
cobjects=$root/layout/devb-sdc-hbfpga.cobjects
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
sdk_obj crti - note "${pic[@]}" "${variant[@]}" --defsym SHARED=1
sdk_obj crtn - note "${pic[@]}" "${variant[@]}" --defsym SHARED=1
sdk_obj crtbegin abs note "${pic[@]}" "${variant[@]}" --defsym SHARED=1
sdk_obj crtend abs note "${pic[@]}" "${variant[@]}" --defsym SHARED=1

libgcc=(_set_fpscr.o)
"${as[@]}" --isa=sh4a --defsym L_set_fpscr=1 -o _set_fpscr.o "$sdk/lib1funcs-3.4.s"
sh4-unknown-linux-gnu-objcopy --strip-symbol L_set_fpscr _set_fpscr.o
g34=$GCC_3_4_4/gcc
lgflags=(-m4 -ml -fno-leading-underscore -nostdinc -I"$root/src/ndr/libgcc" -I"$GCC_3_4_4_SRC/gcc"
         -I"$GCC_3_4_4_SRC/gcc/config" -I"$GCC_3_4_4_SRC/include" -isystem "$g34/ginclude" -I"$QNX_INCLUDE"
         -D__QNX__ -D__QNXNTO__ -D__unix__ -D__unix -D__ELF__ -D__SH__ -D__SH4__ -D__sh__ -D__LITTLEENDIAN__
         -DIN_GCC -DIN_LIBGCC2 -D__GCC_FLOAT_NOT_NEEDED -Dinhibit_libc -O2 -fno-delayed-branch -fno-regmove -w)
"$g34/xgcc" -B"$g34/" "${lgflags[@]}" -S -o divdi.s "$GCC_3_3_QNX_SRC/gcc/config/sh/divdi.c"
for f in ashldi3 udivmoddi4 clz; do
    "$g34/xgcc" -B"$g34/" "${lgflags[@]}" -DL_$f -S -o _$f.s "$GCC_3_4_4_SRC/gcc/libgcc2.c"
done
for f in _ashldi3 divdi _udivmoddi4 _clz; do
    "${as[@]}" --isa=sh4a -o $f.o $f.s
    libgcc+=($f.o)
done

: > members.txt
: > cobjects.txt
: > extern.txt
: > placement.txt
: > cplace.txt
qnxdefs=(-D__QNX__ -D__QNXNTO__ -D__unix__ -D__unix -D__ELF__ -D__SH__ -D__SH4__ -D__sh__ -D__LITTLEENDIAN__)
inc=$QNX_INCLUDE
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
    case $src in /*) path=$src ;; *) path=$root/$src ;; esac
    [ -n "$flags" ] || flags=$(sed -n 's|^/\* cflags: \(.*\) \*/$|\1|p' "$path" | head -1)
    cc=$GCC_3_4_4/gcc
    cflags=()
    asflags=()
    redef=()
    for f in $flags; do
        case $f in
            -redefine-sym=*) redef+=("--redefine-sym=${f#-redefine-sym=}") ;;
            -gcc=2.95) cc=$GCC_2_95_3/gcc ;;
            -nopad) asflags=(--no-pad-sections) ;;
            *) cflags+=("$f") ;;
        esac
    done
    case $path in
        *.cc) cflags=(-nostdinc -nostdinc++ -I"$inc/cpp/c" -I"$inc/cpp" -I"$inc" "${cflags[@]}") ;;
        *) cflags=(-nostdinc -I"$inc" -D__LANGUAGE_C -D_LANGUAGE_C "${cflags[@]}") ;;
    esac
    "$cc/xgcc" -B"$cc/" -m4a -ml -fno-leading-underscore "${qnxdefs[@]}" -I"$(dirname "$path")" -I"$root/src/deva-ctrl-hbfab" "${cflags[@]}" \
        -S -o "c/$name.s" "$path"
    "${as[@]}" --isa=sh4a "${asflags[@]}" -o "c/$name.o" "c/$name.s"
    sh4-unknown-linux-gnu-objcopy -R .comment -R .ident "${redef[@]}" "c/$name.o"
    echo "$name c/$name.o $addr$sections" >> cplace.txt
done < <(cat "$cobjects" 2>/dev/null || true)
if [ -s cplace.txt ]; then
    sh4-unknown-linux-gnu-nm -g --defined-only "${libgcc[@]}" | awk 'NF==3 {print $3}' > real.txt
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
"$root/tools/fwasm.sh" "$original" devb-sdc-hbfpga link.txt "$out"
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
python3 "$root/tools/linkasm.py" --pic "$original" --objects objs --placement placement.txt --need-file need.txt \
    "$image" "$gen" link.txt units
for u in units/unit*.s; do
    "${as[@]}" --isa=sh4a --no-pad-sections -o "${u%.s}.o" "$u"
done

python3 "$root/tools/soshdr.py" --sizes-from "$original" "$ifs/mnt/ifs-root/lib/libcam.so.2" libcam.so.2
python3 "$root/tools/soshdr.py" --sizes-from "$original" "$ifs/proc/boot/libc.so.2" libc.so.2

inputs=()
for x in $order; do
    case $x in
        @CAM) inputs+=(libcam.so.2) ;;
        @LIBC) inputs+=("${libgcc[@]}" libc.so.2) ;;
        *) inputs+=("$x") ;;
    esac
done
"$ld" -EL -m shlelf_nto -dynamic-linker /usr/lib/ldqnx.so.2 -z now -z nocombreloc -o devb-sdc-hbfpga.elf \
    crt1.o crti.o crtbegin.o "${inputs[@]}" crtend.o crtn.o
python3 "$root/tools/qnx_info.py" --paddr $fw_paddr --size $fw_size --usage "$root/src/devb-sdc-hbfpga/devb-sdc-hbfpga.use" \
    devb-sdc-hbfpga.elf devb-sdc-hbfpga NAME=devb-sdc-hbfpga DATE=2008/11/13_07-26-02_UTC HOST=OEKAN238 \
    USER=JFelleisen PLABEL=PL_qnx_devb-sdc-hbfpga_FVer2.1.6_08464A QNX_VERSION=632 \
    QNX_LABEL=RL_qnx_os_632_PSP3_08452A GCC_VERSION=3.4.4 CPU=sh
