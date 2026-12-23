#!/usr/bin/env bash
set -euo pipefail
root=$(cd "$(dirname "$0")/../.." && pwd)
. "$root/tools/fw.sh" "${2:?usage: build.sh <outdir> <firmware>}"
fw_place mnt/ifs-root/usr/bin/if-test
src=$root/src/if-test
sdk=$("$root/tools/qnxsdk.sh")
inc=$QNX_INCLUDE
out=${1:?usage: build.sh <outdir> <firmware>}
bu=$BINUTILS_2_16_1
as=("$bu/gas/as-new" -little)
ld=$BINUTILS_2_15/ld/ld-new
g34=$GCC_3_4_4/gcc
variant=(--defsym VARIANT_a=1 --defsym VARIANT_le=1 --defsym VARIANT_startup=1)
pic=(--defsym __PIC__=1)
qnxdefs=(-D__QNX__ -D__QNXNTO__ -D__unix__ -D__unix -D__ELF__ -D__SH__ -D__SH4__ -D__sh__ -D__LITTLEENDIAN__)

rm -rf "$out"
mkdir -p "$out"
cd "$out"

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
sdk_obj crti - note "${pic[@]}" "${variant[@]}" --defsym SHARED=1
sdk_obj crtn - note "${pic[@]}" "${variant[@]}" --defsym SHARED=1
sdk_obj crtbegin abs note "${pic[@]}" "${variant[@]}" --defsym SHARED=1
sdk_obj crtend abs note "${pic[@]}" "${variant[@]}" --defsym SHARED=1

for f in sdivsi3_i4 udivsi3_i4 set_fpscr; do
    "${as[@]}" --isa=sh4 --defsym L_$f=1 -o _$f.o "$sdk/lib1funcs-3.4.s"
    sh4-unknown-linux-gnu-objcopy --strip-symbol L_$f _$f.o
done
"$bu/binutils/ar" rc libgcc.a _sdivsi3_i4.o _udivsi3_i4.o _set_fpscr.o

stub() {
    local so=$1
    shift
    "${as[@]}" -o "$so.o" "$so.s" 2> /dev/null
    "$ld" -EL -m shlelf_nto -shared -soname "$so" "$@" -o "$so" "$so.o"
}
for so in libsocket.so.2 libc.so.2; do
    tac "$root/layout/so/$so" > "$so.spec"
    "$root/tools/sostub.py" --version-script "$so.map" "$so.spec" "$so.s" > /dev/null
done
printf '\t.data\n\t.hidden %s\n\t.long %s\n' _DYNAMIC{,} _GLOBAL_OFFSET_TABLE_{,} >> libsocket.so.2.s
stub libsocket.so.2 --version-script libsocket.so.2.map
stub libc.so.2

cat > empty.sed <<'EOF'
s/^/\t.section\t.rodata.str1.2,"aMS",@progbits,1\n/
s/\t\.align 2\n(\.LC[0-9]+:\n\t\.string\t"")/\t.section\t.rodata.str1.2,"aMS",@progbits,1\n\t.align 1\n\1\n\t.section\t.rodata.str1.4,"aMS",@progbits,1\n\t.subsection\t-1/g
EOF
objs=()
for name in main version tests vars; do
    read -ra flags < <(sed -n 's|^/\* cflags: \(.*\) \*/$|\1|p' "$src/$name.c")
    "$g34/xgcc" -B"$g34/" -m4a -ml -fno-leading-underscore -nostdinc -D__LANGUAGE_C -D_LANGUAGE_C -I"$inc" "${qnxdefs[@]}" \
        "${flags[@]}" -S -o "$name.s" "$src/$name.c"
    python3 "$root/tools/mergestr.py" "$name.s"
    sed -E -i -z -f empty.sed "$name.s"
    "${as[@]}" --isa=sh4a -o "$name.o" "$name.s"
    objs+=("$name.o")
done

"$ld" -EL -m shlelf_nto -dynamic-linker /usr/lib/ldqnx.so.2 -z now -z nocombreloc -o if-test.elf \
    crti.o crt1.o crtbegin.o "${objs[@]}" libsocket.so.2 libgcc.a libc.so.2 crtend.o crtn.o
python3 "$root/tools/qnx_info.py" --paddr $fw_paddr --size $fw_size --e-flags 0x11 --usage "$src/if-test.use" \
    if-test.elf if-test \
    NAME=if-test DATE=2007/06/05_09-07-31_UTC HOST=OEKAN238 USER=JFelleisen PLABEL=PL_qnx_if-test_07232A QNX_VERSION=632 QNX_LABEL=RL_qnx_os_632_PSP2b_06311A GCC_VERSION=3.4.4 CPU=sh
