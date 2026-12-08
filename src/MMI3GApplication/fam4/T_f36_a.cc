/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms:   _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */

void hbAssertFailed(int, const char *) __asm__("FUN_08084cfc");
extern const char file086b72d0[] __asm__("s_095c5dc4");
int fwd086b72d0(char *, char *, int, int, int) __asm__("FUN_0872c868");
int f086b72d0(char *self, int a, int b, int c) __asm__("FUN_086b72d0");
int f086b72d0(char *self, int a, int b, int c)
{
    char *p = *(char **)(self + 20);
    if (p)
        return fwd086b72d0(p, self, a, b, c);
    hbAssertFailed(1375, file086b72d0);
    return 0;
}

void hbAssertFailed(int, const char *) __asm__("FUN_08084cfc");
extern const char file086b7394[] __asm__("s_095c5dc4");
int fwd086b7394(char *, char *, int, int, int) __asm__("FUN_0872c7e4");
int f086b7394(char *self, int a, int b, int c) __asm__("FUN_086b7394");
int f086b7394(char *self, int a, int b, int c)
{
    char *p = *(char **)(self + 20);
    if (p)
        return fwd086b7394(p, self, a, b, c);
    hbAssertFailed(1439, file086b7394);
    return 0;
}
