/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms:    _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */

void hbAssertFailed(int, const char *) __asm__("FUN_08084cfc");
extern const char file086230a4[] __asm__("s_095a86dc");
void sub086230a4(char *, int) __asm__("FUN_08632938");
void f086230a4(char *self, int a) __asm__("FUN_086230a4");
void f086230a4(char *self, int a)
{
    sub086230a4(self + 20, a);
    char *s = self + 124;
    if (!*(char **)(s + 32))
        hbAssertFailed(172, file086230a4);
    char *p = *(char **)(s + 32);
    (*(void (**)(char *, int))(*(char **)p + 28))(p, a);
}

void hbAssertFailed(int, const char *) __asm__("FUN_08084cfc");
extern const char file0862328c[] __asm__("s_095a86dc");
void sub0862328c(char *, int) __asm__("FUN_08632aac");
void f0862328c(char *self, int a) __asm__("FUN_0862328c");
void f0862328c(char *self, int a)
{
    sub0862328c(self + 20, a);
    char *s = self + 124;
    if (!*(char **)(s + 32))
        hbAssertFailed(232, file0862328c);
    char *p = *(char **)(s + 32);
    (*(void (**)(char *, int))(*(char **)p + 52))(p, a);
}

void hbAssertFailed(int, const char *) __asm__("FUN_08084cfc");
extern const char file08623310[] __asm__("s_095a86dc");
void sub08623310(char *, int) __asm__("FUN_08632b30");
void f08623310(char *self, int a) __asm__("FUN_08623310");
void f08623310(char *self, int a)
{
    sub08623310(self + 20, a);
    char *s = self + 124;
    if (!*(char **)(s + 32))
        hbAssertFailed(252, file08623310);
    char *p = *(char **)(s + 32);
    (*(void (**)(char *, int))(*(char **)p + 60))(p, a);
}
