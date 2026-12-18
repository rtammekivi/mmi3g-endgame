/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms:   _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */

void g0905871c(int *, int *) __asm__("FUN_0856026a");
void f0905871c(int *d, int *s) __asm__("FUN_0905871c");
void f0905871c(int *d, int *s)
{
    int v = *s++;
    *d = v;
    g0905871c(d + 1, s);
}

void g090587dc(int *, int *) __asm__("FUN_090585cc");
void f090587dc(int *d, int *s) __asm__("FUN_090587dc");
void f090587dc(int *d, int *s)
{
    int v = *s++;
    *d = v;
    g090587dc(d + 1, s);
}
