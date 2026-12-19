/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms:   _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */

int f0828b52c(char *p) __asm__("FUN_0828b52c");
int f0828b52c(char *p)
{
    switch (*(int *)(p + 1504)) {
    case 12:
    case 13:
    case 16:
    case 19:
    case 28:
    case 29:
    case 30:
        return 1;
    }
    return 0;
}

int f0828b578(char *p) __asm__("FUN_0828b578");
int f0828b578(char *p)
{
    switch (*(int *)(p + 1504)) {
    case 8:
    case 14:
    case 15:
    case 20:
    case 21:
        return 1;
    }
    return 0;
}
