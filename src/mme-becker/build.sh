#!/usr/bin/env bash
set -euo pipefail
root=$(cd "$(dirname "$0")/../.." && pwd)
. "$root/tools/fw.sh" "${2:?usage: build.sh <outdir> <firmware>}"
fw_place mnt/ifs-root/sbin/mme-becker
ifs=$root/firmware/${FW_TREE}ifs-root_41
sdk=$("$root/tools/qnxsdk.sh")
out=${1:?usage: build.sh <outdir> <firmware>}
gen=$out/gen
image=$out/image
link=$root/layout/mme-becker.link
bu=$BINUTILS_2_16_1
ld=$BINUTILS_2_15/ld/ld-new
as=("$bu/gas/as-new" -little)
gsm_tgz=$root/.cache/src/libgsm_1.0.10.orig.tar.gz
gsm_url=https://snapshot.debian.org/file/47dd71b946e0705d74b728c85ef1b5d0a10eabed
gsm_sha=677589d49b7fe505d59ea346a3dd5165991ae3e18ebcc5a582d76f3f146e61c7
gsm=$root/.cache/libgsm-1.0.10
zlib_tgz=$root/.cache/src/zlib-1.1.3.tar.gz
zlib_mirror=https://downloads.sourceforge.net/project/libpng/zlib/1.1.3/zlib-1.1.3.tar.gz
zlib_url=https://zlib.net/fossils/zlib-1.1.3.tar.gz
zlib_sha=cae5847bc0e1cf113d3f70d037400da3e47c2e2b7b1c96b0b08447a5fbb906f4
zlib=$root/.cache/zlib-1.1.3
upnp_tgz=$root/.cache/src/libupnp-1.4.1.tar.gz
upnp_url=https://downloads.sourceforge.net/project/pupnp/pupnp/libUPnP%201.4.1/libupnp-1.4.1.tar.gz
upnp_sha=0c549192c00f5a494032a370ff1cc84f66b752cd756a0d7ba707ee4332137a8a
upnp=$root/.cache/libupnp-1.4.1
ltm_tgz=$root/.cache/src/libtommath-0.30.tar.gz
ltm_url=https://github.com/libtom/libtommath/archive/refs/tags/0.30.tar.gz
ltm_sha=1d3efd96ddadcfc0e2c6385fbd08f4dd076c9b96f5eeb194bcef0482961805dc
ltm=$root/.cache/libtommath-0.30

fetch() {
    local tgz=$1 sha=$2 dir=$3
    [ -d "$dir" ] && return
    "$root/tools/fetch_src.sh" "$tgz" "$sha" "${@:4}"
    rm -rf "$dir.tmp"
    mkdir -p "$dir.tmp"
    tar xzf "$tgz" -C "$dir.tmp" --strip-components=1 2>/dev/null
    mv "$dir.tmp" "$dir"
}
gccsrc=$root/.cache/gcc_2_95_branch
mkdir -p "$root/.cache"
if [ "$(readlink "$gccsrc")" != "$GCC_2_95_QNX_SRC" ]; then
    rm -rf "$gccsrc"
    ln -s "$GCC_2_95_QNX_SRC" "$gccsrc"
fi
fetch "$gsm_tgz" "$gsm_sha" "$gsm" "$gsm_url"
fetch "$zlib_tgz" "$zlib_sha" "$zlib" "$zlib_url" "$zlib_mirror"
fetch "$upnp_tgz" "$upnp_sha" "$upnp" "$upnp_url"
fetch "$ltm_tgz" "$ltm_sha" "$ltm" "$ltm_url"

rm -rf "$out"
mkdir -p "$out/units"
cd "$out"
pinned=$root/layout/mme-becker.pinned
cobjects=$root/layout/mme-becker.cobjects
if [ -f "$pinned" ]; then
    cobjects=$pinned
fi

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

qnxdefs=(-D__LANGUAGE_C -D_LANGUAGE_C -D__QNX__ -D__QNXNTO__ -D__unix__ -D__unix -D__ELF__ -D__SH__ -D__SH4__ -D__sh__
         -D__LITTLEENDIAN__)
mkdir -p c objs
: > members.txt
: > cobjects.txt
: > extern.txt
: > placement.txt
: > cplace.txt
awk '$1=="export" {print $2}' "$link" | sort -u > exports.txt
while read -r addr src rest; do
    case $addr in ''|'#'*) continue ;; esac
    name=c_$addr
    [ "$addr" != 00000000 ] || { name=${src##*/}; name=c_new_${name%.*}; }
    sections=
    flags=
    for f in $rest; do
        case $f in
            .*=*) sections+=" $f" ;;
            *) flags+=" $f" ;;
        esac
    done
    src=${src//\$OPENQNX/$OPENQNX} flags=${flags//\$OPENQNX/$OPENQNX}
    src=${src//\$QNX_SLOG/$QNX_SLOG}
    case $src in /*) path=$src ;; *) path=$root/$src ;; esac
    [ -n "$flags" ] || flags=$(sed -n 's|^/\* \(asmtree-\)\{0,1\}cflags: \(.*\) \*/$|\2|p' "$path" | head -1)
    cc=$GCC_2_95_3/gcc
    cflags=()
    asflags=()
    redef=()
    linkonce=
    filepath=
    leaf=
    for f in $flags; do
        case $f in
            -gcc=2.95) cc=$GCC_2_95_3/gcc ;;
            -gcc=nto2.95) cc=$GCC_2_95_3_QNX_NTO/gcc ;;
            -nopad) asflags=(--no-pad-sections) ;;
            -qnx) cflags+=(-nostdinc -I"$QNX_INCLUDE" "${qnxdefs[@]}") ;;
            -include=*) cflags+=(-include "$root/${f#-include=}") ;;
            -redefine-sym=*) redef+=("--redefine-sym=${f#-redefine-sym=}") ;;
            -linkonce=*) linkonce=${f#-linkonce=} ;;
            -filepath=*) filepath=${f#-filepath=} ;;
            -leaf=*) leaf=${f#-leaf=} ;;
            -I/*) cflags+=("$f") ;;
            -I*) cflags+=(-I"$root/${f#-I}") ;;
            *) cflags+=("$f") ;;
        esac
    done
    srcdir=$(dirname "$path")
    in=$path
    if [ -n "$filepath" ]; then
        case $src in *.c) in=c/$name.i ;; *) in=c/$name.ii ;; esac
        "$cc/xgcc" -B"$cc/" -m4 -ml -fno-leading-underscore -I"$srcdir" "${cflags[@]}" -E -o "$in" "$path"
        sed -i "s|\"$srcdir/|\"$filepath/|g" "$in"
    fi
    case $src in
        *.asm) "$cc/xgcc" -B"$cc/" -m4 -ml -I"$srcdir" "${cflags[@]}" -x assembler-with-cpp -E -o "c/$name.s" "$in" ;;
        *) "$cc/xgcc" -B"$cc/" -m4 -ml -fno-leading-underscore -I"$srcdir" "${cflags[@]}" -S -o "c/$name.s" "$in" ;;
    esac
    if [ -n "$leaf" ]; then
        "$cc/xgcc" -B"$cc/" -m4 -ml -fno-leading-underscore -I"$srcdir" "${cflags[@]}" -fcall-used-pr -S -o "c/$name.leaf.s" "$in"
        python3 -I "$root/tools/ccsplice.py" "c/$name.s" "c/$name.leaf.s" "$leaf"
    fi
    case " $flags " in *" -linkonce="*) python3 -I "$root/tools/drop_linkonce.py" "c/$name.s" "$linkonce" ;; esac
    "${as[@]}" --isa=sh4 "${asflags[@]}" -o "c/$name.tmp.o" "c/$name.s"
    sh4-unknown-linux-gnu-nm -g --defined-only "c/$name.tmp.o" | awk '{print $3}' | sort -u |
        comm -23 - exports.txt | sed 's/^/\t.hidden /' >> "c/$name.s"
    rm "c/$name.tmp.o"
    "${as[@]}" --isa=sh4 "${asflags[@]}" -o "c/$name.o" "c/$name.s"
    [ ${#redef[@]} -eq 0 ] || sh4-unknown-linux-gnu-objcopy "${redef[@]}" "c/$name.o"
    echo "$name c/$name.o $addr$sections" >> cplace.txt
done < <(cat "$cobjects" 2>/dev/null || true)
if [ -f "$pinned" ]; then
    python3 -I "$root/tools/pinned.py" --link "$link" --pinned "$pinned" --objects cplace.txt --ld "$ld" \
        "$ifs/mnt/ifs-root/sbin/mme-becker" mme-becker
    exit
fi
python3 -I "$root/tools/cplace.py" "$link" cplace.txt c
while read -r name obj rest; do
    grep '^object ' "c/$name.place" >> cobjects.txt
    awk '$1=="place" {print $2, $3, $4}' "c/$name.place" >> placement.txt
    echo "$name $obj" >> members.txt
    awk '$1=="extern" {print $2, $3}' "c/$name.place" >> extern.txt
    ln -sf "$out/$obj" objs/
done < cplace.txt
order=$(python3 -I "$root/tools/link_order.py" "$link" cobjects.txt members.txt link.txt)
"$root/tools/fwasm.sh" "$ifs/mnt/ifs-root/sbin/mme-becker" mme-becker link.txt "$out"
shopt -s nullglob
if ls c/*.o >/dev/null 2>&1; then
    python3 -I "$root/tools/pss_alias.py" placement.txt extern.txt c/*.o | while read -r o args; do
        sh4-unknown-linux-gnu-objcopy $args "$o"
    done
fi
for o in c/*.o; do sh4-unknown-linux-gnu-nm --defined-only "$o"; done | awk '{print $3}' | sort -u > defined.txt
for o in c/*.o; do sh4-unknown-linux-gnu-nm -u "$o"; done | awk '{print $2}' | sort -u > undefined.txt
sort -u extern.txt | awk 'NR==FNR {def[$1]=1; next} FILENAME=="undefined.txt" {und[$1]=1; next} ($1 in und) && !($1 in def)' \
    defined.txt undefined.txt - > need.txt
python3 "$root/tools/linkasm.py" --objects objs --placement placement.txt --need-file need.txt \
    "$image" "$gen" link.txt units
for u in units/unit*.s units/align.s; do
    "${as[@]}" --isa=sh4 --no-pad-sections -o "${u%.s}.o" "$u"
done

python3 "$root/tools/soshdr.py" --sizes-from "$image" "$ifs/mnt/ifs-root/usr/lib/libm.so.2" libm.so.2
python3 "$root/tools/soshdr.py" --sizes-from "$image" "$ifs/proc/boot/libc.so.2" libc.so.2

inputs=()
for x in $order; do
    case $x in
        @LIBM) inputs+=(libm.so.2) ;;
        *) inputs+=("$x") ;;
    esac
done
"$ld" -EL -m shlelf_nto -dynamic-linker /usr/lib/ldqnx.so.2 -z now -z nocombreloc -E -o mme-becker.elf \
    crti.o crt1.o crtbegin.o "${inputs[@]}" units/align.o libc.so.2 crtend.o crtn.o
python3 "$root/tools/qnx_info.py" --paddr $fw_paddr --size $fw_size --pack --usemsg \
    --usage-raw "$root/src/mme-becker/mme-becker.use" mme-becker.elf mme-becker NAME=mme-becker \
    "DESCRIPTION=MME Becker build" DATE=2009/01/12-11:07:56-EST STATE=stable HOST=ccbuild USER=builder \
    VERSION=12.7.14.2.K TAGID=2039@210807
