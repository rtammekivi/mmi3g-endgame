/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms:   _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */

int f0828b50c(char *p) __asm__("FUN_0828b50c");
int f0828b50c(char *p)
{
    int v = *(int *)(p + 1532);
    if (v == 13 || v == 14)
        return 1;
    return 0;
}

int f0828b558(char *p) __asm__("FUN_0828b558");
int f0828b558(char *p)
{
    int v = *(int *)(p + 1504);
    if (v == 9 || v == 10)
        return 1;
    return 0;
}
