#!/usr/bin/env bash
set -euo pipefail
root=$(cd "$(dirname "$0")/../.." && pwd)
. "$root/tools/fw.sh" "${2:?usage: build.sh <outdir> <firmware>}"
layout=$root/layout/MMI3GApplication.$fw_id
if [ -f "$layout.map" ]; then
    out=${1:?usage: build.sh <outdir> <firmware>}
    python3 -I "$root/tools/fwmap.py" apply "$layout.map" "$root" MMI3GApplication hnav "$fw_id" "$out.src"
    exec "$out.src/src/MMI3GApplication/build.sh" "$out" "$2"
fi
fw_place mnt/ifs-root/usr/apps/MMI3GApplication
ifs=$root/firmware/${FW_TREE}ifs-root_41
sdk=$("$root/tools/qnxsdk.sh")
out=${1:?usage: build.sh <outdir> <firmware>}
gen=$out/gen
image=$out/image
link=$layout.link
bu=$BINUTILS_2_16_1
as=("$bu/gas/as-new" -little)
ld=$bu/ld/ld-new
inc=$QNX_INCLUDE

fetch() {
    local name=$1 sha=$2 tarball=$root/.cache/src/$(basename "$3")
    [ ! -d "$root/.cache/$name" ] || return 0
    "$root/tools/fetch_src.sh" "$tarball" "$sha" "${@:3}"
    rm -rf "$root/.cache/$name.tmp"
    mkdir -p "$root/.cache/$name.tmp"
    tar -C "$root/.cache/$name.tmp" -xzf "$tarball"
    mv "$root/.cache/$name.tmp/$name" "$root/.cache/$name"
    rmdir "$root/.cache/$name.tmp"
}
fetch zlib-1.2.3 1795c7d067a43174113fdf03447532f373e1c6c57c08d61d9e4e9be5e244b05e \
    https://zlib.net/fossils/zlib-1.2.3.tar.gz \
    https://downloads.sourceforge.net/project/libpng/zlib/1.2.3/zlib-1.2.3.tar.gz
fetch jpeg-6b 75c3ec241e9996504fe02a9ed4d12f16b74ade713972f3db9e65ce95cd27e35d \
    https://www.ijg.org/files/jpegsrc.v6b.tar.gz
fetch libpng-1.2.5 e28e625d187dbfe51f49b6663ca412cb134da0afbdc332eb4f663855effc846c \
    https://download.sourceforge.net/libpng/libpng-1.2.5.tar.gz
pngsec=$root/.cache/src/libpng-1.2.5-all-patches.txt
"$root/tools/fetch_src.sh" "$pngsec" 124f70df2da63b03718132ee25c07dd09b8d67277983226744213977197bb84d \
    https://downloads.sourceforge.net/project/libpng/OldFiles/libpng-stable/1.2.5and-older-sec-patchs/libpng-1.2.5-all-patches.txt

rm -rf "$out"
mkdir -p "$out/units"
cd "$out"
pinned=$layout.pinned
cobjects=$layout.cobjects
[ ! -f "$pinned" ] || cobjects=$pinned
if [ ! -f "$pinned" ]; then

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
fi

qnxdefs=(-D__LANGUAGE_C -D_LANGUAGE_C -D__QNX__ -D__QNXNTO__ -D__unix__ -D__unix -D__ELF__ -D__SH__ -D__SH4__ -D__sh__
         -D__LITTLEENDIAN__)
mkdir -p c cs objs zlib
if [ ! -f "$pinned" ]; then
zsrc=$out/zlib-1.2.3
jsrc=$out/jpeg-6b
cp -r "$root/.cache/zlib-1.2.3" "$zsrc"
cp -r "$root/.cache/jpeg-6b" "$jsrc"
patch -s -d "$zsrc" -p1 < "$root/src/MMI3GApplication/zlib-1.2.3.patch"
patch -s -d "$jsrc" -p1 < "$root/src/MMI3GApplication/jpeg-6b.patch"
zlib=(inflate inffast deflate crc32 adler32 zutil trees inftrees)
for name in "${zlib[@]}"; do
    "$GCC_3_4_4/gcc/xgcc" -B"$GCC_3_4_4/gcc/" -m4 -ml -fno-leading-underscore -nostdinc -I"$inc" "${qnxdefs[@]}" \
        -I"$zsrc" -Os -fdelayed-branch -fno-crossjumping -fno-strict-aliasing \
        -fno-rerun-cse-after-loop -ffunction-sections -fdata-sections -S -o "zlib/$name.s" "$zsrc/$name.c"
    "${as[@]}" --isa=sh4 -o "zlib/$name.o" "zlib/$name.s"
    ln -sf "$out/zlib/$name.o" objs/
done
{ printf 'zlib'; printf ' zlib/%s.o' "${zlib[@]}"; echo; } > members.txt
mkdir -p jpeg
cp "$jsrc/jconfig.doc" jpeg/jconfig.h
jpeg1=(jdapimin jdapistd jdinput jdmarker jdmaster jdmerge jdphuff jdpostct jdsample jerror jmemmgr)
jpeg2=(jmemnobs jquant1 jquant2)
jpeg3=(jutils)
jpeg4=(jcomapi jdcoefct jdcolor jddctmgr jdhuff jdmainct jidctflt jidctfst jidctint jidctred)
jpegsyms=$(awk '{printf " -D%s=FUN_%s", $1, $2}' "$layout.jpegsyms")
for name in "${jpeg1[@]}" "${jpeg2[@]}" "${jpeg3[@]}" "${jpeg4[@]}"; do
    "$GCC_3_4_4/gcc/xgcc" -B"$GCC_3_4_4/gcc/" -m4a -ml -fno-leading-underscore -nostdinc -I"$inc" "${qnxdefs[@]}" \
        -I"$out/jpeg" -I"$jsrc" -Os -fno-regmove -fno-omit-frame-pointer -fno-delayed-branch \
        -fno-strict-aliasing -ffunction-sections -fdata-sections $jpegsyms -S -o "jpeg/$name.s" "$jsrc/$name.c"
    "${as[@]}" --isa=sh4 -o "jpeg/$name.o" "jpeg/$name.s"
    ln -sf "$out/jpeg/$name.o" objs/
done
for g in 1 2 3 4; do
    eval "names=(\"\${jpeg$g[@]}\")"
    { printf 'jpeg%s' "$g"; printf ' jpeg/%s.o' "${names[@]}"; echo; } >> members.txt
done
pngz1=(crc32)
pngz2=(inflate inftrees)
pngz3=(adler32 inffast)
pngz4=(deflate)
pngz5=(trees)
mkdir -p pngz
for name in "${pngz1[@]}" "${pngz2[@]}" "${pngz3[@]}" "${pngz4[@]}" "${pngz5[@]}"; do
    "$GCC_3_4_4/gcc/xgcc" -B"$GCC_3_4_4/gcc/" -m4a -ml -fno-leading-underscore -nostdinc -I"$inc" "${qnxdefs[@]}" \
        -I"$zsrc" -DNOBYFOUR -Os -fno-regmove -fno-omit-frame-pointer -fno-delayed-branch -fno-strict-aliasing \
        -ffunction-sections -fdata-sections $jpegsyms -S -o "pngz/pngz_$name.s" "$zsrc/$name.c"
    python3 -I "$root/tools/mergestr.py" "pngz/pngz_$name.s"
    "${as[@]}" --isa=sh4 -o "pngz/pngz_$name.o" "pngz/pngz_$name.s"
    ln -sf "$out/pngz/pngz_$name.o" objs/
done
pngz=$(sh4-unknown-linux-gnu-nm -g --defined-only pngz/*.o | awk 'NF==3 {print $3}' | sort -u |
    awk '{printf " --redefine-sym=%s=pngz_%s", $1, $1}')
for o in pngz/*.o; do
    sh4-unknown-linux-gnu-objcopy $pngz --redefine-sym=zcalloc=FUN_08c3704c --redefine-sym=zcfree=FUN_08c370a8 \
        --redefine-sym=z_errmsg=d_097a6010 "$o"
done
for g in 1 2 3 4 5; do
    eval "names=(\"\${pngz$g[@]}\")"
    { printf 'pngz%s' "$g"; printf ' pngz/pngz_%s.o' "${names[@]}"; echo; } >> members.txt
done
psrc=$out/libpng-1.2.5
cp -r "$root/.cache/libpng-1.2.5" "$psrc"
patch -s -d "$psrc" -p1 < "$pngsec"
patch -s -d "$psrc" -p1 < "$root/src/MMI3GApplication/libpng-1.2.5.patch"
pngdefs=(-DPNG_SETJMP_NOT_SUPPORTED -DPNG_NO_STDIO -DPNG_NO_FLOATING_POINT_SUPPORTED -DPNG_NO_ASSEMBLER_CODE
         -DPNG_NO_WRITE_WEIGHTED_FILTER -DPNG_NO_WRITE_ANCILLARY_CHUNKS -DPNG_NO_WRITE_TRANSFORMS)
for f in USER_TRANSFORM hIST TEXT gAMA cHRM sRGB pHYs oFFs pCAL tIME sBIT SHIFT; do
    pngdefs+=(-DPNG_NO_READ_$f -DPNG_NO_WRITE_$f)
done
for f in GAMMA BACKGROUND DITHER RGB_TO_GRAY INVERT PACKSWAP SWAP STRIP_ALPHA OPT_PLTE; do
    pngdefs+=(-DPNG_NO_READ_$f)
done
png1=(png pngerror pngget pngmem pngpread pngread pngrio pngrtran pngrutil pngset pngtrans)
png2=(pngwio pngwrite pngwtran pngwutil)
mkdir -p png
for name in "${png1[@]}" "${png2[@]}"; do
    "$GCC_3_4_4_SJLJ/gcc/xgcc" -B"$GCC_3_4_4_SJLJ/gcc/" -m4a -ml -fno-leading-underscore -nostdinc -I"$inc" "${qnxdefs[@]}" \
        -I"$psrc" -I"$zsrc" "${pngdefs[@]}" '-DNULL=((void*)0)' -Os -fexceptions -fno-regmove -fno-omit-frame-pointer \
        -fno-delayed-branch -fno-strict-aliasing -ffunction-sections -fdata-sections $jpegsyms -S \
        -o "png/$name.s" "$psrc/$name.c"
    python3 -I "$root/tools/mergestr.py" "png/$name.s"
    case $name in
        png) python3 -I "$root/tools/extstr.py" "png/$name.s" 1.2.5 d_09779134 ;;
        pngread|pngwutil) python3 -I "$root/tools/extstr.py" "png/$name.s" 1.2.3 d_0977e46c ;;
    esac
    "${as[@]}" --isa=sh4 -o "png/$name.o" "png/$name.s"
    sh4-unknown-linux-gnu-objcopy $pngz "png/$name.o"
    ln -sf "$out/png/$name.o" objs/
done
for g in 1 2; do
    eval "names=(\"\${png$g[@]}\")"
    { printf 'png%s' "$g"; printf ' png/%s.o' "${names[@]}"; echo; } >> members.txt
done
fi
cp "$layout.placement" placement.txt
: > cobjects.txt
{ cat "$layout.extern"; awk '{print "FUN_" $2, $2}' "$layout.jpegsyms"; } > extern.txt
: > cplace.txt
: > splits.txt
awk '$1=="export" {print $2}' "$link" | sort -u > exports.txt
versions=(-DIFS_ROOT_VERSION="$(sed -n 's/^ifs-root=//p' "$root/$FW_VERSION")"
          -DEFS_SYSTEM_VERSION="$(sed -n 's/^efs-system=//p' "$root/$FW_VERSION")")
compile_source() {
    local dir=cs/$1 addr=$2 src=$3 rest=$4 path name sections= flags= redef sets cc cflags asflags base imp f
    mkdir -p "$dir"
    src=${src//\$GCC_3_4_4_SRC/$GCC_3_4_4_SRC}
    src=${src//\$OPENQNX/$OPENQNX}
    case $src in /*) path=$src ;; *) path=$root/$src ;; esac
    name=c_$addr
    [ "$addr" != 00000000 ] || { name=${src##*/}; name=c_new_${name%.*}; }
    for f in $rest; do
        case $f in
            .*=*) sections+=" $f" ;;
            *) flags+=" $f" ;;
        esac
    done
    [ -n "$flags" ] || flags=$(sed -n 's|^/\* \(asmtree-\)\{0,1\}cflags: \(.*\) \*/$|\2|p' "$path" | head -1)
    redef=$(sed -n 's|^/\* asmtree-syms: \(.*\) \*/$|\1|p' "$path" | tr ' ' '\n' |
        awk -F= '$1 !~ /^(FUN|d|s)_[0-9a-f]{8}$/ && $2 != "" {a=sprintf("%08x", strtonum($2)); t=(strtonum($2) < 0x093caf60 ? "FUN" : "d") "_" a; if (!(t in seen)) printf " --redefine-sym=%s=%s", $1, t; seen[t]=1}')
    sets=$(sed -n 's|^/\* asmtree-syms: \(.*\) \*/$|\1|p' "$path" | tr ' ' '\n' |
        awk -F= '$1 !~ /^(FUN|d|s)_[0-9a-f]{8}$/ && $2 != "" {a=sprintf("%08x", strtonum($2)); t=(strtonum($2) < 0x093caf60 ? "FUN" : "d") "_" a; if (t in first) printf "\t.set %s, %s\n", $1, first[t]; else first[t]=$1}')
    cc=$GCC_3_4_4/gcc
    cflags=()
    asflags=()
    for f in $flags; do
        case $f in
            -gcc=2.95) cc=$GCC_2_95_3/gcc ;;
            -gcc=nto2.95) cc=$GCC_2_95_3_QNX_NTO/gcc ;;
            -gcc=3.3) cc=$GCC_3_3_5/gcc ;;
            -gcc=3.4) cc=$GCC_3_4_4/gcc ;;
            -nopad) asflags=(--no-pad-sections) ;;
            -qnx) cflags+=(-nostdinc -I"$QNX_INCLUDE" "${qnxdefs[@]}") ;;
            -libgcc) cflags+=(-nostdinc -I"$root/src/ndr/libgcc" -I"$GCC_3_4_4_SRC/gcc" -I"$GCC_3_4_4_SRC/gcc/config"
                              -I"$GCC_3_4_4_SRC/include" -isystem "$GCC_3_4_4/gcc/ginclude" -I"$QNX_INCLUDE" "${qnxdefs[@]}"
                              -DIN_GCC -DIN_LIBGCC2 -D__GCC_FLOAT_NOT_NEEDED -Dinhibit_libc -w) ;;
            -include=*) cflags+=(-include "$root/${f#-include=}") ;;
            -redefine-sym=*) redef+=" --redefine-sym=${f#-redefine-sym=}" ;;
            -I/*) cflags+=("$f") ;;
            -I*) cflags+=(-I"$root/${f#-I}") ;;
            *) cflags+=("$f") ;;
        esac
    done
    if [ "$addr" = split ]; then
        base=$(basename "$src")
        "$cc/xgcc" -B"$cc/" -m4 -ml -fno-leading-underscore -I"$(dirname "$path")" "${versions[@]}" "${cflags[@]}" \
            -ffunction-sections -S -o "$dir/${base%.*}.s" "$path"
        sed -n 's|^/\* asmtree-syms: \(.*\) \*/$|\1|p' "$path" | tr ' ' '\n' | tr '=' ' ' |
            awk 'NF == 2 {printf "%s %08x\n", $1, strtonum($2)}' > "$dir/${base%.*}.syms"
        python3 -I "$root/tools/splitfuncs.py" "$dir/${base%.*}.s" "$dir" exports.txt "$link" "$dir/${base%.*}.syms" > "$dir/splits.txt"
        return
    fi
    "$cc/xgcc" -B"$cc/" -m4 -ml -fno-leading-underscore -I"$(dirname "$path")" "${versions[@]}" "${cflags[@]}" \
        -S -o "c/$name.s" "$path"
    [ -z "$sets" ] || printf '%s\n' "$sets" >> "c/$name.s"
    "${as[@]}" --isa=sh4 "${asflags[@]}" -o "c/$name.o" "c/$name.s"
    [ -z "$redef" ] || sh4-unknown-linux-gnu-objcopy $redef "c/$name.o"
    sh4-unknown-linux-gnu-nm -g --defined-only "c/$name.o" | awk '{print $3}' | sort -u |
        comm -23 - exports.txt | sed 's/^/\t.hidden /' >> "c/$name.s"
    "${as[@]}" --isa=sh4 "${asflags[@]}" -o "c/$name.o" "c/$name.s"
    [ -z "$redef" ] || sh4-unknown-linux-gnu-objcopy $redef "c/$name.o"
    imp=$(sh4-unknown-linux-gnu-nm -u "c/$name.o" | awk '{print $2}' |
        awk 'NR==FNR {if ($1=="import" || $1=="export") imp[$3]=$2; next} /^(FUN|d)_[0-9a-f]{8}$/ {a=substr($1,length($1)-7); if (a in imp) print "--redefine-sym=" $1 "=" imp[a]}' \
        "$link" -)
    [ -z "$imp" ] || sh4-unknown-linux-gnu-objcopy $imp "c/$name.o"
    echo "$name c/$name.o $addr$sections" > "$dir/cplace.txt"
}
jobs=0
index=100000
while read -r addr src rest; do
    case $addr in ''|'#'*) continue ;; esac
    if [ "$jobs" -ge "${BUILD_JOBS:-$((($(nproc) + 1) / 2))}" ]; then
        wait -n
        jobs=$((jobs - 1))
    fi
    index=$((index + 1))
    compile_source "$index" "$addr" "$src" "$rest" < /dev/null &
    jobs=$((jobs + 1))
done < "$cobjects"
while [ "$jobs" -gt 0 ]; do
    wait -n
    jobs=$((jobs - 1))
done
find cs -name cplace.txt | sort | xargs -r cat > cplace.txt
find cs -name splits.txt | sort | xargs -r cat > splits.all
awk 'NR==FNR {last[$1]=$2; next} {$2=last[$1]; print}' splits.all splits.all > splits.txt
if [ -f "$pinned" ]; then
    python3 -I "$root/tools/pinned.py" --link "$link" --pinned "$pinned" --objects cplace.txt --ld "$ld" \
        "$ifs/mnt/ifs-root/usr/apps/MMI3GApplication" MMI3GApplication
    exit
fi
asmlist=$layout.asm
if [ -f "$asmlist" ]; then
    awk 'NR==FNR {asm[$1]; next} !($3 in asm)' "$asmlist" splits.txt > splits.c
    mv splits.c splits.txt
fi
awk '{print substr($2, 1, length($2) - 2) ".s"}' splits.txt | xargs -r -P "$(nproc)" -n 200 sh -c \
    'for s; do "$0" -little --isa=sh4 -o "${s%.s}.o" "$s" || exit 255; done' "$bu/gas/as-new"
cat splits.txt >> cplace.txt
sh4-unknown-linux-gnu-nm -g --defined-only zlib/*.o pngz/*.o | awk 'NF==3 {print $3}' | sort -u > real.txt
python3 -I "$root/tools/cplace.py" --real real.txt "$link" cplace.txt c
awk '{print "c/" $1 ".place"}' cplace.txt | xargs -r cat > places.txt
grep '^object ' places.txt >> cobjects.txt || true
awk '$1=="place" {print $2, $3, $4}' places.txt >> placement.txt
awk '{print $1, $2}' cplace.txt >> members.txt
awk '$1=="extern" {print $2, $3}' places.txt >> extern.txt
awk -v out="$out" '{print out "/" $2}' cplace.txt | xargs -r ln -sf -t objs
order=$(python3 -I "$root/tools/link_order.py" "$link" cobjects.txt members.txt link.txt)
"$root/tools/fwasm.sh" "$ifs/mnt/ifs-root/usr/apps/MMI3GApplication" MMI3GApplication.$fw_id link.txt "$out"
shopt -s nullglob
python3 -I "$root/tools/pss_alias.py" placement.txt extern.txt c/*.o | while read -r o args; do
    sh4-unknown-linux-gnu-objcopy $args "$o"
done
{ printf '%s\n' c/*.o zlib/*.o jpeg/*.o pngz/*.o png/*.o; awk '{print $2}' splits.txt; } | xargs sh4-unknown-linux-gnu-nm --defined-only |
    awk 'NF==3 {print $3}' | sort -u > defined.txt &
defined=$!
{ printf '%s\n' c/*.o zlib/*.o jpeg/*.o pngz/*.o png/*.o; awk '{print $2}' splits.txt; } | xargs sh4-unknown-linux-gnu-nm -u |
    awk 'NF==2 {print $2}' | sort -u > undefined.txt &
undefined=$!
wait "$defined"
wait "$undefined"
sort -u extern.txt | awk 'NR==FNR {def[$1]=1; next} FILENAME=="undefined.txt" {und[$1]=1; next} ($1 in und) && !($1 in def)' \
    defined.txt undefined.txt - > need.txt
python3 "$root/tools/linkasm.py" --align-units --objects objs --placement placement.txt --need-file need.txt \
    "$image" "$gen" link.txt units
printf '%s\n' units/unit*.s | xargs -P "$(nproc)" -n 50 sh -c \
    'for u; do "$0" -little --isa=sh4 --no-pad-sections -o "${u%.s}.o" "$u" || exit 255; done' "$bu/gas/as-new"

nvidia=(usr/lib/libned.so.6 usr/lib/libEGL.so.6) gles=usr/lib/libGLES_CM.so.6
[ -e "$ifs/mnt/ifs-root/$gles" ] || nvidia=() gles=usr/lib/libGLES_CM.so.1
libs1=("${nvidia[@]}" usr/lib/libpal_core.so usr/lib/libparsercreator.so usr/lib/libsac.so
       usr/lib/libpdiparser.so usr/lib/libthirdparty_qdb_icu_3_5.so)
libs2=(usr/lib/libsqlite3.so.1 usr/lib/libm.so.2 usr/lib/libasound.so.2 "$gles" usr/lib/libgf.so.1
       lib/libusbdi.so.2 lib/libFF-T2K.so.2 lib/libFF-T2K-cache.so.2 lib/libFF-T2K-fm.so.1)
libs3=(usr/lib/libthirdparty_icu_3_5.so)
libs4=(usr/lib/libsocket.so.2 lib/libecpp-ne.so.4 ../../proc/boot/libc.so.2)
for l in "${libs1[@]}" "${libs2[@]}" "${libs3[@]}" "${libs4[@]}"; do
    python3 "$root/tools/soshdr.py" --sizes-from "$image" "$ifs/mnt/ifs-root/$l" "$(basename "$l")"
done
names() { for l in "$@"; do basename "$l"; done; }
inputs=()
for x in $order; do
    case $x in
        @LIBS1A) inputs+=($(names "${libs1[@]}")) ;;
        @LIBS1B) inputs+=($(names "${libs2[@]}")) ;;
        @ICU) inputs+=($(names "${libs3[@]}")) ;;
        @LIBS2) inputs+=($(names "${libs4[@]}")) ;;
        *) inputs+=("$x") ;;
    esac
done
{
    printf 'EXTERN('
    printf '%s\n' units/unit*.s | xargs sed -n 's/^\(__unit[0-9]*_[a-z]*\):$/\1/p'
    for o in c/*.o; do
        sh4-unknown-linux-gnu-nm -g --defined-only "$o" | awk '$2 ~ /^[TW]$/ {print $3}'
    done
    awk '{print "FUN_" $3}' splits.txt
    echo ')'
    printf 'INPUT('
    printf '%s\n' crt1.o crti.o crtbegin.o "${inputs[@]}" crtend.o crtn.o
    echo ')'
} > inputs.ld
"$ld" -EL -m shlelf_nto -dynamic-linker /usr/lib/ldqnx.so.2 -z now --gc-sections -o MMI3GApplication.elf inputs.ld
python3 "$root/tools/mkifs_strip.py" --paddr $fw_paddr --size $fw_size --fill-bss MMI3GApplication.elf MMI3GApplication
