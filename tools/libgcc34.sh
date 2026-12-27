libgcc34() {
    local member=$1 base=$2 isa=$3 inc=$QNX_INCLUDE gcc=$GCC_3_4_4/gcc
    local flags=(-m4 -ml -fno-leading-underscore -nostdinc -I"$root/src/ndr/libgcc" -I"$GCC_3_4_4_SRC/gcc"
                 -I"$GCC_3_4_4_SRC/gcc/config" -I"$GCC_3_4_4_SRC/include" -isystem "$gcc/ginclude" -I"$inc"
                 -D__QNX__ -D__QNXNTO__ -D__unix__ -D__unix -D__ELF__ -D__SH__ -D__SH4__ -D__sh__ -D__LITTLEENDIAN__
                 -DIN_GCC -DIN_LIBGCC2 -D__GCC_FLOAT_NOT_NEEDED -Dinhibit_libc -O2 -fno-delayed-branch -fno-regmove -w)
    case $member in
        movstr_i4|sdivsi3_i4|udivsi3_i4|set_fpscr)
            printf '\t.set\tL_%s,1\n' "$member" | cat - "$("$root/tools/qnxsdk.sh")/lib1funcs-3.4.s" > "$base.s" ;;
        divdi) "$gcc/xgcc" -B"$gcc/" "${flags[@]}" -S -o "$base.s" "$GCC_3_3_QNX_SRC/gcc/config/sh/divdi.c" ;;
        *) "$gcc/xgcc" -B"$gcc/" "${flags[@]}" -DL_"$member" -S -o "$base.s" "$GCC_3_4_4_SRC/gcc/libgcc2.c" ;;
    esac
    "$BINUTILS_2_16_1/gas/as-new" -little --isa="$isa" --no-pad-sections -o "$base.o" "$base.s"
    sh4-unknown-linux-gnu-objcopy -R .comment -R .ident "$base.o"
}
