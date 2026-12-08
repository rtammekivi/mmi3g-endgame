/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms:  _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */

void hbAssertFailed(int, const char *) __asm__("FUN_08084cfc");
extern const char file084176f8[] __asm__("s_0950bb94");
void f084176f8(char *self, int *a) __asm__("FUN_084176f8");
void f084176f8(char *self, int *a)
{
    char *p = *(char **)(self + 12);
    if (!p)
        hbAssertFailed(493, file084176f8);
    else
        (*(void (**)(char *, int))(*(char **)p + 100))(p, *a);
}
