#!/usr/bin/env bash
set -euo pipefail
root=$(cd "$(dirname "$0")/../.." && pwd)
ifs=$root/firmware/3gh-k0257/0257_6---5th_3_MU9308_ifs-root_41
original=$ifs/mnt/ifs-root/usr/lib/dll/devn-mlb.so
sdk=$("$root/tools/qnxsdk.sh")
out=${1:?usage: build.sh <outdir>}
src=$root/src/devn-mlb
gen=$out/gen
image=$out/image
bu=$BINUTILS_2_16_1
ld=$bu/ld/ld-new
as=("$bu/gas/as-new" -little)
variant=(--defsym VARIANT_a=1 --defsym VARIANT_le=1 --defsym VARIANT_startup=1)
pic=(--defsym __PIC__=1)
rm -rf "$out"
mkdir -p "$out"
cd "$out"
python3 -I "$root/tools/parkgen.py" "$original" "$root/layout/devn-mlb.park" fw
"$root/tools/fwasm.sh" "$original" devn-mlb - "$out"

for name in crti crtbegin crtend; do
    sed '/__set_fpscr/d; /__dso_handle/d' "$sdk/$name.s" > $name.s
    "${as[@]}" --no-pad-sections "${pic[@]}" "${variant[@]}" --defsym SHARED=1 -o $name.o $name.s
done
"${as[@]}" "${pic[@]}" "${variant[@]}" -o crtn.o "$sdk/crtn.s"
sed '/\.global\t__ashldi3/,/\.size\t__ashldi3/d' "$sdk/libgcc-3.4-fpic.s" > libgcc2.s
"${as[@]}" --isa=sh4 -o libgcc2.o libgcc2.s
"${as[@]}" --isa=sh4 -o _udivsi3_i4.o "$sdk/_udivsi3_i4.s"
"$bu/binutils/ar" rc libgcc.a libgcc2.o _udivsi3_i4.o

"$root/tools/sostub.py" --sizes-from "$root/layout/so/sdk1.sizes" "$root/layout/so/libc.so.2" libc.s > /dev/null
"${as[@]}" -o libc.o libc.s
"$ld" -EL -m shlelf_nto -shared -soname libc.so.2 -o libc.so.2 libc.o

objects=($(awk '$1=="object" {print $2}' "$root/layout/devn-mlb.link"))
mkdir -p objs
"${as[@]}" --isa=sh3e --no-pad-sections -o objs/slog.o "$QNX_SLOG/slog.s"
nic=("$GCC_2_95_3/gcc/xgcc" -B"$GCC_2_95_3/gcc/" -m4 -ml -fno-leading-underscore -nostdinc -I"$QNX_INCLUDE" \
    -D__QNX__ -D__QNXNTO__ -D__unix__ -D__ELF__ -D__SH__ -D__SH4__ -D__sh__ -D__LITTLEENDIAN__ \
    -O -fPIC -fdelayed-branch -S "$src/libdrvr/nic.c")
"${nic[@]}" -o objs/nic.s
"${nic[@]}" -fcall-used-pr -o objs/nic.leaf.s
python3 -I "$root/tools/ccsplice.py" objs/nic.s objs/nic.leaf.s nic_strtomac,nic_ether_mcast_valid
"${as[@]}" --isa=sh4 --no-pad-sections -o objs/nic.o objs/nic.s
for name in hwi_find_item hwi_find_tag hwi_off2tag __hwi_base __hwi_find_string; do
    "${as[@]}" --isa=sh3e --no-pad-sections -o objs/$name.o "$QNX_HWI/$name.s"
done
gcc=$GCC_3_4_4/gcc
for name in "${objects[@]}"; do
    case $name in libgcc|slog|nic|*hwi_*|@*) continue ;; esac
    "$gcc/xgcc" -B"$gcc/" -m4 -ml -fno-leading-underscore -nostdinc -I"$QNX_INCLUDE" \
        -D__LANGUAGE_C -D_LANGUAGE_C -D__QNX__ -D__QNXNTO__ -D__unix__ -D__unix -D__ELF__ -D__SH__ -D__SH4__ \
        -D__sh__ -D__LITTLEENDIAN__ -O2 -fPIC -fno-delayed-branch -fomit-frame-pointer -fno-regmove -I"$src" \
        -S -o objs/$name.s "$src/$name.c"
    "$root/tools/mergestr.py" objs/$name.s
    [ ! -d "$out/fw/park" ] || python3 -I "$root/tools/splicefn.py" objs/$name.s "$out/fw/park"
    python3 -I "$root/tools/strorder.py" objs/$name.s "$root/layout/devn-mlb.strings" "$out/fw/park"
    "${as[@]}" --isa=sh4 -o objs/$name.o objs/$name.s
done
python3 -I "$root/tools/linkso.py" --objects objs "$image" "$root/layout/devn-mlb.link" units
for name in "${objects[@]}"; do
    [ -s units/addsym-$name.txt ] || continue
    sh4-unknown-linux-gnu-objcopy $(cat units/addsym-$name.txt) objs/$name.o
    for a in $(sed 's/^--add-symbol=\([^=]*\)=.*/\1/' units/addsym-$name.txt); do
        for u in $(grep -l -w "$a" units/unit*.s); do
            printf '\t.hidden %s\n' "$a" >> "$u"
        done
    done
done
for u in units/unit*.s; do
    "${as[@]}" --isa=sh4 --no-pad-sections -o "${u%.s}.o" "$u"
done
sh4-unknown-linux-gnu-objcopy --remove-section .text --remove-section .bss units/unit0.o
inputs=(units/unit0.o)
i=1
for name in "${objects[@]}"; do
    case $name in
        libgcc) inputs+=(libgcc.a libc.so.2) ;;
        @*) ;;
        *) inputs+=(objs/$name.o) ;;
    esac
    inputs+=(units/unit$i.o)
    i=$((i + 1))
done

"$ld" -EL -m shlelf_nto -shared -Bsymbolic -soname devn-mlb.so -z now -z nocombreloc -o devn-mlb.elf \
    crti.o crtbegin.o "${inputs[@]}" crtend.o crtn.o
"$root/tools/qnx_info.py" --paddr 0x08d46000 --size 0xe000 --usage "$src/mlb.c" devn-mlb.elf devn-mlb.so \
    NAME=devn-mlb.so DATE=2007/07/20_09-03-39_UTC HOST=OEKAP84H USER=TLink PLABEL=PL_qnx_devn-mlb_07295A \
    QNX_VERSION=630 QNX_LABEL=RL_qnx_os_630SP2_PSP10_07252A GCC_VERSION=3.4.4 CPU=sh
