/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms:  _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */

void hbAssertFailed(int, const char *) __asm__("FUN_08084cfc");
extern const char file0896a5e8[] __asm__("s_096ee290");
int g0896a5e8(char *, char *, int) __asm__("FUN_084c8c1c");
int f0896a5e8(char *self, int a) __asm__("FUN_0896a5e8");
int f0896a5e8(char *self, int a)
{
    char *p = *(char **)(self + 20);
    if (p)
        return g0896a5e8(p, self, a);
    hbAssertFailed(2313, file0896a5e8);
    return 0;
}
