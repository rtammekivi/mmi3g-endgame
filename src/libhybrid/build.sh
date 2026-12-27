#!/usr/bin/env bash
set -euo pipefail
root=$(cd "$(dirname "$0")/../.." && pwd)
. "$root/tools/fw.sh" "${2:?usage: build.sh <outdir> <firmware>}"
ifs=$root/firmware/${FW_TREE}ifs-root_41
original=$root/firmware/${FW_TREE}efs-system_41/lsd/libhybrid.so
sdk=$("$root/tools/qnxsdk.sh")
case $fw_id in
    hnav) variant_dir=hb_high gl=(libGLES_CM.so.1 libEGL.so.6) comments=("3.4.4" "3.4.4" "3.4.4") rodata=00047918 ;;
    bnav) variant_dir=hb_basic gl=() comments=("3.3.5 (qnx-nto)" "3.4.4" "3.4.4" "3.4.4") rodata=0004ea18 ;;
esac
out=${1:?usage: build.sh <outdir> <firmware>}
src=$root/src/libhybrid
link=$root/layout/libhybrid.$fw_id.link
image=$out/image
bu=$BINUTILS_2_16_1
ld=$bu/ld/ld-new
as=("$bu/gas/as-new" -little)
variant=(--defsym VARIANT_a=1 --defsym VARIANT_le=1 --defsym VARIANT_startup=1)
pic=(--defsym __PIC__=1)
if [ "$fw_id" = bnav ] && [ ! -d "$root/.cache/zlib-1.2.2" ]; then
    tarball=$root/.cache/src/zlib-1.2.2.tar.gz
    "$root/tools/fetch_src.sh" "$tarball" ebb6f4ded5d95b9c4915c60b53926e4268c4ff06079a4ee15b1714df16d61881 \
        https://zlib.net/fossils/zlib-1.2.2.tar.gz \
        https://downloads.sourceforge.net/project/libpng/zlib/1.2.2/zlib-1.2.2.tar.gz
    rm -rf "$root/.cache/zlib-1.2.2.tmp"
    mkdir -p "$root/.cache/zlib-1.2.2.tmp"
    tar -C "$root/.cache/zlib-1.2.2.tmp" -xzf "$tarball"
    mv "$root/.cache/zlib-1.2.2.tmp/zlib-1.2.2" "$root/.cache/zlib-1.2.2"
    rmdir "$root/.cache/zlib-1.2.2.tmp"
fi
rm -rf "$out"
mkdir -p "$out"
cd "$out"
"$root/tools/fwasm.sh" "$original" libhybrid.$fw_id - "$out"

for name in crti crtn crtbegin crtend; do
    "${as[@]}" "${pic[@]}" "${variant[@]}" -o $name.o "$sdk/$name.s"
done

stub() {
    "$root/tools/sostub.py" --sizes-from "$image" "$1" stub.s > /dev/null
    "${as[@]}" -o stub.o stub.s
    "$ld" -EL -m shlelf_nto -shared -soname "$2" -o "$2" stub.o
}
stub "$ifs/mnt/ifs-root/usr/lib/libm.so.2" libm.so.2
stub "$ifs/mnt/ifs-root/lib/libFF-T2K.so.2" libFF-T2K.so.2
stub "$ifs/mnt/ifs-root/usr/lib/libimg.so.1" libimg.so.1
for lib in "${gl[@]}"; do
    stub "$ifs/mnt/ifs-root/usr/lib/${lib%%.*}.so.6" "$lib"
done
stub "$ifs/mnt/ifs-root/usr/lib/libgf.so.1" libgf.so.1
stub "$ifs/proc/boot/libc.so.2" libc.so.2

objects=($(awk '$1=="object" {print $2}' "$link"))
mkdir -p objs
gcc=$GCC_3_3_QNX/gcc
compile() {
    local name=$1 flags cc=$gcc
    flags=$(awk -v n="$name" '$1=="cflags" && $2==n {$1=$2=""; print}' "$link")
    flags=${flags:--fPIC}
    case " $flags " in *" -gcc=3.4 "*) cc=$GCC_3_4_4/gcc; flags=${flags/-gcc=3.4/} ;; esac
    c=$src/$name.c
    [ -f "$c" ] || c=$src/$fw_id/$name.c
    [ -f "$c" ] || c=$root/.cache/zlib-1.2.2/$name.c
    "$cc/xgcc" -B"$cc/" -m4 -ml -fno-leading-underscore -nostdinc -I"$QNX_INCLUDE" -I"$root/src/libsysutil/include" \
        -D__LANGUAGE_C -D_LANGUAGE_C -D__QNX__ -D__QNXNTO__ -D__unix__ -D__unix -D__ELF__ -D__SH__ -D__SH4__ \
        -D__sh__ -D__LITTLEENDIAN__ -O -fno-delayed-branch -fno-merge-constants -fno-zero-initialized-in-bss -ffunction-sections $flags -fno-ident -I"$src" -I"$src/$fw_id" -S -o objs/$name.s "$c"
    "${as[@]}" -o objs/$name.o objs/$name.s
}
jobs=0
for name in "${objects[@]}"; do
    case $name in @*) continue ;; esac
    if [ "$jobs" -ge "${BUILD_JOBS:-4}" ]; then
        wait -n
        jobs=$((jobs - 1))
    fi
    compile "$name" &
    jobs=$((jobs + 1))
done
while [ "$jobs" -gt 0 ]; do
    wait -n
    jobs=$((jobs - 1))
done

python3 -I "$root/tools/linkso.py" --objects objs "$image" "$link" units
while read -r _ name start end unit; do
    python3 -I "$root/tools/linkso.py" --objects objs --park "$name:$start:$end" "$original" "$link" parked
    python3 -I "$root/tools/splicefn.py" "objs/$unit.s" parked/park
    "${as[@]}" -o "objs/$unit.o" "objs/$unit.s"
done < <(grep '^park ' "$link" || true)
sed -i -e '/^\t\.section \.ident$/,+1d' -e '/^\t\.section \.comment$/,+1d' units/unit*.s
if ! grep -q "^object .*\.rodata $rodata " "$link"; then
    sed -i -e '/^\t\.section \.rodata,/{n;s/^\t\.p2align 2$/\t.p2align 3/}' \
        "$(grep -l '^\s\.section \.rodata,' units/unit*.s | sort -V | head -1)"
fi
printf '\t.section .comment\n' >> units/unit0.s
for v in "${comments[@]}"; do
    printf '\t.byte 0\n\t.string "GCC: (GNU) %s"\n' "$v" >> units/unit0.s
done
for u in units/unit*.s; do
    "${as[@]}" --isa=sh2a-or-sh4 --no-pad-sections -o "${u%.s}.o" "$u"
done
inputs=(units/unit0.o)
i=1
for name in "${objects[@]}"; do
    case $name in
        @libm) inputs+=(libm.so.2) ;;
        @libimg) inputs+=(libFF-T2K.so.2 libimg.so.1) ;;
        *)
            [ ! -s units/redefine.txt ] || sh4-unknown-linux-gnu-objcopy $(cat units/redefine.txt) objs/$name.o
            inputs+=(objs/$name.o)
            ;;
    esac
    inputs+=(units/unit$i.o)
    i=$((i + 1))
done

echo '{ global: Java_*; local: *; };' > exports.ver
"$ld" -EL -m shlelf_nto -shared -s -z now --version-script exports.ver -o libhybrid.elf \
    crti.o crtbegin.o "${inputs[@]}" "${gl[@]}" libgf.so.1 libc.so.2 crtend.o crtn.o
"$root/tools/qnx_usemsg.py" --crlf --note "1:$variant_dir\libhybrid.so" libhybrid.elf libhybrid.so "$src/$fw_id/version.c"
