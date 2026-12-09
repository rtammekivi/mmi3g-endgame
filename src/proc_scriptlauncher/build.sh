#!/usr/bin/env bash
set -euo pipefail
root=$(cd "$(dirname "$0")/../.." && pwd)
libc=$root/layout/so/libc.so.2
original=$root/firmware/3gh-k0257/0257_6---5th_3_MU9308_ifs-root_41/mnt/ifs-root/bin/proc_scriptlauncher
src=$root/src/proc_scriptlauncher
sdk=$("$root/tools/qnxsdk.sh")
out=${1:?usage: build.sh <outdir>}
bu=$BINUTILS_2_16_1
ld=$bu/ld/ld-new
gcc344=$GCC_3_4_4/gcc
as=("$bu/gas/as-new" -little)
variant=(--defsym VARIANT_a=1 --defsym VARIANT_le=1 --defsym VARIANT_startup=1)
pic=(--defsym __PIC__=1)
rm -rf "$out"
mkdir -p "$out"
cd "$out"

add_abs() {
    sh4-unknown-linux-gnu-objcopy --add-symbol '*ABS*=0,local' "$@"
}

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
        add_abs "$name.o"
    fi
}
sdk_obj crt1 abs nonote "${variant[@]}"
sdk_obj crti - note "${pic[@]}" "${variant[@]}"
sdk_obj crtn - note "${pic[@]}" "${variant[@]}"
sdk_obj crtbegin abs note "${pic[@]}" "${variant[@]}"
sdk_obj crtend abs note "${pic[@]}" "${variant[@]}"
"${as[@]}" --isa=sh3e --defsym L_set_fpscr=1 -o _set_fpscr.o "$sdk/lib1funcs-3.4.s"
sh4-unknown-linux-gnu-objcopy --strip-symbol L_set_fpscr _set_fpscr.o
add_abs _set_fpscr.o
"$bu/binutils/ar" rc libgcc.a _set_fpscr.o
"$GCC_2_95_3/gcc/xgcc" -B"$GCC_2_95_3/gcc/" -m4 -ml -fno-leading-underscore -nostdinc -I"$QNX_INCLUDE" \
    -D__QNX__ -D__QNXNTO__ -D__unix__ -D__ELF__ -D__SH__ -D__SH4__ -D__sh__ -D__LITTLEENDIAN__ \
    -O2 -msmallpools -S -o slog.s "$QNX_SLOG/slog.c"
"${as[@]}" --isa=sh3e --no-pad-sections -o slog.o slog.s

"$root/tools/sostub.py" --sizes-from "$root/layout/so/sdk6.sizes" "$libc" libc.s > /dev/null
"${as[@]}" -o libc.o libc.s
"$ld" -EL -m shlelf_nto -shared -soname libc.so.2 -o libc.so.2 libc.o

python3 -I "$root/tools/parkgen.py" "$original" "$root/layout/proc_scriptlauncher.park" park
mapfile -t redef < <("$root/tools/gotorder.py" "$src/proc_scriptlauncher.bssorder")
units=(options decoder hblog main)
for name in "${units[@]}"; do
    "$gcc344/xgcc" -B"$gcc344/" -m4 -ml -fno-leading-underscore -O2 -fomit-frame-pointer \
        -I"$QNX_INCLUDE" -D__QNX__ -D__QNXNTO__ -D__SH__ -D__LITTLEENDIAN__ -D__unix__ \
        -D__ELF__ -S -o $name.s "$src/$name.c"
    python3 -I "$root/tools/splicefn.py" $name.s park
    "${as[@]}" --isa=sh3e -o $name.o $name.s
    sh4-unknown-linux-gnu-objcopy "${redef[@]}" $name.o
    add_abs $name.o
done

"$ld" -EL -m shlelf_nto -dynamic-linker /usr/lib/ldqnx.so.2 -z now -z nocombreloc -o proc_scriptlauncher.ld \
    crti.o crt1.o crtbegin.o "${units[@]/%/.o}" libgcc.a libc.so.2 slog.o crtend.o crtn.o
"$root/tools/qnx_info.py" --paddr 0x0d1ef000 --size 0x3e44 --pack --usage "$src/main.c" --crlf proc_scriptlauncher.ld proc_scriptlauncher \
    NAME=proc_scriptlauncher DATE=2008/01/11_07-38-06_UTC HOST=OEHHN014 USER=lkoslowski \
    PLABEL=PL_qnx_proc_scriptlauncher_08025A QNX_VERSION=630 QNX_LABEL=RL_qnx_os_630SP2_PSP10_07371A \
    GCC_VERSION=3.4.4 CPU=sh
