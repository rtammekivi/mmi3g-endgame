#!/usr/bin/env bash
set -euo pipefail
root=$(cd "$(dirname "$0")/../.." && pwd)
ifs=$root/firmware/3gh-k0257/0257_6---5th_3_MU9308_ifs-root_41
original=$ifs/mnt/ifs-root/usr/bin/mmelauncher
sdk=$("$root/tools/qnxsdk.sh")
out=${1:?usage: build.sh <outdir>}
gen=$out/gen
image=$out/image
link=$root/layout/mmelauncher.link
cobjects=$root/layout/mmelauncher.cobjects
bu=$BINUTILS_2_16_1
as=("$bu/gas/as-new" -little)
ld=$bu/ld/ld-new

rm -rf "$out"
mkdir -p "$out/units" "$out/c" "$out/objs"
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

: > members.txt
: > cobjects.txt
: > extern.txt
: > placement.txt
: > cplace.txt
order=$(python3 -I "$root/tools/link_order.py" "$link" cobjects.txt members.txt link.txt)
"$root/tools/fwasm.sh" "$original" mmelauncher link.txt "$out"
: > need.txt
python3 "$root/tools/linkasm.py" --objects objs --placement placement.txt --need-file need.txt \
    "$image" "$gen" link.txt units
for u in units/unit*.s; do
    "${as[@]}" --isa=sh2a-or-sh4 --no-pad-sections -o "${u%.s}.o" "$u"
done
printf '\t.text\n\t.p2align 5\n' | "${as[@]}" --isa=sh2a-or-sh4 -o align.o

libs=()
for l in usr/lib/libgf.so.1 lib/libFF-T2K.so.2 usr/lib/libsocket.so.2 lib/libecpp-ne.so.4; do
    python3 "$root/tools/soshdr.py" --sizes-from "$original" "$ifs/mnt/ifs-root/$l" "$(basename "$l")"
    libs+=("$(basename "$l")")
done
python3 "$root/tools/soshdr.py" --sizes-from "$original" "$ifs/proc/boot/libc.so.2" libc.so.2

inputs=()
for x in $order; do
    case $x in
        @LIBS) inputs+=("${libs[@]}" libc.so.2) ;;
        *) inputs+=("$x") ;;
    esac
done
"$ld" -EL -m shlelf_nto -dynamic-linker /usr/lib/ldqnx.so.2 -z now -z nocombreloc -o mmelauncher.elf \
    crt1.o crti.o crtbegin.o "${inputs[@]}" align.o crtend.o crtn.o
python3 "$root/tools/mkifs_strip.py" --paddr 0x0ccfc000 --size 0x8000 --fill-bss mmelauncher.elf mmelauncher
