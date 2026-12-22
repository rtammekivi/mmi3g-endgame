#!/usr/bin/env bash
set -euo pipefail
root=$(cd "$(dirname "$0")/../.." && pwd)
. "$root/tools/fw.sh" "${2:?usage: build.sh <outdir> <firmware>}"
fw_place mnt/ifs-root/usr/bin/PSSBSSProcess
ifs=$root/firmware/${FW_TREE}ifs-root_41
original=$ifs/mnt/ifs-root/usr/bin/PSSBSSProcess
sdk=$("$root/tools/qnxsdk.sh")
out=${1:?usage: build.sh <outdir> <firmware>}
gen=$out/gen
image=$out/image
bu=$BINUTILS_2_16_1
gcc=$GCC_3_4_4/gcc
gcc33=$GCC_3_3_5/gcc
inc=$QNX_INCLUDE
sqlite_tgz=$root/.cache/src/sqlite-version-3.3.7.tar.gz
sqlite_url=https://github.com/sqlite/sqlite/archive/refs/tags/version-3.3.7.tar.gz
sqlite_sha=139cf98560b85c69810e468c72332c2e62f0f0add4dbca56885a80ac07606a6e
sqlite=$root/.cache/sqlite-version-3.3.7
as=("$bu/gas/as-new" -little)
ld=$bu/ld/ld-new

if [ ! -d "$sqlite" ]; then
    mkdir -p "$root/.cache/src"
    [ -f "$sqlite_tgz" ] || curl -sSfL -o "$sqlite_tgz" "$sqlite_url"
    echo "$sqlite_sha  $sqlite_tgz" | sha256sum -c --quiet
    t=$sqlite.tmp
    rm -rf "$t"
    mkdir -p "$t/top"
    tar xzf "$sqlite_tgz" -C "$t/top" --strip-components=1
    cp "$t"/top/src/*.[ch] "$root"/src/PSSBSSProcess/sqlite/opcodes.[ch] "$t/top/tool/lempar.c" "$t/top/src/parse.y" "$t"
    (
        cd "$t"
        cc -std=gnu89 -w -o lemon top/tool/lemon.c
        ./lemon parse.y > /dev/null
        mv parse.h parse.h.temp
        awk -f top/addopcodes.awk parse.h.temp > parse.h
        cc -std=gnu89 -w -o mkkeywordhash top/tool/mkkeywordhash.c
        ./mkkeywordhash > keywordhash.h
        v=$(cat top/VERSION)
        n=$(echo "$v" | sed 's/[^0-9]/ /g' | awk '{printf "%d%03d%03d",$1,$2,$3}')
        sed -e "s/--VERS--/$v/" -e "s/--VERSION-NUMBER--/$n/" top/src/sqlite.h.in > sqlite3.h
        rm -rf top lemon mkkeywordhash lempar.c parse.y parse.h.temp parse.out
    )
    mv "$t" "$sqlite"
fi

rm -rf "$out"
mkdir -p "$out/sqlite" "$out/units" "$out/c"
cd "$out"
pinned=$root/layout/PSSBSSProcess.pinned
cobjects=$root/layout/PSSBSSProcess.cobjects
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

sqlite1=(legacy main os_unix prepare printf random table tokenize trigger update utf util vdbeapi vdbeaux vdbefifo vdbemem
         vtab where)
sqlite2=(analyze attach auth btree build callback delete expr func hash insert loadext opcodes os pager parse pragma select
         vacuum vdbe alter date)
qnxdefs=(-D__LANGUAGE_C -D_LANGUAGE_C -D__QNX__ -D__QNXNTO__ -D__unix__ -D__unix -D__ELF__ -D__SH__ -D__SH4__ -D__sh__
         -D__LITTLEENDIAN__)
[ ! -f "$pinned" ] || sqlite1=() sqlite2=()
for name in "${sqlite1[@]}" "${sqlite2[@]}"; do
    "$gcc/xgcc" -B"$gcc/" -m4 -ml -fno-leading-underscore -nostdinc -I"$inc" "${qnxdefs[@]}" -I"$sqlite" \
        -Os -fno-gcse -ffunction-sections -fdata-sections -fdelayed-branch -DSQLITE_DISABLE_LFS -DTEMP_STORE=3 \
        -S -o "sqlite/$name.s" "$sqlite/$name.c"
    "${as[@]}" --isa=sh4 --no-pad-data-sections -o "sqlite/$name.o" "sqlite/$name.s"
done

: > members.txt
{ printf 'sqlite1'; printf ' sqlite/%s.o' "${sqlite1[@]}"; echo; } >> members.txt
{ printf 'sqlite2'; printf ' sqlite/%s.o' "${sqlite2[@]}"; echo; } >> members.txt
cp "$root/layout/PSSBSSProcess.placement" placement.txt
: > cobjects.txt
: > extern.txt
: > cplace.txt
while read -r addr src sections; do
    case $addr in ''|'#'*) continue ;; esac
    name=c_$addr
    [ "$addr" != 00000000 ] || { name=${src##*/}; name=c_new_${name%.*}; }
    if [ "${src##*.}" = s ]; then
        flags=$(sed -n 's|^/\* asflags: \(.*\) \*/$|\1|p' "$root/$src" | head -1)
        "${as[@]}" -I "$sdk" $flags -o "c/$name.o" "$root/$src"
        sh4-unknown-linux-gnu-nm "c/$name.o" | awk 'toupper($2)=="A" {print "--strip-symbol=" $3}' |
            xargs -r sh4-unknown-linux-gnu-objcopy "c/$name.o"
        echo "$name c/$name.o $addr $sections" >> cplace.txt
        continue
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
        "$root/layout/PSSBSSProcess.link" -)
    [ -z "$redef" ] || sh4-unknown-linux-gnu-objcopy $redef "c/$name.o"
    echo "$name c/$name.o $addr $sections" >> cplace.txt
done < "$cobjects"
if [ -f "$pinned" ]; then
    python3 -I "$root/tools/pinned.py" --link "$root/layout/PSSBSSProcess.link" --pinned "$pinned" --objects cplace.txt \
        --ld "$ld" "$original" PSSBSSProcess
    exit
fi
for o in sqlite/*.o; do sh4-unknown-linux-gnu-nm -g --defined-only "$o"; done | awk '{print $3}' | sort -u > real.txt
python3 -I "$root/tools/cplace.py" --real real.txt "$root/layout/PSSBSSProcess.link" cplace.txt c
while read -r name obj rest; do
    grep '^object ' "c/$name.place" >> cobjects.txt
    awk '$1=="place" {print $2, $3, $4}' "c/$name.place" >> placement.txt
    echo "$name $obj" >> members.txt
    awk '$1=="extern" {print $2, $3}' "c/$name.place" >> extern.txt
done < cplace.txt
order=$(python3 -I "$root/tools/pss_order.py" "$root/layout/PSSBSSProcess.link" cobjects.txt members.txt link.txt)
"$root/tools/fwasm.sh" "$original" PSSBSSProcess link.txt "$out"
mkdir -p objs
for f in sqlite/*.o c/*.o; do
    [ -e "$f" ] && ln -sf "$out/$f" objs/
done
if ls c/*.o >/dev/null 2>&1; then
    python3 -I "$root/tools/pss_alias.py" placement.txt extern.txt c/*.o | while read -r o args; do
        sh4-unknown-linux-gnu-objcopy $args "$o"
    done
fi
for o in c/*.o; do [ -e "$o" ] && sh4-unknown-linux-gnu-nm --defined-only "$o"; done | awk '{print $3}' | sort -u > defined.txt
for o in c/*.o; do [ -e "$o" ] && sh4-unknown-linux-gnu-nm -u "$o"; done | awk '{print $2}' | sort -u > undefined.txt
sort -u extern.txt | awk 'NR==FNR {def[$1]=1; next} FILENAME=="undefined.txt" {und[$1]=1; next} ($1 in und) && !($1 in def)' \
    defined.txt undefined.txt - > need.txt
python3 "$root/tools/linkasm.py" --objects objs --placement placement.txt --need-file need.txt \
    "$image" "$gen" link.txt units
for u in units/unit*.s; do
    "${as[@]}" --no-pad-sections -o "${u%.s}.o" "$u"
done

libs=()
for l in usr/lib/libpal_core.so usr/lib/libpal_audio.so usr/lib/libpal_bt.so usr/lib/libpal_nad_ctrl.so \
    usr/lib/libparsercreator.so usr/lib/libtools.so usr/lib/libscp_core.so usr/lib/libm.so.2 usr/lib/libasound.so.2 \
    usr/lib/libsocket.so.2; do
    python3 "$root/tools/soshdr.py" --sizes-from "$original" "$ifs/mnt/ifs-root/$l" "$(basename "$l")"
    libs+=("$(basename "$l")")
done
python3 "$root/tools/soshdr.py" --sizes-from "$original" "$ifs/proc/boot/libc.so.2" libc.so.2

inputs=()
for x in $order; do
    case $x in
        @LIBS) inputs+=("${libs[@]}") ;;
        @LIBC) inputs+=(libc.so.2) ;;
        *) inputs+=("$x") ;;
    esac
done
roots=$(sed -n 's/^\(__unit[0-9]*_[a-z]*\):$/-u \1/p' units/unit*.s)
for o in c/*.o; do
    [ -e "$o" ] && roots+=" $(sh4-unknown-linux-gnu-nm -g --defined-only "$o" |
        awk 'NR==FNR {if ($1=="export") ex[$2]=1; next} $2=="T" && !($3 in ex) {printf " -u %s", $3}' \
        "$root/layout/PSSBSSProcess.link" -)"
done
"$ld" -EL -m shlelf_nto -dynamic-linker /usr/lib/ldqnx.so.2 -z now --gc-sections $roots -o PSSBSSProcess.elf \
    crt1.o crti.o crtbegin.o "${inputs[@]}" crtend.o crtn.o
python3 "$root/tools/qnx_info.py" --paddr $fw_paddr --size $fw_size --fill-bss --load-paddr \
    --usage-raw "$root/src/PSSBSSProcess/PSSBSSProcess.use" PSSBSSProcess.elf PSSBSSProcess
