#!/usr/bin/env bash
set -euo pipefail
root=$(cd "$(dirname "$0")/../.." && pwd)
ifs=$root/firmware/3gh-k0257/0257_6---5th_3_MU9308_ifs-root_41
original=$ifs/mnt/ifs-root/lib/dll/iofs-pfs.so
sdk=$("$root/tools/qnxsdk.sh")
out=${1:?usage: build.sh <outdir>}
src=$root/src/iofs-pfs
gen=$out/gen
image=$out/image
bu=$BINUTILS_2_16_1
ld=$BINUTILS_2_15/ld/ld-new
as=("$bu/gas/as-new" -little)
variant=(--defsym VARIANT_a=1 --defsym VARIANT_le=1 --defsym VARIANT_startup=1)
pic=(--defsym __PIC__=1)
rm -rf "$out"
mkdir -p "$out"
cd "$out"
python3 -I "$root/tools/parkgen.py" "$original" "$root/layout/iofs-pfs.park" fw
"$root/tools/fwasm.sh" "$original" iofs-pfs - "$out"

for name in crti crtbegin crtend; do
    sed '/__set_fpscr/d; /__dso_handle/d' "$sdk/$name.s" > $name.s
    "${as[@]}" --no-pad-sections "${pic[@]}" "${variant[@]}" --defsym SHARED=1 -o $name.o $name.s
done
"${as[@]}" "${pic[@]}" "${variant[@]}" -o crtn.o "$sdk/crtn.s"

for l in libc.so.2 libusbdi.so.2; do
    n=$(basename "$l")
    "$root/tools/sostub.py" --sizes-from "$root/layout/so/sdk1.sizes" "$root/layout/so/$l" ${n%.so.2}.s > /dev/null
    "${as[@]}" -o ${n%.so.2}.o ${n%.so.2}.s
    "$ld" -EL -m shlelf_nto -shared -soname $n -o $n ${n%.so.2}.o
done

gcc=$GCC_2_95_3/gcc
objects=($(awk '$1=="object" {print $2}' "$root/layout/iofs-pfs.link"))
mkdir -p objs
"${as[@]}" --isa=sh3e --no-pad-sections -o objs/slog.o "$QNX_SLOG/slog.s"
cc() {
    "$gcc/xgcc" -B"$gcc/" -m4 -ml -fno-leading-underscore -nostdinc -I"$QNX_INCLUDE" \
        -D__LANGUAGE_C -D_LANGUAGE_C -D__QNX__ -D__QNXNTO__ -D__unix__ -D__unix -D__ELF__ -D__SH__ -D__SH4__ \
        -D__sh__ -D__LITTLEENDIAN__ -O -fPIC -fno-delayed-branch -I"$src" -S -o objs/$1.s "$src/$1.c"
}
for name in "${objects[@]}"; do
    [ "$name" = slog ] && continue
    cc $name
    "${as[@]}" --isa=sh3e -o objs/$name.o objs/$name.s
done

python3 -I "$root/tools/linkso.py" --objects objs "$image" "$root/layout/iofs-pfs.link" units
for u in units/unit*.s; do
    "${as[@]}" --isa=sh3e --no-pad-sections -o "${u%.s}.o" "$u"
done
inputs=(units/unit0.o)
i=1
for name in "${objects[@]}"; do
    if [ "$name" = slog ]; then
        inputs+=(libusbdi.so.2 libc.so.2)
    else
        python3 -I "$root/tools/splicefn.py" objs/$name.s "$out/fw/park"
        "${as[@]}" --isa=sh3e -o objs/$name.o objs/$name.s
        [ ! -s units/redefine.txt ] || sh4-unknown-linux-gnu-objcopy $(cat units/redefine.txt) objs/$name.o
    fi
    inputs+=(objs/$name.o units/unit$i.o)
    i=$((i + 1))
done

echo '{ global: iofs_module; local: *; };' > exports.ver
"$ld" -EL -m shlelf_nto -shared -soname iofs-pfs.so -z now -z nocombreloc --version-script exports.ver -o iofs-pfs.elf \
    crti.o crtbegin.o "${inputs[@]}" crtend.o crtn.o
"$root/tools/qnx_info.py" --usemsg --no-trim --paddr 0x0845b000 --size 0x20000 iofs-pfs.elf iofs-pfs.so NAME=iofs-pfs.so \
    "DESCRIPTION=Play for Sure Library" DATE=2009/01/12-11:03:58-EST STATE=stable HOST=ccbuild USER=builder \
    VERSION=12.7.14.2.K TAGID=2039@210807
