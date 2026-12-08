/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms:     _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */

void hbAssertFailed(int, const char *) __asm__("FUN_08084cfc");
extern const char file08560768[] __asm__("s_0955dd90");
void fwd08560768(char *, int, int, int, int) __asm__("FUN_08dcafc0");
void f08560768(char *self, int a, int b, int c, int e) __asm__("FUN_08560768");
void f08560768(char *self, int a, int b, int c, int e)
{
    char *p = *(char **)(self + 20);
    if (!p)
        hbAssertFailed(2413, file08560768);
    else
        fwd08560768(p, a, b, c, e);
}

void hbAssertFailed(int, const char *) __asm__("FUN_08084cfc");
extern const char file0856083c[] __asm__("s_0955dd90");
void fwd0856083c(char *, int, int, int, int) __asm__("FUN_08dcb050");
void f0856083c(char *self, int a, int b, int c, int e) __asm__("FUN_0856083c");
void f0856083c(char *self, int a, int b, int c, int e)
{
    char *p = *(char **)(self + 20);
    if (!p)
        hbAssertFailed(2539, file0856083c);
    else
        fwd0856083c(p, a, b, c, e);
}

void hbAssertFailed(int, const char *) __asm__("FUN_08084cfc");
extern const char file08588ed8[] __asm__("s_0956e7ec");
void fwd08588ed8(char *, int, int, int, int) __asm__("FUN_086083d0");
void f08588ed8(char *self, int a, int b, int c, int e) __asm__("FUN_08588ed8");
void f08588ed8(char *self, int a, int b, int c, int e)
{
    char *p = *(char **)(self + 20);
    if (!p)
        hbAssertFailed(299, file08588ed8);
    else
        fwd08588ed8(p, a, b, c, e);
}

void hbAssertFailed(int, const char *) __asm__("FUN_08084cfc");
extern const char file08588fe0[] __asm__("s_0956e7ec");
void fwd08588fe0(char *, int, int, int, int) __asm__("FUN_08719684");
void f08588fe0(char *self, int a, int b, int c, int e) __asm__("FUN_08588fe0");
void f08588fe0(char *self, int a, int b, int c, int e)
{
    char *p = *(char **)(self + 20);
    if (!p)
        hbAssertFailed(522, file08588fe0);
    else
        fwd08588fe0(p, a, b, c, e);
}
