#!/usr/bin/env bash
set -euo pipefail
root=$(cd "$(dirname "$0")/../.." && pwd)
. "$root/tools/fw.sh" "${2:?usage: build.sh <outdir> <firmware>}"
fw_place mnt/ifs-root/sbin/io-media-nvidia
ifs=$root/firmware/${FW_TREE}ifs-root_41
sdk=$("$root/tools/qnxsdk.sh")
out=${1:?usage: build.sh <outdir> <firmware>}
gen=$out/gen
image=$out/image
link=$root/layout/io-media-nvidia.link
bu=$BINUTILS_2_16_1
ld=$BINUTILS_2_15/ld/ld-new
as=("$bu/gas/as-new" -little)

rm -rf "$out"
mkdir -p "$out/units"
cd "$out"
pinned=$root/layout/io-media-nvidia.pinned
cobjects=$root/layout/io-media-nvidia.cobjects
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
sdk_obj crtn - note "${pic[@]}" "${variant[@]}" --defsym SHARED=1
cp "$GCC_3_3_QNX/gcc/crtbegin.o" "$GCC_3_3_QNX/gcc/crtend.o" .

qnxdefs=(-D__LANGUAGE_C -D_LANGUAGE_C -D__QNX__ -D__QNXNTO__ -D__unix__ -D__unix -D__ELF__ -D__SH__ -D__SH4__ -D__sh__
         -D__LITTLEENDIAN__)
mkdir -p c objs
awk '$1=="export" {print $2}' "$link" | sort -u > exports.txt
compile() {
    local addr=$1 src=$2 rest=$3
    local name=c_$addr sections flags path cc cflags asflags linkonce lsda f
    sections=
    flags=
    for f in $rest; do
        case $f in
            .*=*) sections+=" $f" ;;
            *) flags+=" $f" ;;
        esac
    done
    src=${src//\$GCC_3_3_QNX_SRC/$GCC_3_3_QNX_SRC}
    src=${src//\$QNX_SLOG/$QNX_SLOG}
    case $src in /*) path=$src ;; *) path=$root/$src ;; esac
    [ "$addr" != 00000000 ] || { name=${path##*/}; name=c_new_${name%.*}; }
    [ -n "$flags" ] || flags=$(sed -n 's|^/\* \(asmtree-\)\{0,1\}cflags: \(.*\) \*/$|\2|p' "$path" | head -1)
    cc=$GCC_3_3_5/gcc
    cflags=(-O2 -fno-delayed-branch)
    asflags=()
    linkonce=
    lsda=
    for f in $flags; do
        case $f in
            -gcc=2.95) cc=$GCC_2_95_3/gcc ;;
            -gcc=3.4) cc=$GCC_3_4_4/gcc ;;
            -gcc=q3.3) cc=$GCC_3_3_QNX/gcc ;;
            -nopad) asflags=(--no-pad-sections) ;;
            -linkonce=*) linkonce=${f#-linkonce=} ;;
            -lsda=*) lsda=${f#-lsda=} ;;
            -qnx) cflags+=(-nostdinc -I"$QNX_INCLUDE" "${qnxdefs[@]}") ;;
            -libgcc) cflags+=(-nostdinc -I"$root/src/io-media-nvidia/libgcc" -I"$GCC_3_3_QNX_SRC/gcc"
                              -I"$GCC_3_3_QNX_SRC/gcc/config" -I"$GCC_3_3_QNX_SRC/include"
                              -isystem "$GCC_3_3_QNX/gcc/include" -I"$QNX_INCLUDE" "${qnxdefs[@]}" -DIN_GCC
                              -DIN_LIBGCC2 -D__GCC_FLOAT_NOT_NEEDED -Dinhibit_libc -fexceptions -w) ;;
            -include=*) cflags+=(-include "$root/${f#-include=}") ;;
            -I/*) cflags+=("$f") ;;
            -I*) cflags+=(-I"$root/${f#-I}") ;;
            *) cflags+=("$f") ;;
        esac
    done
    case $path in
        *.asm) "$cc/xgcc" -B"$cc/" -m4 -ml -fno-leading-underscore -I"$(dirname "$path")" "${cflags[@]}" \
                   -E -x assembler-with-cpp -o "c/$name.s" "$path" ;;
        *) "$cc/xgcc" -B"$cc/" -m4 -ml -fno-leading-underscore -I"$(dirname "$path")" "${cflags[@]}" \
               -S -o "c/$name.s" "$path" ;;
    esac
    case " $flags " in *" -linkonce="*) python3 -I "$root/tools/drop_linkonce.py" "c/$name.s" "$linkonce" ;; esac
    [ -z "$lsda" ] || python3 -I "$root/tools/bind_lsda.py" "c/$name.s" "$lsda"
    if [ ${#asflags[@]} -gt 0 ] && [ "$cc" = "$GCC_3_3_QNX/gcc" ]; then
        { grep -o '\.gnu\.linkonce\.t\.[A-Za-z0-9_.$]*' "c/$name.s" | sort -u || true; } |
            sed 's/^/\t.section\t/; s/$/\n\t.p2align 5/' >> "c/$name.s"
    fi
    "${as[@]}" --isa=sh4 "${asflags[@]}" -o "c/$name.tmp.o" "c/$name.s"
    sh4-unknown-linux-gnu-nm -g --defined-only "c/$name.tmp.o" | awk '{print $3}' | sort -u |
        comm -23 - exports.txt | sed 's/^/\t.hidden /' >> "c/$name.s"
    rm "c/$name.tmp.o"
    "${as[@]}" --isa=sh4 "${asflags[@]}" -o "c/$name.o" "c/$name.s"
    echo "$name c/$name.o $addr$sections" > "c/$name.cplace"
}
jobs=0
names=()
while read -r addr src rest; do
    case $addr in ''|'#'*) continue ;; esac
    if [ "$jobs" -ge "${BUILD_JOBS:-4}" ]; then
        wait -n
        jobs=$((jobs - 1))
    fi
    name=c_$addr
    [ "$addr" != 00000000 ] || { name=${src##*/}; name=c_new_${name%.*}; }
    names+=("c/$name.cplace")
    compile "$addr" "$src" "$rest" < /dev/null &
    jobs=$((jobs + 1))
done < "$cobjects"
while [ "$jobs" -gt 0 ]; do
    wait -n
    jobs=$((jobs - 1))
done
printf '%s\0' "${names[@]}" | xargs -0 cat > cplace.txt
if [ -f "$pinned" ]; then
    python3 -I "$root/tools/pinned.py" --link "$link" --pinned "$pinned" --objects cplace.txt --ld "$ld" \
        "$ifs/mnt/ifs-root/sbin/io-media-nvidia" io-media-nvidia
    exit
fi
python3 -I "$root/tools/cplace.py" "$link" cplace.txt c
awk '{print $1, $2}' cplace.txt > members.txt
mapfile -t names < <(awk '{print "c/" $1 ".place"}' cplace.txt)
printf '%s\0' "${names[@]}" | xargs -0 cat > places.txt
grep '^object ' places.txt > cobjects.txt
awk '$1=="place" {print $2, $3, $4}' places.txt > placement.txt
awk '$1=="extern" {print $2, $3}' places.txt > extern.txt
awk -v out="$out" '{printf "%s/%s%c", out, $2, 0}' cplace.txt | xargs -0 ln -sf -t objs/
order=$(python3 -I "$root/tools/link_order.py" "$link" cobjects.txt members.txt link.txt)
"$root/tools/fwasm.sh" "$ifs/mnt/ifs-root/sbin/io-media-nvidia" io-media-nvidia link.txt "$out"
shopt -s nullglob
python3 -I "$root/tools/pss_alias.py" placement.txt extern.txt c/*.o | while read -r o args; do
    sh4-unknown-linux-gnu-objcopy $args "$o"
done
printf '%s\0' c/*.o | xargs -0 sh4-unknown-linux-gnu-nm --defined-only | awk '{print $3}' | sort -u > defined.txt
printf '%s\0' c/*.o | xargs -0 sh4-unknown-linux-gnu-nm -u | awk '{print $2}' | sort -u > undefined.txt
sort -u extern.txt | awk 'NR==FNR {def[$1]=1; next} FILENAME=="undefined.txt" {und[$1]=1; next} ($1 in und) && !($1 in def)' \
    defined.txt undefined.txt - > need.txt
python3 "$root/tools/linkasm.py" --objects objs --placement placement.txt --need-file need.txt \
    "$image" "$gen" link.txt units
printf '%s\n' units/unit*.s | sed 's/\.s$//' |
    xargs -P "${BUILD_JOBS:-4}" -I{} "${as[@]}" --isa=sh4 --no-pad-sections -o {}.o {}.s

python3 "$root/tools/soshdr.py" --sizes-from "$image" --undefine-from "$ifs/proc/boot/libc.so.2" \
    --drop strcat,__movstr_i4_odd \
    "$ifs/mnt/ifs-root/usr/lib/libasound.so.2" libasound.so.2
for l in usr/lib/libsocket.so.2 usr/lib/libaoi.so.1 usr/lib/libmmedia.so.1 lib/libstdc++.so.5 \
    usr/lib/libm.so.2; do
    python3 "$root/tools/soshdr.py" --sizes-from "$image" "$ifs/mnt/ifs-root/$l" "$(basename "$l")"
done
python3 "$root/tools/soshdr.py" --sizes-from "$image" "$ifs/proc/boot/libc.so.2" libc.so.2

inputs=()
for x in $order; do
    case $x in
        @ASOUND) inputs+=(libasound.so.2) ;;
        @SOCKET) inputs+=(libsocket.so.2) ;;
        @LIBS1) inputs+=(libaoi.so.1 libmmedia.so.1) ;;
        @LIBS2) inputs+=(libstdc++.so.5 libm.so.2) ;;
        @LIBC) inputs+=(libc.so.2) ;;
        *) inputs+=("$x") ;;
    esac
done
"$ld" -EL -m shlelf_nto -dynamic-linker /usr/lib/ldqnx.so.2 -z now -z nocombreloc -o io-media-nvidia.elf \
    crti.o crt1.o crtbegin.o "${inputs[@]}" crtend.o crtn.o
python3 "$root/tools/qnx_info.py" --paddr $fw_paddr --size $fw_size --pack --usemsg \
    --poke "$root/src/io-media-nvidia/leftovers.txt" --usage-raw "$root/src/io-media-nvidia/io-media-nvidia.use" \
    io-media-nvidia.elf io-media-nvidia NAME=io-media-nvidia DATE=2009/03/04-16:49:05-EST STATE=stable HOST=ccbuild \
    USER=builder VERSION=12.7.14.2.K TAGID=2039@214626 "NMSDK=nMSDK 6.0097.0033 (R9.29c)"
