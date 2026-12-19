/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms:    _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */

int ok08131f20(char *p, int i, int k) __asm__("FUN_080849dc");
char *f08131f20(char *p, int i) __asm__("FUN_08131f20");
char *f08131f20(char *p, int i)
{
    if (!ok08131f20(p, i, 872))
        return p + 12;
    return *(char **)(p + 8) + i * 140;
}

int ok08132548(char *p, int i, int k) __asm__("FUN_080849dc");
char *f08132548(char *p, int i) __asm__("FUN_08132548");
char *f08132548(char *p, int i)
{
    if (!ok08132548(p, i, 872))
        return p + 12;
    return *(char **)(p + 8) + i * 368;
}

int ok085ad9d0(char *p, int i, int k) __asm__("FUN_080849dc");
char *f085ad9d0(char *p, int i) __asm__("FUN_085ad9d0");
char *f085ad9d0(char *p, int i)
{
    if (!ok085ad9d0(p, i, 851))
        return p + 12;
    return *(char **)(p + 8) + i * 184;
}
