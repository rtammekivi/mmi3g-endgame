#!/usr/bin/env bash
set -euo pipefail
root=$(cd "$(dirname "$0")/../.." && pwd)
. "$root/tools/fw.sh" "${2:?usage: build.sh <outdir> <firmware>}"
fw_place mnt/ifs-root/lib/dll/devg-fpga.so
ifs=$root/firmware/${FW_TREE}ifs-root_41
original=$ifs/mnt/ifs-root/lib/dll/devg-fpga.so
sdk=$("$root/tools/qnxsdk.sh")
out=${1:?usage: build.sh <outdir> <firmware>}
src=$root/src/devg-fpga
image=$out/image
bu=$BINUTILS_2_16_1
ld=$bu/ld/ld-new
as=("$bu/gas/as-new" -little)
variant=(--defsym VARIANT_a=1 --defsym VARIANT_le=1 --defsym VARIANT_startup=1)
pic=(--defsym __PIC__=1)
rm -rf "$out"
mkdir -p "$out"
cd "$out"
"$root/tools/fwasm.sh" "$original" devg-fpga - "$out"

for name in crti crtn crtbegin crtend; do
    sed '/__set_fpscr/d' "$sdk/$name.s" > $name.s
    "${as[@]}" "${pic[@]}" "${variant[@]}" --defsym SHARED=1 -o $name.o $name.s
done

for l in mnt/ifs-root/usr/lib/libffb.so.2 proc/boot/libc.so.2; do
    python3 "$root/tools/soshdr.py" --sizes-from "$original" "$ifs/$l" "$(basename "$l")"
done

objects=($(awk '$1=="object" {print $2}' "$root/layout/devg-fpga.link"))
mkdir -p objs
python3 -I "$root/tools/linkso.py" --objects objs "$image" "$root/layout/devg-fpga.link" units
for u in units/unit*.s; do
    "${as[@]}" --isa=sh4 --no-pad-sections -o "${u%.s}.o" "$u"
done
inputs=(units/unit0.o)
i=1
for name in "${objects[@]}"; do
    case $name in
        @ffb) inputs+=(libffb.so.2) ;;
        @libc) inputs+=(libc.so.2) ;;
        @*) ;;
        *) inputs+=(objs/$name.o) ;;
    esac
    inputs+=(units/unit$i.o)
    i=$((i + 1))
done

"$ld" -EL -m shlelf_nto -shared -Bsymbolic -soname devg-fpga.so -z now -z nocombreloc -o devg-fpga.elf \
    crti.o crtbegin.o "${inputs[@]}" crtend.o crtn.o
"$root/tools/qnx_info.py" --paddr $fw_paddr --size $fw_size --usage "$src/fpga.c" devg-fpga.elf devg-fpga.so \
    NAME=devg-fpga.so DATE=2007/12/14_09-31-44_UTC HOST=OEVSP510 USER=GHuber PLABEL=PL_qnx_devg-fpga_07505A \
    QNX_VERSION=632 QNX_LABEL=RL_qnx_os_632_PSP3_07414A GCC_VERSION=3.4.4 CPU=sh
