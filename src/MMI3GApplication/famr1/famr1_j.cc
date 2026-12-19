/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms:   _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */

void f081138c8(char *p) __asm__("FUN_081138c8");
void f081138c8(char *p)
{
    if (*(int *)(p + 36) > 0)
        *(int *)(p + 64 + 32) = 1;
    else
        *(int *)(p + 64 + 32) = 0;
}

void f0815da7c(char *p) __asm__("FUN_0815da7c");
void f0815da7c(char *p)
{
    if (*(int *)(p + 36) > 0)
        *(int *)(p + 64 + 32) = 1;
    else
        *(int *)(p + 64 + 32) = 0;
}
