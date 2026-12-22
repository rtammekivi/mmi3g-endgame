#!/usr/bin/env bash
set -euo pipefail
root=$(cd "$(dirname "$0")/../.." && pwd)
. "$root/tools/fw.sh" "${2:?usage: build.sh <outdir> <firmware>}"
fw_place mnt/ifs-root/usr/bin/vdev-flexgps
original=$root/firmware/${FW_TREE}ifs-root_41/mnt/ifs-root/usr/bin/vdev-flexgps
src=$root/src/vdev-flexgps
out=${1:?usage: build.sh <outdir> <firmware>}
gen=$out/gen
image=$out/image
link=$root/layout/vdev-flexgps.link
cobjects=$root/layout/vdev-flexgps.cobjects
bu=$BINUTILS_2_16_1
as=("$bu/gas/as-new" -little)
ld=$BINUTILS_2_17/ld/ld-new
gcc=$GCC_3_4_4_SJLJ/gcc
inc=$QNX_INCLUDE
qnxdefs=(-D__QNX__ -D__QNXNTO__ -D__unix__ -D__unix -D__ELF__ -D__SH__ -D__SH4__ -D__sh__ -D__LITTLEENDIAN__)
cflags=(-m4a -ml -fno-leading-underscore -O3 -fno-regmove -fno-crossjumping -fdelayed-branch -fomit-frame-pointer -nostdinc -I"$inc" "${qnxdefs[@]}")
cxxflags=(-m4a -ml -fno-leading-underscore -O3 -fno-regmove -fno-crossjumping -fdelayed-branch -fomit-frame-pointer -nostdinc -nostdinc++ -I"$inc/cpp/c" -I"$inc/cpp"
          -I"$inc" "${qnxdefs[@]}")
libcppflags=(-m4 -ml -fno-builtin -fno-delayed-branch -nostdinc -nostdinc++ -isystem "$inc/cpp/c" -isystem "$inc/cpp"
             -idirafter "$inc" -D__QNX__ -D__QNXNTO__ -D__NO_INLINE__ -D__unix__ -D__unix -D__ELF__ -D__SH__ -D__SH4__
             -D__sh__ -D__LITTLEENDIAN__ -O2 -fno-exceptions -D_NO_EX)
rtbase=(-m4 -ml -fno-leading-underscore -O2 -fno-delayed-branch -nostdinc -I"$root/src/srv-drvflsh/runtime"
        -I"$GCC_3_4_4_SRC/include" -I"$GCC_3_4_4_SRC/gcc" -I"$inc" -I"$GCC_3_4_4_SJLJ/gcc/ginclude" "${qnxdefs[@]}")
rtflags=("${rtbase[@]}" -fno-unit-at-a-time -DIN_GCC -DIN_LIBGCC2 -DHAVE_GTHR_DEFAULT -w)
supcxxflags=("${rtbase[@]}" -nostdinc++ -I"$GCC_3_4_4_SRC/libstdc++-v3/libsupc++" -fPIC -DSUPPORTS_WEAK=1
             -DGTHREAD_USE_WEAK=1 -ffunction-sections -fdata-sections -w)
demangleflags=("${rtbase[@]}" -fPIC -DIN_GLIBCPP_V3 -DHAVE_CONFIG_H -w)
libgcc2flags=(-m4 -ml -fno-leading-underscore -nostdinc -I"$root/src/ndr/libgcc" -I"$GCC_3_4_4_SRC/gcc"
              -I"$GCC_3_4_4_SRC/gcc/config" -I"$GCC_3_4_4_SRC/include" -isystem "$gcc/ginclude" -I"$inc" "${qnxdefs[@]}"
              -DIN_GCC -DIN_LIBGCC2 -D__GCC_FLOAT_NOT_NEEDED -Dinhibit_libc -O2 -fno-delayed-branch -fno-regmove -w)
crtflags=(-m4 -ml -fno-leading-underscore -I"$root/src/srv-drvflsh/crtstuff" -I- -I"$GCC_3_4_4_SJLJ/gcc/ginclude" -O2 -fPIC
          -g0 -finhibit-size-directive -fno-inline-functions -fno-exceptions -fno-zero-initialized-in-bss
          -fno-unit-at-a-time -fno-delayed-branch -D_Bool=int -DCRTSTUFFS_O -w)
libc=$OPENQNX/trunk/lib/c
sdk=$("$root/tools/qnxsdk.sh")
libcflags=(-m4 -ml -fno-leading-underscore -O2 -fno-delayed-branch -msmallpools -nostdinc -I"$libc/inc")
libcinc=(-I"$inc" -I"$OPENQNX/trunk/services/system/public" -I"$OPENQNX/trunk/lib/m/public" -I"$OPENQNX/trunk/lib/m/inc"
         -I"$OPENQNX/trunk/lib/pm/public" -idirafter "$OPENQNX/trunk/lib/c/public" -D__LANGUAGE_C -D_LANGUAGE_C
         "${qnxdefs[@]}")

rm -rf "$out"
mkdir -p "$out/units" "$out/c" "$out/objs"
cd "$out"

: > cplace.txt
: > members.txt
: > cobjects.txt
: > placement.txt
: > extern.txt
while read -r addr file rest; do
    case $addr in ''|'#'*) continue ;; esac
    name=c_$addr
    [ ! -e "c/$name.s" ] || { base=${file##*[/:]}; name=${name}_${base%.*}; }
    sections=
    flags=()
    kind=
    patchname=
    drop=()
    for f in $rest; do
        case $f in
            .*=*) sections+=" $f" ;;
            -libc|-libcpp|-gccrt|-divdi|-supcxx) kind=$f ;;
            -patch=*) patchname=${f#-patch=} ;;
            -drop=*) drop+=("${f#-drop=}") ;;
            *) flags+=("$f") ;;
        esac
    done
    file=${file//\$OPENQNX/$OPENQNX}
    file=${file//\$GCC_3_4_4_SRC/$GCC_3_4_4_SRC}
    file=${file//\$GCC_3_3_QNX_SRC/$GCC_3_3_QNX_SRC}
    case $file in /*) path=$file ;; *) path=$root/$file ;; esac
    cc=$gcc
    case $kind:$file in
        :*.c) langflags=("${cflags[@]}" -I"$src") ;;
        :*) langflags=("${cxxflags[@]}" -I"$src") ;;
        -libcpp:*) cc=$GCC_3_3_QNX/gcc langflags=("${libcppflags[@]}") ;;
        -gccrt:*) langflags=("${rtflags[@]}") ;;
        -supcxx:*.c) langflags=("${demangleflags[@]}") ;;
        -supcxx:*) langflags=("${supcxxflags[@]}") ;;
        -divdi:*) langflags=(-m4 -ml -fno-leading-underscore -O2 -fno-delayed-branch -nostdinc -I"$inc") ;;
        -libc:*) cc=$GCC_2_95_3/gcc langflags=("${libcflags[@]}" -I"$(dirname "$path")" "${libcinc[@]}") ;;
    esac
    pad=--no-pad-data-sections
    case $file in
        lib1funcs:*)
            printf '\t.set\t%s,1\n' "${file#lib1funcs:}" | cat - "$sdk/lib1funcs-3.4.s" > "c/$name.s"
            pad=--no-pad-sections ;;
        kercall:*)
            k=${file#kercall:}
            mkdir -p kercalls
            mksh "$OPENQNX/trunk/lib/c/kercalls/mkkercalls" -s "${k%_r}" "$OPENQNX/trunk/services/system/public/sys/kercalls.h" sh kercalls
            cp "kercalls/$k.s" "c/$name.s" ;;
        libgcc2:*)
            "$gcc/xgcc" -B"$gcc/" "${libgcc2flags[@]}" -DL_"${file#libgcc2:}" -S -o "c/$name.s" "$GCC_3_4_4_SRC/gcc/libgcc2.c" ;;
        crtstuff:*)
            "$gcc/xgcc" -B"$gcc/" "${crtflags[@]}" -DCRT_"${file#crtstuff:}" -S -o "c/$name.s" "$GCC_3_4_4_SRC/gcc/crtstuff.c"
            pad= ;;
        *)
            in=$path
            if [ -n "$patchname" ]; then
                in=c/$name.${path##*.}
                cp "$path" "$in"
                chmod u+w "$in"
                patch -s "$in" < "$root/patches/openqnx/$patchname.patch"
            fi
            case $in in
                *.s) [ "$in" = "c/$name.s" ] || { cp "$in" "c/$name.s"; chmod u+w "c/$name.s"; } ;;
                *.S)
                    if [ ! -e asmoff.def ]; then
                        cp "$libc/asmoff.c" c/asmoff.c
                        chmod u+w c/asmoff.c
                        patch -s c/asmoff.c < "$root/patches/openqnx/asmoff.patch"
                        "$cc/xgcc" -B"$cc/" "${libcflags[@]}" -I"$libc" "${libcinc[@]}" \
                            -I"$OPENQNX/trunk/utils/m/mkasmoff/public" -S -o c/asmoff.s c/asmoff.c
                        python3 -I "$root/tools/mkasmoff.py" c/asmoff.s asmoff.def
                    fi
                    "$cc/xgcc" -B"$cc/" "${langflags[@]}" "${flags[@]}" -E -o "c/$name.s" "$in" ;;
                *) "$cc/xgcc" -B"$cc/" "${langflags[@]}" "${flags[@]}" -S -o "c/$name.s" "$in" ;;
            esac ;;
    esac
    if [ "$kind" = -supcxx ]; then
        sed -i 's/^\t\.section\t\.data\.rel\.ro\.local\(,.*\)\?$/\t.section\t.data.rel.ro,"aw",@progbits/' "c/$name.s"
        python3 -I "$root/tools/lsda_uleb128.py" "c/$name.s"
        python3 -I "$root/tools/drop_sections.py" "c/$name.s" "${drop[@]}"
        pad=
    fi
    keep=$(printf '%s\n' $sections | sed -n 's/^\.gnu\.linkonce\.[a-z]*\.\([^=]*\)=.*/\1/p' | paste -sd,)
    python3 -I "$root/tools/drop_linkonce.py" "c/$name.s" "$keep"
    "${as[@]}" --isa=sh4a $pad -o "c/$name.o" "c/$name.s"
    sh4-unknown-linux-gnu-objcopy -R .comment "c/$name.o"
    echo "$name c/$name.o $addr$sections" >> cplace.txt
done < <(cat "$cobjects" 2>/dev/null || true)
if [ -s cplace.txt ]; then
    python3 -I "$root/tools/cplace.py" "$link" cplace.txt c
    awk '{print "c/" $1 ".place"}' cplace.txt | xargs cat > places.txt
    awk 'NR==FNR {text[$1]=$3; next} $1=="object" && !/ \.text / {$0=$0 " .text " text[$2] " " text[$2]}
         $1=="object"' cplace.txt places.txt >> cobjects.txt
    awk '$1=="place" {print $2, $3, $4}' places.txt >> placement.txt
    awk '$1=="extern" {print $2, $3}' places.txt >> extern.txt
    awk '$1=="export" {print $2, $3}' "$link" >> extern.txt
    awk '{print $1, $2}' cplace.txt >> members.txt
    awk -v out="$out" '{print out "/" $2}' cplace.txt | xargs ln -sf -t objs
fi
order=$(python3 -I "$root/tools/link_order.py" "$link" cobjects.txt members.txt link.txt)
"$root/tools/fwasm.sh" "$original" vdev-flexgps link.txt "$out"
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
python3 -I "$root/tools/cobjsym.py" placement.txt need.txt c
python3 "$root/tools/linkasm.py" --objects objs --placement placement.txt --need-file need.txt "$image" "$gen" link.txt \
    units
for u in units/unit*.s units/align.s; do
    "${as[@]}" --isa=sh4a --no-pad-sections -o "${u%.s}.o" "$u"
done

"$ld" -EL -m shlelf_nto -static -e 0x080400c0 -Map vdev-flexgps.map -o vdev-flexgps.ld units/align.o $order
python3 "$root/tools/qnx_info.py" --paddr $fw_paddr --size $fw_size --fill-bss --load-paddr \
    --usage "$src/vdev-flexgps.use" vdev-flexgps.ld vdev-flexgps NAME=vdev-flexgps \
    DATE=2010/07/02_08-41-27_UTC HOST=OEHHOBRUEGGMANN USER=OBrueggmann PLABEL=PL_qnx_vdev-flexgps_10265A \
    QNX_LABEL=RL_qnx_632_PSP3_09452A QNX_VERSION=632 GCC_VERSION=3.4.4
