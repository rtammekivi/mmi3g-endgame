#!/usr/bin/env bash
set -euo pipefail
root=$(cd "$(dirname "$0")/../.." && pwd)
. "$root/tools/fw.sh" "${2:?usage: build.sh <outdir> <firmware>}"
original=$root/firmware/${FW_TREE}efs-system_41/usr/bin/ircCtrl
units=$root/layout/ircCtrl.units
src=$root/src/ircCtrl
sdk=$("$root/tools/qnxsdk.sh")
out=${1:?usage: build.sh <outdir> <firmware>}
bu=$BINUTILS_2_16_1
gcc344=$GCC_3_4_4/gcc
gcc344cxx=$GCC_3_4_4_SJLJ/gcc
gcc33=$GCC_3_3_QNX/gcc
as=("$bu/gas/as-new" -little)
ld=$bu/ld/ld-new
qnxdefs=(-D__QNX__ -D__QNXNTO__ -D__unix__ -D__unix -D__ELF__ -D__SH__ -D__SH4__ -D__sh__ -D__LITTLEENDIAN__)
inc=$QNX_INCLUDE

rm -rf "$out"
mkdir -p "$out/units"
cd "$out"

variant=(--defsym VARIANT_a=1 --defsym VARIANT_le=1 --defsym VARIANT_startup=1)
pic=(--defsym __PIC__=1 --defsym __pic__=1)
sdk_obj() {
    local name=$1 abs=$2
    shift 2
    sed -e '/^\t\.section \.note,/{N;d}' -e 's|/home/osbuild/|/home/oscomp/|' \
        -e '/^\t\.\(global\|hidden\)\t__\(dso_handle\|set_fpscr\)$/d' "$sdk/$name.s" > "$name.s"
    "${as[@]}" "$@" -o "$name.o" "$name.s"
    sh4-unknown-linux-gnu-objcopy --strip-symbol SHARED "$name.o"
    if [ "$abs" = abs ]; then
        sh4-unknown-linux-gnu-objcopy --add-symbol '*ABS*=0,local' "$name.o"
    fi
}
sdk_obj crt1 abs "${variant[@]}"
sdk_obj crti - "${pic[@]}" "${variant[@]}" --defsym SHARED=1
sdk_obj crtn - "${pic[@]}" "${variant[@]}" --defsym SHARED=1
sdk_obj crtbegin abs "${pic[@]}" "${variant[@]}" --defsym SHARED=1
sdk_obj crtend abs "${pic[@]}" "${variant[@]}" --defsym SHARED=1

runtime=()
"$gcc33/xgcc" -B"$gcc33/" -m4 -ml -fno-leading-underscore "${qnxdefs[@]}" -nostdinc -nostdinc++ -I"$root/src/ndr/supc++" \
    -I"$GCC_3_3_QNX_SRC/libstdc++-v3/libsupc++" -I"$gcc33/include" -I"$inc/cpp/c" -I"$inc/cpp" -I"$inc" \
    -O2 -fno-delayed-branch -fPIC -S -o pure.s "$GCC_3_3_QNX_SRC/libstdc++-v3/libsupc++/pure.cc"
"${as[@]}" --isa=sh4 -o pure.o pure.s
sh4-unknown-linux-gnu-objcopy -W __cxa_pure_virtual pure.o
for f in movstr_i4 sdivsi3_i4 udivsi3_i4 set_fpscr; do
    "${as[@]}" --isa=sh4 --defsym L_$f=1 -o _$f.o "$sdk/lib1funcs-3.4.s"
    runtime+=(_$f.o)
done
lgflags=(-m4 -ml -fno-leading-underscore -nostdinc -I"$root/src/ndr/libgcc" -I"$GCC_3_4_4_SRC/gcc"
         -I"$GCC_3_4_4_SRC/gcc/config" -I"$GCC_3_4_4_SRC/include" -isystem "$gcc344/ginclude" -I"$inc" "${qnxdefs[@]}"
         -DIN_GCC -DIN_LIBGCC2 -D__GCC_FLOAT_NOT_NEEDED -Dinhibit_libc -O2 -fno-delayed-branch -fno-regmove -w)
"$gcc344/xgcc" -B"$gcc344/" "${lgflags[@]}" -S -o divdi.s "$GCC_3_3_QNX_SRC/gcc/config/sh/divdi.c"
"${as[@]}" --isa=sh4 -o divdi.o divdi.s
runtime+=(divdi.o)
for f in udivmoddi4 clz; do
    "$gcc344/xgcc" -B"$gcc344/" "${lgflags[@]}" -DL_$f -S -o _$f.s "$GCC_3_4_4_SRC/gcc/libgcc2.c"
    "${as[@]}" --isa=sh4 -o _$f.o _$f.s
    runtime+=(_$f.o)
done
"${as[@]}" --isa=sh4 -o slog.o "$sdk/slog-1.17-nopic.s"

for so in libsocket.so.2 libecpp-ne.so.4 libc.so.2; do
    tac "$root/layout/so/$so" > "$so.txt"
    "$root/tools/sostub.py" --sizes-from "$root/layout/so/sdk2.sizes" "$so.txt" "$so.s" > /dev/null
    if [ "$so" = libsocket.so.2 ]; then
        printf '\t.hidden _DYNAMIC\n\t.data\n\t.long _DYNAMIC\n' >> "$so.s"
    fi
    "${as[@]}" -o "$so.o" "$so.s" 2> /dev/null
    "$ld" -EL -m shlelf_nto -shared -soname "$so" -o "$so" "$so.o"
done

flags=(-Os -finline-limit=47 -ffunction-sections -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-builtin -fcheck-new
       -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-zero-initialized-in-bss)
unit() {
    local name=$1 base=${1%.cpp} path compiled=()
    path=$(find "$src" -name "$name")
    if [ -n "$path" ]; then
        "$gcc344cxx/xgcc" -B"$gcc344cxx/" -m4 -ml -fno-leading-underscore "${qnxdefs[@]}" -DHB_SOURCE_FILE="\"$name\"" \
            -nostdinc -nostdinc++ -I"$src" \
            -I"$inc/cpp/c" -I"$inc/cpp" -I"$inc" "${flags[@]}" -S -o "$base.s" "$path"
        compiled=("$base.s")
    fi
    python3 -I "$root/tools/symunit.py" "$original" "$units" "$name" "${compiled[@]}" -o "units/$base.s"
    "${as[@]}" --isa=sh4 --no-pad-sections -o "units/$base.o" "units/$base.s"
}
names=($(sed '/^#/d; /^end /d; s/ .*//' "$units"))
jobs=${BUILD_JOBS:-$(nproc)}
for ((j = 0; j < jobs; j++)); do
    for ((i = j; i < ${#names[@]}; i += jobs)); do
        unit "${names[i]}"
    done &
    pids[j]=$!
done
for p in "${pids[@]}"; do
    wait "$p"
done

objects=("${names[@]/#/units/}")
"$ld" -EL -m shlelf_nto -dynamic-linker /usr/lib/ldqnx.so.2 -z now -z nocombreloc --gc-sections -o ircCtrl.elf \
    crt1.o crti.o crtbegin.o "${objects[@]/%.cpp/.o}" libsocket.so.2 pure.o libecpp-ne.so.4 "${runtime[@]}" libc.so.2 slog.o \
    crtend.o crtn.o
python3 -I "$root/tools/elftail.py" ircCtrl.elf "$original" ircCtrl
