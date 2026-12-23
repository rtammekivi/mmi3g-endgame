#!/usr/bin/env bash
set -euo pipefail
root=$(cd "$(dirname "$0")/../.." && pwd)
. "$root/tools/fw.sh" "${2:?usage: build.sh <outdir> <firmware>}"
fw_place mnt/ifs-root/usr/bin/srv-hddmgr
ifs=$root/firmware/${FW_TREE}ifs-root_41
original=$ifs/mnt/ifs-root/usr/bin/srv-hddmgr
src=$root/src/srv-hddmgr
sdk=$("$root/tools/qnxsdk.sh")
out=${1:?usage: build.sh <outdir> <firmware>}
gen=$out/gen
image=$out/image
link=$root/layout/srv-hddmgr.link
cobjects=$root/layout/srv-hddmgr.cobjects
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
inc=$QNX_INCLUDE
libgcc=()
for f in movstr_i4 sdivsi3_i4 udivsi3_i4 set_fpscr; do
    "${as[@]}" --isa=sh4 --defsym L_$f=1 -o _$f.o "$sdk/lib1funcs-3.4.s"
    libgcc+=(_$f.o)
done

: > members.txt
: > cobjects.txt
: > extern.txt
: > placement.txt
: > cplace.txt
awk '$1=="export" {print $2}' "$link" | sort -u > exports.txt
hddflags=(-Os -fno-omit-frame-pointer -fno-strict-aliasing -fno-unit-at-a-time -fno-crossjumping -fno-rerun-cse-after-loop
    -ffunction-sections -fdata-sections -fno-zero-initialized-in-bss)
while read -r addr file rest; do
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
    cflags=()
    asflags=()
    drop=()
    for f in $flags; do
        case $f in
            -nopad) asflags=(--no-pad-sections) ;;
            -drop=*) drop+=("${f#-drop=}") ;;
            *) cflags+=("$f") ;;
        esac
    done
    [ ${#cflags[@]} -gt 0 ] || cflags=("${hddflags[@]}")
    cc=("$GCC_3_4_4/gcc/xgcc" -B"$GCC_3_4_4/gcc/" -m4 -ml -fno-leading-underscore "${qnxdefs[@]}" -nostdinc -I"$src"
        -I"$inc" -D__LANGUAGE_C -D_LANGUAGE_C "${cflags[@]}")
    if [ "$addr" = split ]; then
        base=$(basename "${file%.*}")
        "${cc[@]}" -ffunction-sections -S -o "cs/$base.s" "$root/$file"
        : > "cs/$base.syms"
        python3 -I "$root/tools/splitfuncs.py" --data=0x0805170c --lits="cs/$base.lits.s" "cs/$base.s" cs exports.txt \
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
    "${cc[@]}" -S -o "c/$name.s" "$root/$file"
    if [ ${#drop[@]} -gt 0 ]; then
        python3 -I "$root/tools/drop_sections.py" "c/$name.s" "${drop[@]}"
    fi
    "${as[@]}" --isa=sh4 "${asflags[@]}" -o "c/$name.o" "c/$name.s"
    sh4-unknown-linux-gnu-objcopy -R .comment -R .ident "c/$name.o"
    case $sections in *.rodata.@=*)
        run=$(sh4-unknown-linux-gnu-readelf -SW "c/$name.o" | sed 's/^ *\[ *[0-9]*\] //' |
            awk '$1 ~ /^\.rodata\./ {print $1, $5}')
        at=$((16#$(sed 's/.*\.rodata\.@=\([0-9a-f]*\).*/\1/' <<< "$sections")))
        sections=$(sed 's/ \.rodata\.@=[0-9a-f]*//' <<< "$sections")
        while read -r s n; do
            sections+=" $s=$(printf %08x $at)"
            at=$((at + 16#$n))
        done <<< "$run" ;;
    esac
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
"$root/tools/fwasm.sh" "$original" srv-hddmgr link.txt "$out"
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
"$ld" -EL -m shlelf_nto -dynamic-linker /usr/lib/ldqnx.so.2 -z now -z nocombreloc -o srv-hddmgr.elf \
    crt1.o crti.o crtbegin.o "${inputs[@]}" crtend.o crtn.o
python3 "$root/tools/qnx_info.py" --paddr $fw_paddr --size $fw_size --load-paddr --fill-bss \
    --usage-raw "$src/srv-hddmgr.use" srv-hddmgr.elf srv-hddmgr
