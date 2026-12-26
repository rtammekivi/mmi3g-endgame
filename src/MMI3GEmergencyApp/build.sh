#!/usr/bin/env bash
set -euo pipefail
root=$(cd "$(dirname "$0")/../.." && pwd)
. "$root/tools/fw.sh" "${2:?usage: build.sh <outdir> <firmware>}"
case $fw_id in
    hnav) paddr=0x08724000 ;;
    bnav) paddr=0x084f6000 ;;
esac
ifs=$root/firmware/${FW_TREE}ifs-emg_41
original=$ifs/usr/apps/MMI3GEmergencyApp
sdk=$("$root/tools/qnxsdk.sh")
out=${1:?usage: build.sh <outdir> <firmware>}
gen=$out/gen
image=$out/image
layout=$root/layout/MMI3GEmergencyApp
link=$layout.link
cobjects=$layout.cobjects
rodata=0x0808f28c
bu=$BINUTILS_2_16_1
as=("$bu/gas/as-new" -little)
ld=$bu/ld/ld-new

zdir=$root/.cache/zlib-1.2.3
if [ ! -d "$zdir" ]; then
    "$root/tools/fetch_src.sh" "$root/.cache/src/zlib-1.2.3.tar.gz" \
        1795c7d067a43174113fdf03447532f373e1c6c57c08d61d9e4e9be5e244b05e \
        https://zlib.net/fossils/zlib-1.2.3.tar.gz \
        https://downloads.sourceforge.net/project/libpng/zlib/1.2.3/zlib-1.2.3.tar.gz
    ztmp=$(mktemp -d "$root/.cache/zlib.XXXXXX")
    tar -C "$ztmp" -xzf "$root/.cache/src/zlib-1.2.3.tar.gz"
    mv "$ztmp/zlib-1.2.3" "$zdir"
    rmdir "$ztmp"
fi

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
qnxdefs=(-D__QNX__ -D__QNXNTO__ -D__unix__ -D__unix -D__ELF__ -D__SH__ -D__SH4__ -D__sh__ -D__LITTLEENDIAN__)
inc=$QNX_INCLUDE
"${as[@]}" --isa=sh4 -o _floatdisf.o "$sdk/_floatdisf.s"

awk '$1=="export" {print $2}' "$link" | sort -u > exports.txt

mkdir zlib
cp -r "$zdir" zlib-1.2.3
patch -s -d zlib-1.2.3 -p1 < "$root/src/MMI3GApplication/zlib-1.2.3.patch"
zlib=(inflate inffast deflate crc32 adler32 zutil trees inftrees)
for name in "${zlib[@]}"; do
    "$GCC_3_4_4/gcc/xgcc" -B"$GCC_3_4_4/gcc/" -m4 -ml -fno-leading-underscore -nostdinc -I"$inc" -D__LANGUAGE_C \
        -D_LANGUAGE_C "${qnxdefs[@]}" -Izlib-1.2.3 -Os -fdelayed-branch -fno-crossjumping -fno-strict-aliasing \
        -fno-rerun-cse-after-loop -ffunction-sections -fdata-sections -S -o "zlib/$name.s" "zlib-1.2.3/$name.c"
    drop=($(sed -n 's/^\t\.section\t\(\.[^,]*\).*/\1/p' "zlib/$name.s" | sort -u |
        grep -vxFf <(awk -v o="$name.o" '$1==o {print $2}' "$layout.placement") || true))
    python3 -I "$root/tools/drop_sections.py" "zlib/$name.s" "${drop[@]}"
    "${as[@]}" --isa=sh4 -o "zlib/$name.o" "zlib/$name.s"
done
{ cat "$link"; awk '$2 ~ /^\.text\./ {print "import", substr($2, 7), $3}' "$layout.placement"; } > names.link
hbflags=(-Os -fno-crossjumping -fno-strict-aliasing -fno-rerun-cse-after-loop)
ircflags=(-gcc=sjlj -Os -finline-limit=47 -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-builtin
          -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-zero-initialized-in-bss)
compile() {
    local path=$1 to=$2 flags=$3 cc=$GCC_3_4_4/gcc cflags=() incs=() f
    shift 3
    [ -n "$flags" ] || flags=$(sed -n 's|^/\* cflags: \(.*\) \*/$|\1|p' "$path" | head -1)
    if [ -z "$flags" ]; then
        case $path in
            *.cpp) flags=${ircflags[*]} ;;
            *.cc) flags="${hbflags[*]} -fno-exceptions -fno-rtti -fno-builtin" ;;
            *) flags=${hbflags[*]} ;;
        esac
    fi
    for f in $flags; do
        case $f in
            -gcc=2.95) cc=$GCC_2_95_3/gcc ;;
            -gcc=3.3) cc=$GCC_3_3_5/gcc ;;
            -gcc=q3.3) cc=$GCC_3_3_QNX/gcc ;;
            -gcc=sjlj) cc=$GCC_3_4_4_SJLJ/gcc ;;
            -gcc=3.4|-qnx|-weak=*) ;;
            -I\$GCC_3_3_QNX_SRC/*) incs+=("-I$GCC_3_3_QNX_SRC/${f#-I\$GCC_3_3_QNX_SRC/}") ;;
            -I\$CC/*) incs+=("-I$cc/${f#-I\$CC/}") ;;
            -I*) incs+=("-I$root/${f#-I}") ;;
            *) cflags+=("$f") ;;
        esac
    done
    case $path in "$root"/src/MMI3GEmergencyApp/*) incs+=(-I"$root/src/MMI3GEmergencyApp") ;; esac
    case $path in
        *.cpp) incs+=(-DHB_SOURCE_FILE="\"${path##*/}\"" -I"$root/src/ircCtrl") ;;&
        *.cc|*.cpp) cflags=(-nostdinc -nostdinc++ "${incs[@]}" -I"$inc/cpp/c" -I"$inc/cpp" -I"$inc" "${cflags[@]}") ;;
        *) cflags=(-nostdinc "${incs[@]}" -I"$inc" -D__LANGUAGE_C -D_LANGUAGE_C "${cflags[@]}") ;;
    esac
    "$cc/xgcc" -B"$cc/" -m4 -ml -fno-leading-underscore "${qnxdefs[@]}" -I"$(dirname "$path")" "${cflags[@]}" "$@" \
        -S -o "$to" "$path"
}
split_source() {
    local src=$1 base n o a args
    base=$(echo "${1%.*}" | tr / _)
    compile "$root/$src" "cs/$base.s" "" -ffunction-sections
    sed -n 's|^/\* asmtree-syms: \(.*\) \*/$|\1|p' "$root/$src" | tr ' ' '\n' | tr '=' ' ' |
        awk 'NF == 2 {printf "%s %08x\n", $1, strtonum($2)}' > "cs/$base.syms"
    mv "cs/$base.s" "cs/$base.shared.s"
    python3 -I "$root/tools/sharesyms.py" "$layout.shared" "$src" "cs/$base.shared.s" "cs/$base.syms" $rodata "cs/$base.s"
    : > "cs/$base.syms"
    python3 -I "$root/tools/splitfuncs.py" --data=$rodata --lits="cs/$base.lits.s" "cs/$base.s" cs exports.txt \
        names.link "cs/$base.syms" > "cs/$base.split"
    "${as[@]}" --isa=sh4 -o "cs/$base.lits.o" "cs/$base.lits.s"
    while read -r n o a; do
        "${as[@]}" --isa=sh4 -o "$o" "${o%.o}.s"
    done < "cs/$base.split"
    python3 -I "$root/tools/litresolve.py" "$original" "cs/$base.lits.o" $(awk '{print $2}' "cs/$base.split") > "cs/$base.bind"
    while read -r o args; do
        sh4-unknown-linux-gnu-objcopy $args "$o"
    done < "cs/$base.bind"
    rm "cs/$base.lits.o"
}
splits=($(awk '$1=="split" {print $2}' "$cobjects"))
jobs=${BUILD_JOBS:-$(nproc)}
for ((j = 0; j < jobs; j++)); do
    for ((i = j; i < ${#splits[@]}; i += jobs)); do
        split_source "${splits[i]}"
    done &
    pids[j]=$!
done
for p in "${pids[@]}"; do
    wait "$p"
done
shopt -s nullglob
cat cs/*.split /dev/null > cplace.txt
dup=$(awk '{print $3}' cplace.txt | sort | uniq -d)
[ -z "$dup" ] || { echo "defined in two sources:" $dup >&2; exit 1; }
while read -r addr src sections flags; do
    case $addr in ''|'#'*|split) continue ;; esac
    compile "${src//\$GCC_3_3_QNX_SRC/$GCC_3_3_QNX_SRC}" "c/c_$addr.s" "$flags"
    "${as[@]}" --isa=sh4 -o "c/c_$addr.o" "c/c_$addr.s"
    sh4-unknown-linux-gnu-objcopy -R .comment -R .ident -W __cxa_pure_virtual "c/c_$addr.o"
    echo "c_$addr c/c_$addr.o $addr $sections" >> cplace.txt
done < "$cobjects"
sh4-unknown-linux-gnu-nm -g --defined-only _floatdisf.o zlib/*.o | awk 'NF==3 {print $3}' > real.txt
python3 -I "$root/tools/cplace.py" --real real.txt "$link" cplace.txt c
awk -v OFS=' ' '{print $1, $2}' cplace.txt > members.txt
{ printf zlib; printf ' zlib/%s.o' "${zlib[@]}"; echo; } >> members.txt
awk '$1=="object" {print > "cobjects.txt"} $1=="place" {print $2, $3, $4 > "placement.txt"} $1=="extern" {print $2, $3 > "extern.txt"}' c/*.place
cat "$layout.placement" >> placement.txt
ln -sf -t objs "$out"/c/*.o "$out"/cs/*.o "$out"/zlib/*.o
order=$(python3 -I "$root/tools/link_order.py" "$link" cobjects.txt members.txt link.txt)
"$root/tools/fwasm.sh" "$original" MMI3GEmergencyApp link.txt "$out"
objs=(c/*.o cs/*.o zlib/*.o)
sh4-unknown-linux-gnu-nm --defined-only "${objs[@]}" | awk 'NF==3 {print $3}' | sort -u > defined.txt
sh4-unknown-linux-gnu-nm -u "${objs[@]}" | awk 'NF==2 {print $2}' | sort -u > undefined.txt
sort -u extern.txt | awk 'NR==FNR {def[$1]=1; next} FILENAME=="undefined.txt" {und[$1]=1; next} ($1 in und) && !($1 in def)' \
    defined.txt undefined.txt - > need.txt
python3 "$root/tools/linkasm.py" --objects objs --placement placement.txt --need-file need.txt \
    "$image" "$gen" link.txt units
for u in units/unit*.s; do
    "${as[@]}" --isa=sh4 --no-pad-sections -o "${u%.s}.o" "$u"
done

awk '$1=="names" {f = "names" $2 ".s"; for (i = 3; i <= NF; i++) print "\t.global " $i > f}' "$link"
for f in names@*.s; do
    "${as[@]}" --isa=sh4 -o "${f%.s}.o" "$f"
done

libs=(usr/lib/libgf.so.1 lib/libFF-T2K.so.2 proc/boot/libsocket.so.2 proc/boot/libecpp-ne.so.4 proc/boot/libc.so.2)
for l in "${libs[@]}"; do
    python3 "$root/tools/soshdr.py" --sizes-from "$original" "$ifs/$l" "$(basename "$l")"
done

inputs=()
for x in $order; do
    case $x in
        @GF) inputs+=(libgf.so.1 libFF-T2K.so.2) ;;
        @LIBS) inputs+=(libsocket.so.2) ;;
        @LIBC) inputs+=(libecpp-ne.so.4 _floatdisf.o libc.so.2) ;;
        @*) inputs+=("names$x.o") ;;
        *) inputs+=("$x") ;;
    esac
done
"$ld" -EL -m shlelf_nto -dynamic-linker /usr/lib/ldqnx.so.2 -z now -z nocombreloc -o MMI3GEmergencyApp.elf \
    crt1.o crti.o crtbegin.o "${inputs[@]}" crtend.o crtn.o
python3 "$root/tools/mkifs_strip.py" --paddr $paddr --size 0x60818 --zero-rw-paddr MMI3GEmergencyApp.elf MMI3GEmergencyApp
