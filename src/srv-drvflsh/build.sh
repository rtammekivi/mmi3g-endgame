#!/usr/bin/env bash
set -euo pipefail
root=$(cd "$(dirname "$0")/../.." && pwd)
original=$root/firmware/3gh-k0257/0257_6---5th_3_MU9308_efs-system_41/usr/bin/srv-drvflsh
libc=$root/layout/so/libc.so.2
src=$root/src/srv-drvflsh
sdk=$("$root/tools/qnxsdk.sh")
out=${1:?usage: build.sh <outdir>}
gen=$out/gen
image=$out/image
link=$root/layout/srv-drvflsh.link
cobjects=$root/layout/srv-drvflsh.cobjects
bu=$BINUTILS_2_16_1
as=("$bu/gas/as-new" -little)
ld=$BINUTILS_2_17/ld/ld-new
gcc=$GCC_3_4_4_SJLJ/gcc
inc=$QNX_INCLUDE
qnxdefs=(-D__QNX__ -D__QNXNTO__ -D__unix__ -D__unix -D__ELF__ -D__SH__ -D__SH4__ -D__sh__ -D__LITTLEENDIAN__)
cxxflags=(-m4a -ml -fno-leading-underscore -Os -fdelayed-branch -fomit-frame-pointer -fno-builtin -fno-crossjumping
          -fno-regmove -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-trapping-math -nostdinc -nostdinc++
          -I"$inc/cpp/c" -I"$inc/cpp" -I"$inc"
          "${qnxdefs[@]}")

rm -rf "$out"
mkdir -p "$out/units" "$out/c" "$out/objs"
cd "$out"

variant=(--defsym VARIANT_a=1 --defsym VARIANT_le=1 --defsym VARIANT_startup=1)
pic=(--defsym __PIC__=1)
sed '/^\t\.section \.note,/{N;d}' "$sdk/crt1.s" > crt1.s
"${as[@]}" "${variant[@]}" -o crt1.o crt1.s
sh4-unknown-linux-gnu-objcopy --add-symbol '*ABS*=0,local' crt1.o
"${as[@]}" "${pic[@]}" "${variant[@]}" --defsym SHARED=1 -o crti.o "$sdk/crti.s"
sed '/^\t\.section \.note,/{N;d}' "$sdk/crtn.s" > crtn.s
"${as[@]}" "${pic[@]}" "${variant[@]}" --defsym SHARED=1 -o crtn.o crtn.s
for part in BEGIN END; do
    name=crt$(echo "$part" | tr A-Z a-z)
    "$gcc/xgcc" -B"$gcc/" -m4 -ml -fno-leading-underscore -I"$src/crtstuff" -I- -I"$gcc/ginclude" -O2 -fPIC -g0 \
        -finhibit-size-directive -fno-inline-functions -fno-exceptions -fno-zero-initialized-in-bss \
        -fno-unit-at-a-time -fno-delayed-branch -D_Bool=int -DCRT_$part -DCRTSTUFFS_O -w \
        -S -o "$name.s" "$GCC_3_4_4_SRC/gcc/crtstuff.c"
    "${as[@]}" -o "$name.o" "$name.s"
done
sed -e 's/\$IQ: slog.c,v 1.17 \$/$IQ$/' -e '/^\t\.global\t__slog_mux$/d' "$sdk/slog-1.17-nopic.s" > slog.s
"${as[@]}" --isa=sh3e -o slog.o slog.s

[ ! -f "$root/layout/srv-drvflsh.park" ] || python3 -I "$root/tools/parkgen.py" "$original" "$root/layout/srv-drvflsh.park" fw
: > cplace.txt
echo "slog slog.o" > members.txt
: > cobjects.txt
: > placement.txt
: > extern.txt
awk '$1=="export" {print $2}' "$link" | sort -u > exports.txt
awk '$1=="export" && $NF=="weak" {print $2}' "$link" | sort -u > weak.txt
while read -r addr file rest; do
    case $addr in ''|'#'*) continue ;; esac
    name=c_$addr
    sections=
    flags=()
    for f in $rest; do
        case $f in
            .*=*) sections+=" $f" ;;
            *) flags+=("$f") ;;
        esac
    done
    langflags=("${cxxflags[@]}")
    case $file in *.c) langflags=($(printf '%s\n' "${cxxflags[@]}" | grep -vx -e -fno-rtti -e -nostdinc++)) ;; esac
    "$gcc/xgcc" -B"$gcc/" "${langflags[@]}" -I"$src" "${flags[@]}" -S -o "c/$name.s" "$root/$file"
    [ ! -d fw/park ] || python3 -I "$root/tools/splicefn.py" "c/$name.s" fw/park
    keep=$(printf '%s\n' $sections | sed -n 's/^\.gnu\.linkonce\.[a-z]*\.\([^=]*\)=.*/\1/p' | paste -sd,)
    python3 -I "$root/tools/drop_linkonce.py" "c/$name.s" "$keep"
    "${as[@]}" --isa=sh4a -o "c/$name.o" "c/$name.s"
    sh4-unknown-linux-gnu-nm -g --defined-only "c/$name.o" | awk '{print $3}' | sort -u |
        comm -23 - exports.txt | sed 's/^/\t.hidden /' >> "c/$name.s"
    "${as[@]}" --isa=sh4a -o "c/$name.o" "c/$name.s"
    sh4-unknown-linux-gnu-objcopy -R .comment "c/$name.o"
    echo "$name c/$name.o $addr$sections" >> cplace.txt
done < <(cat "$cobjects" 2>/dev/null || true)
"$root/src/libcpp/build.sh" "$out/libcpp" > /dev/null
while read -r addr name rest; do
    sections=
    drop=()
    for f in $rest; do
        case $f in
            -*) drop+=(-R "${f#-}") ;;
            *) sections+=" $f" ;;
        esac
    done
    sh4-unknown-linux-gnu-objcopy -R .comment "${drop[@]}" "libcpp/$name.o" "c/libcpp_$name.o"
    echo "libcpp_$name c/libcpp_$name.o $addr$sections" >> cplace.txt
done < "$root/layout/srv-drvflsh.libcpp"
gsrc=$GCC_3_4_4_SRC
rtflags=(-m4 -ml -fno-leading-underscore -O2 -fno-delayed-branch -nostdinc -I"$src/runtime" -I"$gsrc/include"
         -I"$gsrc/gcc" -I"$inc" -I"$gcc/ginclude" "${qnxdefs[@]}")
while read -r addr file rest; do
    case $addr in ''|'#'*) continue ;; esac
    name=rt_$(basename "${file%.*}")
    sections=
    unnamed=()
    for f in $rest; do
        case $f in
            -L*) unnamed+=("${f#-L}") ;;
            *) sections+=" $f" ;;
        esac
    done
    case $file in
        *.cc) flags=(-nostdinc++ -I"$gsrc/libstdc++-v3/libsupc++" -fPIC -DSUPPORTS_WEAK=1 -DGTHREAD_USE_WEAK=1) ;;
        libiberty/*) flags=(-fPIC -DIN_GLIBCPP_V3 -DHAVE_CONFIG_H) ;;
        *) flags=(-fno-unit-at-a-time -DIN_GCC -DIN_LIBGCC2 -DHAVE_GTHR_DEFAULT) ;;
    esac
    "$gcc/xgcc" -B"$gcc/" "${rtflags[@]}" "${flags[@]}" -w -S -o "c/$name.s" "$gsrc/$file"
    case $file in
        *.cc) sed -i 's/^\t\.section\t\.data\.rel\(\.ro\)\?,.*/\t.data/' "c/$name.s" ;;
        *) sed -i 's/^\t\.section\t\.data\.rel\.ro\.local\(,.*\)\?$/\t.section\t.data.rel.ro,"aw",@progbits/' "c/$name.s" ;;
    esac
    for sym in "${unnamed[@]}"; do
        sed -i -e "/^\t\.global\t$sym\$/d" -e "/^\t\.\(type\|size\)\t$sym,/d" -e "s/^$sym:/.Lrt_$sym:/" "c/$name.s"
    done
    python3 -I "$root/tools/lsda_uleb128.py" "c/$name.s"
    keep=$(printf '%s\n' $sections | sed -n 's/^\.gnu\.linkonce\.[a-z]*\.\([^=]*\)=.*/\1/p' | paste -sd,)
    python3 -I "$root/tools/drop_linkonce.py" "c/$name.s" "$keep"
    "${as[@]}" -o "c/$name.o" "c/$name.s"
    sh4-unknown-linux-gnu-nm -g --defined-only "c/$name.o" | awk '{print $3}' | sort -u |
        comm -23 - exports.txt | sed 's/^/\t.hidden /' >> "c/$name.s"
    "${as[@]}" -o "c/$name.o" "c/$name.s"
    weak=($(sh4-unknown-linux-gnu-nm -g --defined-only "c/$name.o" | awk '{print $3}' | sort -u | comm -12 - weak.txt |
        sed 's/^/-W /'))
    sh4-unknown-linux-gnu-objcopy -R .comment "${weak[@]}" "c/$name.o"
    echo "$name c/$name.o $addr$sections" >> cplace.txt
done < "$root/layout/srv-drvflsh.runtime"
if [ -s cplace.txt ]; then
    python3 -I "$root/tools/cplace.py" "$link" cplace.txt c
    awk '{print "c/" $1 ".place"}' cplace.txt | xargs cat > places.txt
    awk 'NR==FNR {text[$1]=$3; next} $1=="object" && !/ \.text / {$0=$0 " .text " text[$2] " " text[$2]}
         $1=="object"' cplace.txt places.txt >> cobjects.txt
    awk '$1=="place" {print $2, $3, $4}' places.txt >> placement.txt
    awk '$1=="extern" {print $2, $3}' places.txt >> extern.txt
    awk '{print $1, $2}' cplace.txt >> members.txt
    awk -v out="$out" '{print out "/" $2}' cplace.txt | xargs ln -sf -t objs
fi
order=$(python3 -I "$root/tools/link_order.py" "$link" cobjects.txt members.txt link.txt)
"$root/tools/fwasm.sh" "$original" srv-drvflsh link.txt "$out"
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
python3 "$root/tools/linkasm.py" --pic "$original" --object-refs --objects objs --placement placement.txt --need-file need.txt \
    "$image" "$gen" link.txt units
python3 -I "$root/tools/comment_unit.py" "$original" 18 37 units/comment.s
for u in units/unit*.s units/align.s units/comment.s; do
    [ -f "$u" ] || continue
    "${as[@]}" --isa=sh4a --no-pad-sections -o "${u%.s}.o" "$u"
done

"$root/tools/sostub.py" --sizes-from "$root/layout/so/sdk4.sizes" "$libc" libc.s > /dev/null
"${as[@]}" -o libc.o libc.s
"$ld" -EL -m shlelf_nto -shared -soname libc.so.2 -o libc.so.2 libc.o

align=()
[ ! -f units/align.o ] || align=(units/align.o)
"$ld" -EL -m shlelf_nto -dynamic-linker /usr/lib/ldqnx.so.2 -z now -z nocombreloc -E -s -Map srv-drvflsh.map -o srv-drvflsh.ld \
    crt1.o crti.o crtbegin.o libc.so.2 units/comment.o $order "${align[@]}" crtend.o crtn.o
"$root/tools/qnx_usemsg.py" --psp3 srv-drvflsh.ld srv-drvflsh "$src/srv-drvflsh.use" NAME=srv-drvflsh \
    DATE=2010/06/24_07-16-34_UTC HOST=OABLP035 USER=RMadival PLABEL=PL_qnx_srv-drvflsh_10254A \
    QNX_LABEL=RL_qnx_632_PSP3_10174A QNX_VERSION=632 GCC_VERSION=3.4.4
