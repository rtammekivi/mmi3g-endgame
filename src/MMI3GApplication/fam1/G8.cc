/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms:  _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */

void hbAssertFailed(int, const char *, int) __asm__("FUN_08084cfc");
extern const char file084175a4[] __asm__("s_0950bb94");
void f084175a4(char *self, int a) __asm__("FUN_084175a4");
void f084175a4(char *self, int a)
{
    char *p = *(char **)(self + 12);
    if (!p)
        hbAssertFailed(445, file084175a4, a);
    else
        (*(void (**)(char *, int))(*(char **)p + 120))(p, *(int *)(self + 4));
}
