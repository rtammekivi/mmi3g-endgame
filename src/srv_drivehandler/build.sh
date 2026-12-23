#!/usr/bin/env bash
set -euo pipefail
root=$(cd "$(dirname "$0")/../.." && pwd)
. "$root/tools/fw.sh" "${2:?usage: build.sh <outdir> <firmware>}"
fw_place mnt/ifs-root/usr/bin/srv_drivehandler
ifs=$root/firmware/${FW_TREE}ifs-root_41
original=$ifs/mnt/ifs-root/usr/bin/srv_drivehandler
sdk=$("$root/tools/qnxsdk.sh")
out=${1:?usage: build.sh <outdir> <firmware>}
gen=$out/gen
image=$out/image
link=$root/layout/srv_drivehandler.link
cobjects=$root/layout/srv_drivehandler.cobjects
bu=$BINUTILS_2_16_1
as=("$bu/gas/as-new" -little)
ld=$bu/ld/ld-new

rm -rf "$out"
mkdir -p "$out/units" "$out/c" "$out/cs" "$out/objs"
cd "$out"

variant=(--defsym VARIANT_a=1 --defsym VARIANT_le=1 --defsym VARIANT_startup=1)
pic=(--defsym __PIC__=1)
sdk_obj() {
    local name=$1 abs=$2
    shift 2
    sed '/^\t\.section \.note,/{N;d}' "$sdk/$name.s" > "$name.s"
    "${as[@]}" "$@" -o "$name.o" "$name.s"
    if [ "$abs" = abs ]; then
        sh4-unknown-linux-gnu-objcopy --add-symbol '*ABS*=0,local' "$name.o"
    fi
}
sdk_obj crt1 abs "${variant[@]}"
sdk_obj crti - "${pic[@]}" "${variant[@]}" --defsym SHARED=1
sdk_obj crtn - "${pic[@]}" "${variant[@]}" --defsym SHARED=1
sdk_obj crtbegin abs "${pic[@]}" "${variant[@]}" --defsym SHARED=1
sdk_obj crtend abs "${pic[@]}" "${variant[@]}" --defsym SHARED=1
"${as[@]}" --isa=sh4 -o slog.o "$sdk/slog-1.17-nopic.s"
qnxdefs=(-D__QNX__ -D__QNXNTO__ -D__unix__ -D__unix -D__ELF__ -D__SH__ -D__SH4__ -D__sh__ -D__LITTLEENDIAN__)
case $2 in bnav) qnxdefs+=(-DPROCESS_CHECKSUM=0xb799ff54) ;; esac
inc=$QNX_INCLUDE
libgcc=()
for f in movstr_i4 sdivsi3_i4 udivsi3_i4 set_fpscr; do
    "${as[@]}" --isa=sh4 --defsym L_$f=1 -o _$f.o "$sdk/lib1funcs-3.4.s"
    libgcc+=(_$f.o)
done
g34=$GCC_3_4_4/gcc
lgflags=(-m4 -ml -fno-leading-underscore -nostdinc -I"$root/src/ndr/libgcc" -I"$GCC_3_4_4_SRC/gcc"
         -I"$GCC_3_4_4_SRC/gcc/config" -I"$GCC_3_4_4_SRC/include" -isystem "$g34/ginclude" -I"$inc" "${qnxdefs[@]}"
         -DIN_GCC -DIN_LIBGCC2 -D__GCC_FLOAT_NOT_NEEDED -Dinhibit_libc -O2 -fno-delayed-branch -fno-regmove -w)
"${as[@]}" --isa=sh4 -o _floatdisf.o "$sdk/_floatdisf.s"
libgcc+=(_floatdisf.o)
"$g34/xgcc" -B"$g34/" "${lgflags[@]}" -S -o divdi.s "$GCC_3_3_QNX_SRC/gcc/config/sh/divdi.c"
"${as[@]}" --isa=sh4 -o divdi.o divdi.s
libgcc+=(divdi.o)
for f in udivmoddi4 clz; do
    "$g34/xgcc" -B"$g34/" "${lgflags[@]}" -DL_$f -S -o _$f.s "$GCC_3_4_4_SRC/gcc/libgcc2.c"
    "${as[@]}" --isa=sh4 -o _$f.o _$f.s
    libgcc+=(_$f.o)
done

: > members.txt
: > cobjects.txt
: > extern.txt
: > placement.txt
: > cplace.txt
awk '$1=="export" {print $2}' "$link" | sort -u > exports.txt
dhflags=(-Os -fno-crossjumping -fno-strict-aliasing -fno-rerun-cse-after-loop)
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
    src=${src//\$GCC_3_3_QNX_SRC/$GCC_3_3_QNX_SRC}
    case $src in /*) path=$src ;; *) path=$root/$src ;; esac
    [ -n "$flags" ] || flags=$(sed -n 's|^/\* cflags: \(.*\) \*/$|\1|p' "$path" | head -1)
    if [ -z "$flags" ]; then
        flags="${dhflags[*]}"
        case $path in *.cc) flags+=" -fno-exceptions -fno-rtti -fno-builtin" ;; esac
    fi
    cc=$GCC_3_4_4/gcc
    cflags=()
    incs=()
    asflags=()
    weak=()
    for f in $flags; do
        case $f in
            -gcc=2.95) cc=$GCC_2_95_3/gcc ;;
            -gcc=q3.3) cc=$GCC_3_3_QNX/gcc ;;
            -gcc=3.4) ;;
            -I\$GCC_3_3_QNX_SRC/*) incs+=("-I$GCC_3_3_QNX_SRC/${f#-I\$GCC_3_3_QNX_SRC/}") ;;
            -I\$CC/*) incs+=("-I$cc/${f#-I\$CC/}") ;;
            -I*) incs+=("-I$root/${f#-I}") ;;
            -nopad) asflags=(--no-pad-sections) ;;
            -weak=*) weak+=(-W "${f#-weak=}") ;;
            *) cflags+=("$f") ;;
        esac
    done
    case $path in
        *.cc) cflags=(-nostdinc -nostdinc++ "${incs[@]}" -I"$inc/cpp/c" -I"$inc/cpp" -I"$inc" "${cflags[@]}") ;;
        *) cflags=(-nostdinc "${incs[@]}" -I"$inc" -D__LANGUAGE_C -D_LANGUAGE_C "${cflags[@]}") ;;
    esac
    if [ "$addr" = split ]; then
        base=$(basename "${path%.*}")
        "$cc/xgcc" -B"$cc/" -m4 -ml -fno-leading-underscore "${qnxdefs[@]}" -I"$(dirname "$path")" "${cflags[@]}" \
            -ffunction-sections -S -o "cs/$base.s" "$path"
        sed -n 's|^/\* asmtree-syms: \(.*\) \*/$|\1|p' "$path" | tr ' ' '\n' | tr '=' ' ' |
            awk 'NF == 2 {printf "%s %08x\n", $1, strtonum($2)}' > "cs/$base.syms"
        python3 -I "$root/tools/splitfuncs.py" --data=0x080751ac --lits="cs/$base.lits.s" "cs/$base.s" cs exports.txt \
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
    sh4-unknown-linux-gnu-objcopy -R .comment -R .ident "${weak[@]}" "c/$name.o"
    echo "$name c/$name.o $addr$sections" >> cplace.txt
done < <(cat "$cobjects" 2>/dev/null || true)
if [ -s cplace.txt ]; then
    sh4-unknown-linux-gnu-nm -g --defined-only slog.o "${libgcc[@]}" | awk 'NF==3 {print $3}' > real.txt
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
"$root/tools/fwasm.sh" "$original" srv_drivehandler link.txt "$out"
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
for u in units/unit*.s; do
    "${as[@]}" --isa=sh4 --no-pad-sections -o "${u%.s}.o" "$u"
done

for l in usr/lib/libsocket.so.2 lib/libecpp-ne.so.4; do
    python3 "$root/tools/soshdr.py" --sizes-from "$original" "$ifs/mnt/ifs-root/$l" "$(basename "$l")"
done
python3 "$root/tools/soshdr.py" --sizes-from "$original" "$ifs/proc/boot/libc.so.2" libc.so.2

inputs=()
for x in $order; do
    case $x in
        @LIBS) inputs+=(libsocket.so.2) ;;
        @LIBE) inputs+=(libecpp-ne.so.4 "${libgcc[@]}") ;;
        @LIBC) inputs+=(libc.so.2 slog.o) ;;
        *) inputs+=("$x") ;;
    esac
done
"$ld" -EL -m shlelf_nto -dynamic-linker /usr/lib/ldqnx.so.2 -z now -z nocombreloc -o srv_drivehandler.elf \
    crt1.o crti.o crtbegin.o "${inputs[@]}" crtend.o crtn.o
python3 "$root/tools/qnx_info.py" --paddr $fw_paddr --size $fw_size --load-paddr --fill-bss \
    --usage-raw "$root/src/srv_drivehandler/srv_drivehandler.use" srv_drivehandler.elf srv_drivehandler
