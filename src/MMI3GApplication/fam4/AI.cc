/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms:    _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */

void hbAssertFailed(int, const char *) __asm__("FUN_08084cfc");
extern const char file086b3b94[] __asm__("s_095c58f8");
int g086b3b94(char *, char *, int, int) __asm__("FUN_086c2f08");
int f086b3b94(char *self, int a, int b) __asm__("FUN_086b3b94");
int f086b3b94(char *self, int a, int b)
{
    char *p = *(char **)(self + 20);
    if (p)
        return g086b3b94(p, self, a, b);
    hbAssertFailed(884, file086b3b94);
    return 0;
}

void hbAssertFailed(int, const char *) __asm__("FUN_08084cfc");
extern const char file086b3bd8[] __asm__("s_095c58f8");
int g086b3bd8(char *, char *, int, int) __asm__("FUN_086c2f74");
int f086b3bd8(char *self, int a, int b) __asm__("FUN_086b3bd8");
int f086b3bd8(char *self, int a, int b)
{
    char *p = *(char **)(self + 20);
    if (p)
        return g086b3bd8(p, self, a, b);
    hbAssertFailed(900, file086b3bd8);
    return 0;
}

void hbAssertFailed(int, const char *) __asm__("FUN_08084cfc");
extern const char file086b3c1c[] __asm__("s_095c58f8");
int g086b3c1c(char *, char *, int, int) __asm__("FUN_086c2fe0");
int f086b3c1c(char *self, int a, int b) __asm__("FUN_086b3c1c");
int f086b3c1c(char *self, int a, int b)
{
    char *p = *(char **)(self + 20);
    if (p)
        return g086b3c1c(p, self, a, b);
    hbAssertFailed(916, file086b3c1c);
    return 0;
}
