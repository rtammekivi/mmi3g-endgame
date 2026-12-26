#!/usr/bin/env bash
set -euo pipefail
root=$(cd "$(dirname "$0")/../.." && pwd)
. "$root/tools/fw.sh" "${2:?usage: build.sh <outdir> <firmware>}"
fw_place mnt/ifs-root/usr/sbin/eject-cd
libc=$root/layout/so/libc.so.2
src=$root/src/eject-cd
sdk=$("$root/tools/qnxsdk.sh")
out=${1:?usage: build.sh <outdir> <firmware>}
bu=$BINUTILS_2_16_1
ld=$BINUTILS_2_15/ld/ld-new
gcc295=$GCC_2_95_3/gcc
as=("$bu/gas/as-new" -little --no-pad-sections)
variant=(--defsym VARIANT_a=1 --defsym VARIANT_le=1 --defsym VARIANT_startup=1)
pic=(--defsym __PIC__=1)
rm -rf "$out"
mkdir -p "$out"
cd "$out"

sed '/^\t\.section \.note,/{N;d}' "$sdk/crt1.s" > crt1.s
"${as[@]}" "${variant[@]}" -o crt1.o crt1.s
sed '/^\t\.align\t5/d' "$sdk/crti.s" > crti.s
"${as[@]}" "${pic[@]}" "${variant[@]}" -o crti.o crti.s
sed '/__set_fpscr/d; /__dso_handle/d' "$sdk/crtbegin.s" > crtbegin.s
"${as[@]}" "${pic[@]}" "${variant[@]}" --defsym SHARED=1 -o crtbegin.o crtbegin.s
for name in crtend crtn; do
    "${as[@]}" "${pic[@]}" "${variant[@]}" -o $name.o "$sdk/$name.s"
done

"$root/tools/sostub.py" --sizes-from "$root/layout/eject-cd.imports" "$libc" libc.s > /dev/null
for name in _btext _etext _edata __bss_start _end; do
    printf '\t.global %s\n\t.type %s, @object\n' $name $name >> libc.s
done
"${as[@]}" -o libc.o libc.s
"$ld" -EL -m shlelf_nto -shared -soname libc.so.2 -o libc.so.2 libc.o

"$gcc295/xgcc" -B"$gcc295/" -m4 -ml -fno-leading-underscore -nostdinc -I"$QNX_INCLUDE" \
    -D__QNX__ -D__QNXNTO__ -D__SH__ -D__LITTLEENDIAN__ -D__unix__ -D__ELF__ -O1 -fdelayed-branch \
    -S -o eject-cd.s "$src/eject-cd.c"
"${as[@]}" --isa=sh4 -o eject-cd.o eject-cd.s

sed '/^  \.dynamic /d; s/\*(\.dynstr)/& . += 5;/; /^  \.sbss  /,/^  }/d; /_etext = /d
    s/^  \.fini  .*/  _etext = .;\n&/
    s/^  \.got  .*/&\n  .dynamic : { *(.dynamic) }\n  . = ADDR(.dynamic) + 0x88;/' \
    "$BINUTILS_2_15/ld/ldscripts/shlelf_nto.x" > eject-cd.lds
"$ld" -EL -m shlelf_nto -T eject-cd.lds -dynamic-linker /usr/lib/ldqnx.so.2 -z now -z nocombreloc --no-check-sections \
    -o eject-cd.elf crti.o crt1.o crtbegin.o eject-cd.o libc.so.2 crtend.o crtn.o
"$root/tools/ld_old_dynamic.py" eject-cd.elf exit:__set_fpscr
"$root/tools/qnx_info.py" --usemsg --paddr $fw_paddr --size $fw_size --note-size 0x64 --poke "$src/plt0.poke" eject-cd.elf eject-cd \
    NAME=eject-cd DATE=2003-11-13ZN13:07:28 PLABEL=PL_qnx_eject-cd_03464A AUTHOR=sbehnsen
