#!/usr/bin/env bash
set -euo pipefail
root=$(cd "$(dirname "$0")/../.." && pwd)
. "$root/tools/fw.sh" "${2:?usage: build.sh <outdir> <firmware>}"
fw_place mnt/ifs-root/usr/bin/SSSProcess
ifs=$root/firmware/${FW_TREE}ifs-root_41
original=$ifs/mnt/ifs-root/usr/bin/SSSProcess
sdk=$("$root/tools/qnxsdk.sh")
out=${1:?usage: build.sh <outdir> <firmware>}
gen=$out/gen
image=$out/image
bu=$BINUTILS_2_16_1
gcc=$GCC_3_4_4/gcc
gcc33=$GCC_3_3_5/gcc
inc=$QNX_INCLUDE
as=("$bu/gas/as-new" -little)
ld=$bu/ld/ld-new

rm -rf "$out"
mkdir -p "$out/units" "$out/c"
cd "$out"
pinned=$root/layout/SSSProcess.pinned
cobjects=$root/layout/SSSProcess.cobjects
if [ -f "$pinned" ]; then
    cobjects=$pinned
fi

variant=(--defsym VARIANT_a=1 --defsym VARIANT_le=1 --defsym VARIANT_startup=1)
pic=(--defsym __PIC__=1)
sdk_obj() {
    local name=$1 abs=$2
    shift 2
    "${as[@]}" "$@" -o "$name.o" "$sdk/$name.s"
    if [ "$abs" = abs ]; then
        sh4-unknown-linux-gnu-objcopy --add-symbol '*ABS*=0,local' "$name.o"
    fi
}
sdk_obj crt1 abs "${variant[@]}"
sdk_obj crti - "${pic[@]}" "${variant[@]}" --defsym SHARED=1
sdk_obj crtn - "${pic[@]}" "${variant[@]}" --defsym SHARED=1
sdk_obj crtbegin abs "${pic[@]}" "${variant[@]}" --defsym SHARED=1
sdk_obj crtend abs "${pic[@]}" "${variant[@]}" --defsym SHARED=1

qnxdefs=(-D__LANGUAGE_C -D_LANGUAGE_C -D__QNX__ -D__QNXNTO__ -D__unix__ -D__unix -D__ELF__ -D__SH__ -D__SH4__ -D__sh__
         -D__LITTLEENDIAN__)
: > members.txt
: > placement.txt
: > cobjects.txt
: > extern.txt
: > cplace.txt
compile_unit() {
    local addr=$1 src=$2 name flags cc asflags redef
    name=c_$addr
    if [ "${src##*.}" = s ]; then
        flags=$(sed -n 's|^/\* asflags: \(.*\) \*/$|\1|p' "$root/$src" | head -1)
        "${as[@]}" -I "$sdk" $flags -o "c/$name.o" "$root/$src"
        sh4-unknown-linux-gnu-nm "c/$name.o" | awk 'toupper($2)=="A" {print "--strip-symbol=" $3}' |
            xargs -r sh4-unknown-linux-gnu-objcopy "c/$name.o"
        return
    fi
    flags=$(sed -n 's|^/\* \(asmtree-\)\{0,1\}cflags: \(.*\) \*/$|\2|p' "$root/$src" | head -1)
    cc=$gcc33
    asflags=()
    case $flags in
        -gcc=3.4*) cc=$gcc flags=${flags#-gcc=3.4} ;;
        -gcc=2.95*) cc=$GCC_2_95_3/gcc flags=${flags#-gcc=2.95} ;;
        -gcc=nto2.95*) cc=$GCC_2_95_3_QNX_NTO/gcc flags=${flags#-gcc=nto2.95} ;;
    esac
    case " $flags " in
        *" -nopad "*) asflags=(--no-pad-sections) flags=$(echo " $flags " | sed 's/ -nopad / /') ;;
    esac
    "$cc/xgcc" -B"$cc/" -m4 -ml -fno-leading-underscore -nostdinc -I"$inc" "${qnxdefs[@]}" -fdelayed-branch \
        $flags -S -o "c/$name.s" "$root/$src"
    "${as[@]}" --isa=sh4 "${asflags[@]}" -o "c/$name.o" "c/$name.s"
    redef=$(sh4-unknown-linux-gnu-nm -u "c/$name.o" | awk '{print $2}' |
        awk 'NR==FNR {if ($1=="import") imp[$3]=$2; next} /^(FUN|d)_[0-9a-f]{8}$/ {a=substr($1,length($1)-7); if (a in imp) print "--redefine-sym=" $1 "=" imp[a]}' \
        "$root/layout/SSSProcess.link" -)
    [ -z "$redef" ] || sh4-unknown-linux-gnu-objcopy $redef "c/$name.o"
}
jobs=0
while read -r addr src sections; do
    case $addr in ''|'#'*) continue ;; esac
    echo "c_$addr c/c_$addr.o $addr $sections" >> cplace.txt
    if [ "$jobs" -ge "${BUILD_JOBS:-4}" ]; then
        wait -n
        jobs=$((jobs - 1))
    fi
    compile_unit "$addr" "$src" < /dev/null &
    jobs=$((jobs + 1))
done < "$cobjects"
while [ "$jobs" -gt 0 ]; do
    wait -n
    jobs=$((jobs - 1))
done
if [ -f "$pinned" ]; then
    python3 -I "$root/tools/pinned.py" --link "$root/layout/SSSProcess.link" --pinned "$pinned" --objects cplace.txt \
        --ld "$ld" "$original" SSSProcess
    exit
fi
touch real.txt
python3 -I "$root/tools/cplace.py" --real real.txt "$root/layout/SSSProcess.link" cplace.txt c
awk '{print $1, $2}' cplace.txt > members.txt
awk '{print "c/" $1 ".place"}' cplace.txt | xargs -r awk '
    /^object / {print >> "cobjects.txt"}
    $1=="place" {print $2, $3, $4 >> "placement.txt"}
    $1=="extern" {print $2, $3 >> "extern.txt"}'
order=$(python3 -I "$root/tools/link_order.py" "$root/layout/SSSProcess.link" cobjects.txt members.txt link.txt)
"$root/tools/fwasm.sh" "$original" SSSProcess link.txt "$out"
mkdir -p objs
for f in c/*.o; do
    [ ! -e "$f" ] || ln -sf "$out/$f" objs/
done
if ls c/*.o >/dev/null 2>&1; then
    python3 -I "$root/tools/pss_alias.py" placement.txt extern.txt c/*.o | while read -r o args; do
        sh4-unknown-linux-gnu-objcopy $args "$o"
    done
fi
printf '%s\n' c/*.o | xargs sh4-unknown-linux-gnu-nm --defined-only | awk 'NF==3 {print $3}' | sort -u > defined.txt
printf '%s\n' c/*.o | xargs sh4-unknown-linux-gnu-nm -u | awk 'NF==2 {print $2}' | sort -u > undefined.txt
sort -u extern.txt | awk 'NR==FNR {def[$1]=1; next} FILENAME=="undefined.txt" {und[$1]=1; next} ($1 in und) && !($1 in def)' \
    defined.txt undefined.txt - > need.txt
python3 "$root/tools/linkasm.py" --objects objs --placement placement.txt --need-file need.txt \
    "$image" "$gen" link.txt units
for u in units/unit*.s; do
    "${as[@]}" --isa=sh4 --no-pad-sections -o "${u%.s}.o" "$u"
done

libs=()
for l in libpal_core.so libpal_audio.so libtools.so libparsercreator.so libsac.so libscp_core.so libsvox.so libsse.so \
    libm.so.2 libasound.so.2 libsocket.so.2; do
    l=usr/lib/$l
    python3 "$root/tools/soshdr.py" --sizes-from "$original" "$ifs/mnt/ifs-root/$l" "$(basename "$l")"
    libs+=("$(basename "$l")")
done
python3 "$root/tools/soshdr.py" --sizes-from "$original" "$ifs/proc/boot/libc.so.2" libc.so.2

inputs=()
for x in $order; do
    case $x in
        @LIBS1) inputs+=("${libs[@]:0:6}") ;;
        @LIBS2) inputs+=("${libs[@]:6}" libc.so.2) ;;
        *) inputs+=("$x") ;;
    esac
done
roots=$(sed -n 's/^\(__unit[0-9]*_[a-z]*\):$/-u \1/p' units/unit*.s)
for o in c/*.o; do
    [ ! -e "$o" ] || roots+=" $(sh4-unknown-linux-gnu-nm -g --defined-only "$o" |
        awk 'NR==FNR {if ($1=="export") ex[$2]=1; next} $2=="T" && !($3 in ex) {printf " -u %s", $3}' \
        "$root/layout/SSSProcess.link" -)"
done
"$ld" -EL -m shlelf_nto -dynamic-linker /usr/lib/ldqnx.so.2 -z now --gc-sections $roots -o SSSProcess.elf \
    crt1.o crti.o crtbegin.o "${inputs[@]}" crtend.o crtn.o
python3 "$root/tools/qnx_info.py" --paddr $fw_paddr --size $fw_size --fill-bss --load-paddr \
    --usage-raw "$root/src/SSSProcess/SSSProcess.use" SSSProcess.elf SSSProcess
