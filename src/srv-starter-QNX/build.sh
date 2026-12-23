#!/usr/bin/env bash
set -euo pipefail
root=$(cd "$(dirname "$0")/../.." && pwd)
. "$root/tools/fw.sh" "${2:?usage: build.sh <outdir> <firmware>}"
fw_place mnt/ifs-root/usr/bin/srv-starter-QNX
ifs=$root/firmware/${FW_TREE}ifs-root_41
original=$ifs/mnt/ifs-root/usr/bin/srv-starter-QNX
sdk=$("$root/tools/qnxsdk.sh")
out=${1:?usage: build.sh <outdir> <firmware>}
gen=$out/gen
image=$out/image
link=$root/layout/srv-starter-QNX.link
cobjects=$root/layout/srv-starter-QNX.cobjects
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
sdk_obj crti - nonote "${pic[@]}" "${variant[@]}" --defsym SHARED=1
sdk_obj crtn - nonote "${pic[@]}" "${variant[@]}" --defsym SHARED=1
sdk_obj crtbegin abs nonote "${pic[@]}" "${variant[@]}" --defsym SHARED=1
sdk_obj crtend abs nonote "${pic[@]}" "${variant[@]}" --defsym SHARED=1
"${as[@]}" --isa=sh3e -o slog.o "$sdk/slog-1.17-nopic.s"
for f in sdivsi3_i4 udivsi3_i4 set_fpscr; do
    "${as[@]}" --isa=sh4 --defsym L_$f=1 -o _$f.o "$sdk/lib1funcs-3.4.s"
    sh4-unknown-linux-gnu-objcopy --strip-symbol L_$f _$f.o
done
"$bu/binutils/ar" rc libgcc.a _sdivsi3_i4.o _udivsi3_i4.o _set_fpscr.o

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
    for f in $flags; do
        case $f in
            -gcc=2.95) cc=$GCC_2_95_3/gcc ;;
            -nopad) asflags=(--no-pad-sections) ;;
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
    sh4-unknown-linux-gnu-objcopy -R .comment -R .ident "c/$name.o"
    for kind in rodata data bss; do
        case $sections in *.$kind.@=*) ;; *) continue ;; esac
        run=$(sh4-unknown-linux-gnu-readelf -SW "c/$name.o" | sed 's/^ *\[ *[0-9]*\] //' |
            awk -v k="^\\.$kind\\." '$1 ~ k {print $1, $5}')
        at=$((16#$(sed "s/.*\.$kind\.@=\([0-9a-f]*\).*/\1/" <<< "$sections")))
        sections=$(sed "s/ \.$kind\.@=[0-9a-f]*//" <<< "$sections")
        while read -r s n; do
            sections+=" $s=$(printf %08x $at)"
            at=$((at + 16#$n))
        done <<< "$run"
    done
    echo "$name c/$name.o $addr$sections" >> cplace.txt
done < <(cat "$cobjects" 2>/dev/null || true)
if [ -s cplace.txt ]; then
    sh4-unknown-linux-gnu-nm -g --defined-only slog.o _sdivsi3_i4.o _udivsi3_i4.o _set_fpscr.o | awk 'NF==3 {print $3}' > real.txt
    python3 -I "$root/tools/cplace.py" "$link" cplace.txt c --real real.txt
    while read -r name obj rest; do
        grep '^object ' "c/$name.place" >> cobjects.txt
        awk '$1=="place" {print $2, $3, $4}' "c/$name.place" >> placement.txt
        echo "$name $obj" >> members.txt
        awk '$1=="extern" {print $2, $3}' "c/$name.place" >> extern.txt
        ln -sf "$out/$obj" objs/
    done < cplace.txt
fi
order=$(python3 -I "$root/tools/link_order.py" "$link" cobjects.txt members.txt link.txt)
"$root/tools/fwasm.sh" "$original" srv-starter-QNX link.txt "$out"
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

python3 "$root/tools/soshdr.py" --sizes-from "$original" --drop _DYNAMIC "$ifs/mnt/ifs-root/usr/lib/libsocket.so.2" \
    libsocket.so.2
python3 "$root/tools/soshdr.py" --sizes-from "$original" "$ifs/mnt/ifs-root/lib/libecpp-ne.so.4" libecpp-ne.so.4
python3 "$root/tools/soshdr.py" --sizes-from "$original" "$ifs/proc/boot/libc.so.2" libc.so.2

inputs=()
for x in $order; do
    case $x in
        @LIBS) inputs+=(libsocket.so.2 libecpp-ne.so.4 libgcc.a libc.so.2) ;;
        *) inputs+=("$x") ;;
    esac
done
"$ld" -EL -m shlelf_nto -dynamic-linker /usr/lib/ldqnx.so.2 -z now -z nocombreloc -o srv-starter-QNX.elf \
    crt1.o crti.o crtbegin.o "${inputs[@]}" slog.o crtend.o crtn.o
"$root/tools/mkifs_strip.py" --paddr $fw_paddr --size $fw_size --fill-bss srv-starter-QNX.elf srv-starter-QNX
