/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBClientBase.h"
#include "CHBTrace.h"

void base08920a50(char *) __asm__("FUN_08953b10");
void subA08920a50(char *) __asm__("FUN_09175c54");
void subB08920a50(char *) __asm__("FUN_09178484");
char *proxyA08920a50(const char *) __asm__("FUN_091755a4");
char *proxyB08920a50(const char *) __asm__("FUN_0917792c");
void init08920a50(char *) __asm__("FUN_089209ec");
extern char vt08920a50[] __asm__("d_096ce9e8");
extern char vtB08920a50[] __asm__("d_096cea28");
extern char vtC08920a50[] __asm__("d_096cea3c");
extern const char sA08920a50[] __asm__("s_096cea48");
extern const char sB08920a50[] __asm__("s_096cea54");
extern const char sC08920a50[] __asm__("s_096ceaac");
extern const char sD08920a50[] __asm__("s_096cead0");
extern const CHBTraceInfo i08920a50 __asm__("d_09d04294");

void f08920a50(char *self) __asm__("FUN_08920a50");
void f08920a50(char *self)
{
    base08920a50(self);
    subA08920a50(self + 100);
    subB08920a50(self + 116);
    char *a = self + 100;
    char *b = self + 116;
    *(char **)self = vt08920a50;
    *(char **)a = vtB08920a50;
    *(char **)b = vtC08920a50;
    b += 8;
    *(char **)(b + 8) = proxyA08920a50(sA08920a50);
    *(char **)(b + 12) = proxyB08920a50(sA08920a50);
    CHBTrace t(&i08920a50);
    if (*(char **)(b + 8) == 0)
        t.error(sB08920a50);
    if (*(char **)(b + 8) == 0)
        hbAssertFailed(73, sC08920a50);
    if (*(char **)(b + 12) == 0)
        t.error(sD08920a50);
    if (*(char **)(b + 12) == 0)
        hbAssertFailed(78, sC08920a50);
    init08920a50(self);
}

void base08929fa8(char *) __asm__("FUN_08953b10");
void subA08929fa8(char *) __asm__("FUN_0808adb8");
void subB08929fa8(char *) __asm__("FUN_08de84b8");
char *proxyA08929fa8(const char *) __asm__("FUN_08089fc0");
char *proxyB08929fa8(const char *) __asm__("FUN_08de7b48");
void init08929fa8(char *) __asm__("FUN_08929f84");
extern char vt08929fa8[] __asm__("d_096d4c50");
extern char vtB08929fa8[] __asm__("d_096d4c90");
extern char vtC08929fa8[] __asm__("d_096d4ca4");
extern const char sA08929fa8[] __asm__("s_096d4cb0");
extern const char sB08929fa8[] __asm__("s_096d4cc4");
extern const char sC08929fa8[] __asm__("s_096d4cd4");
extern const char sD08929fa8[] __asm__("s_096d4d30");
extern const char sE08929fa8[] __asm__("s_096d4d54");
extern const CHBTraceInfo i08929fa8 __asm__("d_09d044b0");

void f08929fa8(char *self) __asm__("FUN_08929fa8");
void f08929fa8(char *self)
{
    base08929fa8(self);
    subA08929fa8(self + 100);
    subB08929fa8(self + 116);
    char *a = self + 100;
    char *b = self + 116;
    *(char **)self = vt08929fa8;
    *(char **)a = vtB08929fa8;
    *(char **)b = vtC08929fa8;
    b += 8;
    *(char **)(b + 8) = proxyA08929fa8(sA08929fa8);
    *(char **)(b + 12) = proxyB08929fa8(sB08929fa8);
    CHBTrace t(&i08929fa8);
    if (*(char **)(b + 8) == 0)
        t.error(sC08929fa8);
    if (*(char **)(b + 8) == 0)
        hbAssertFailed(69, sD08929fa8);
    if (*(char **)(b + 12) == 0)
        t.error(sE08929fa8);
    if (*(char **)(b + 12) == 0)
        hbAssertFailed(74, sD08929fa8);
    init08929fa8(self);
}

void base08929a74(char *) __asm__("FUN_08953b10");
void sub08929a74(char *) __asm__("FUN_0919ad04");
char *proxy08929a74(const char *) __asm__("FUN_0919a5c8");
void init08929a74(char *) __asm__("FUN_08929a1c");
extern char vt08929a74[] __asm__("d_096d479c");
extern char vtB08929a74[] __asm__("d_096d47d8");
extern const char sA08929a74[] __asm__("s_096d47e4");
extern const char sB08929a74[] __asm__("s_096d47f8");
extern const char sC08929a74[] __asm__("s_096d4820");
extern const char sD08929a74[] __asm__("s_096d487c");
extern const CHBTraceInfo i08929a74 __asm__("d_09d04480");

void f08929a74(char *self) __asm__("FUN_08929a74");
void f08929a74(char *self)
{
    base08929a74(self);
    char *a = self + 100;
    sub08929a74(a);
    *(char **)self = vt08929a74;
    *(char **)a = vtB08929a74;
    char *b = a - 36;
    *(char **)(b + 52) = proxy08929a74(sA08929a74);
    CHBTrace t(&i08929a74);
    if (*(char **)(b + 52) == 0)
        hbAssertFailed(55, sB08929a74);
    if (*(char **)(b + 52) != 0) {
        t.error(sC08929a74);
        init08929a74(self);
    } else {
        t.error(sD08929a74);
    }
}

void base08922504(char *) __asm__("FUN_08953b10");
void sub08922504(char *) __asm__("FUN_0872cff8");
char *proxy08922504(const char *) __asm__("FUN_0872ba88");
void init08922504(char *) __asm__("FUN_089224b8");
extern char vt08922504[] __asm__("d_096cf99c");
extern char vtB08922504[] __asm__("d_096cf9d8");
extern const char sA08922504[] __asm__("s_096cfa08");
extern const char sB08922504[] __asm__("s_096cfa24");
extern const char sC08922504[] __asm__("s_096cf9e4");
extern const CHBTraceInfo i08922504 __asm__("d_09d042d0");

void f08922504(char *self) __asm__("FUN_08922504");
void f08922504(char *self)
{
    base08922504(self);
    char *a = self + 100;
    sub08922504(a);
    *(char **)self = vt08922504;
    *(char **)a = vtB08922504;
    char *b = a - 36;
    *(char **)(b + 52) = proxy08922504(sA08922504);
    *(int *)(b + 56) = 0;
    *(int *)(b + 60) = 0;
    CHBTrace t(&i08922504);
    if (*(char **)(b + 52) == 0)
        t.error(sB08922504);
    if (*(char **)(b + 52) == 0)
        hbAssertFailed(65, sC08922504);
    init08922504(self);
}

void base0892ac38(char *) __asm__("FUN_08953b10");
void subA0892ac38(char *) __asm__("FUN_0871c598");
void subB0892ac38(char *) __asm__("FUN_091a3c20");
char *proxyA0892ac38(int) __asm__("FUN_0871b794");
char *proxyB0892ac38(int) __asm__("FUN_091a3598");
void init0892ac38(char *) __asm__("FUN_0892ab6c");
extern char vt0892ac38[] __asm__("d_096d5430");
extern char vtB0892ac38[] __asm__("d_096d5470");
extern char vtC0892ac38[] __asm__("d_096d5484");
extern int gA0892ac38 __asm__("d_09a50358");
extern int gB0892ac38 __asm__("d_09a50354");
extern int gC0892ac38 __asm__("d_09a5035c");
extern const char sA0892ac38[] __asm__("s_096d5508");
extern const char sB0892ac38[] __asm__("s_096d552c");
extern const CHBTraceInfo i0892ac38 __asm__("d_09d04504");

void f0892ac38(char *self) __asm__("FUN_0892ac38");
void f0892ac38(char *self)
{
    base0892ac38(self);
    subA0892ac38(self + 100);
    subB0892ac38(self + 116);
    char *a = self + 100;
    char *b = self + 116;
    *(char **)self = vt0892ac38;
    *(char **)a = vtB0892ac38;
    a += 24;
    *(char **)b = vtC0892ac38;
    *(char **)(a + 8) = proxyA0892ac38(gA0892ac38);
    *(char **)(a + 12) = proxyB0892ac38(gA0892ac38);
    CHBTrace t(&i0892ac38);
    if (*(char **)(a + 8) == 0)
        t.error(sA0892ac38, gB0892ac38, gC0892ac38);
    if (*(char **)(a + 12) == 0)
        t.error(sB0892ac38, gB0892ac38, gC0892ac38);
    init0892ac38(self);
}

void base08922f84(char *) __asm__("FUN_08953b10");
void sub08922f84(char *) __asm__("FUN_085f3cac");
char *get08922f84(const char *) __asm__("FUN_085f3588");
void init08922f84(char *) __asm__("FUN_08922f38");
extern char vt08922f84[] __asm__("d_096d007c");
extern char vtB08922f84[] __asm__("d_096d00b8");
extern const char sA08922f84[] __asm__("s_096d00f0");
extern const char sB08922f84[] __asm__("s_096d0104");
extern const char sC08922f84[] __asm__("s_096d0118");
extern const char sD08922f84[] __asm__("s_096d012c");
extern const char sE08922f84[] __asm__("s_096d00c4");
extern const char sF08922f84[] __asm__("s_096d0188");
extern const char sG08922f84[] __asm__("s_096d01e4");
extern const CHBTraceInfo i08922f84 __asm__("d_09d0430c");

void f08922f84(char *self) __asm__("FUN_08922f84");
void f08922f84(char *self)
{
    base08922f84(self);
    char *a = self + 100;
    sub08922f84(a);
    *(char **)self = vt08922f84;
    *(char **)a = vtB08922f84;
    char *b = self + 64;
    *(char **)(b + 52) = get08922f84(sA08922f84);
    *(char **)(b + 56) = get08922f84(sB08922f84);
    *(char **)(b + 60) = get08922f84(sC08922f84);
    CHBTrace t(&i08922f84);
    if (*(char **)(b + 52) == 0)
        t.error(sD08922f84);
    if (*(char **)(b + 52) == 0)
        hbAssertFailed(66, sE08922f84);
    if (*(char **)(b + 56) == 0)
        t.error(sF08922f84);
    if (*(char **)(b + 56) == 0)
        hbAssertFailed(72, sE08922f84);
    if (*(char **)(b + 60) == 0)
        t.error(sG08922f84);
    if (*(char **)(b + 60) == 0)
        hbAssertFailed(78, sE08922f84);
    init08922f84(self);
}

void base0892e248(char *) __asm__("FUN_08953b10");
void subA0892e248(char *) __asm__("FUN_0844d5b4");
void subB0892e248(char *) __asm__("FUN_0844aa00");
char *proxyA0892e248(const char *) __asm__("FUN_0844cbe8");
char *proxyB0892e248(const char *) __asm__("FUN_0844a09c");
char *proxyC0892e248(const char *) __asm__("FUN_0912935c");
void init0892e248(char *) __asm__("FUN_0892e204");
extern char vt0892e248[] __asm__("d_096d5e7c");
extern char vtB0892e248[] __asm__("d_096d5ebc");
extern char vtC0892e248[] __asm__("d_096d5ed0");
extern const char sA0892e248[] __asm__("s_096d5edc");
extern const char sB0892e248[] __asm__("s_096d5eec");
extern const char sC0892e248[] __asm__("s_096d5f04");
extern const char sD0892e248[] __asm__("s_096d5f1c");
extern const char sE0892e248[] __asm__("s_096d5f68");
extern const char sF0892e248[] __asm__("s_096d5f8c");
extern const char sG0892e248[] __asm__("s_096d5fe0");
extern const CHBTraceInfo i0892e248 __asm__("d_09d045c4");

void f0892e248(char *self) __asm__("FUN_0892e248");
void f0892e248(char *self)
{
    base0892e248(self);
    subA0892e248(self + 100);
    subB0892e248(self + 116);
    char *a = self + 100;
    char *b = self + 116;
    *(char **)self = vt0892e248;
    *(char **)a = vtB0892e248;
    *(char **)b = vtC0892e248;
    b += 8;
    *(char **)(b + 8) = proxyA0892e248(sA0892e248);
    *(char **)(b + 12) = proxyB0892e248(sB0892e248);
    *(char **)(b + 16) = proxyC0892e248(sC0892e248);
    CHBTrace t(&i0892e248);
    if (*(char **)(b + 8) == 0)
        t.error(sD0892e248);
    if (*(char **)(b + 8) == 0)
        hbAssertFailed(71, sE0892e248);
    if (*(char **)(b + 12) == 0)
        t.error(sF0892e248);
    if (*(char **)(b + 12) == 0)
        hbAssertFailed(77, sE0892e248);
    if (*(char **)(b + 16) == 0)
        t.error(sG0892e248);
    if (*(char **)(b + 16) == 0)
        hbAssertFailed(83, sE0892e248);
    init0892e248(self);
}

void base0892f5f4(char *) __asm__("FUN_08953b10");
void subA0892f5f4(char *) __asm__("FUN_0913a1e8");
void subB0892f5f4(char *) __asm__("FUN_09136e8c");
void subC0892f5f4(char *) __asm__("FUN_08fb3d80");
char *proxyA0892f5f4(const char *) __asm__("FUN_09139758");
char *proxyB0892f5f4(const char *) __asm__("FUN_09135d60");
char *proxyC0892f5f4(const char *) __asm__("FUN_08fb28f4");
void init0892f5f4(char *) __asm__("FUN_0892f56c");
extern char vt0892f5f4[] __asm__("d_096d68e4");
extern char vtB0892f5f4[] __asm__("d_096d6928");
extern char vtC0892f5f4[] __asm__("d_096d693c");
extern char vtD0892f5f4[] __asm__("d_096d6950");
extern const char sA0892f5f4[] __asm__("s_096d6984");
extern const char sB0892f5f4[] __asm__("s_096d6998");
extern const char sC0892f5f4[] __asm__("s_096d69ac");
extern const char sD0892f5f4[] __asm__("s_096d695c");
extern const char sE0892f5f4[] __asm__("s_096d6a04");
extern const char sF0892f5f4[] __asm__("s_096d6a5c");
extern const CHBTraceInfo i0892f5f4 __asm__("d_09d0460c");

void f0892f5f4(char *self) __asm__("FUN_0892f5f4");
void f0892f5f4(char *self)
{
    base0892f5f4(self);
    subA0892f5f4(self + 100);
    subB0892f5f4(self + 116);
    subC0892f5f4(self + 132);
    char *a = self + 100;
    char *b = self + 116;
    char *c = self + 132;
    *(char **)self = vt0892f5f4;
    *(char **)a = vtB0892f5f4;
    *(char **)b = vtC0892f5f4;
    *(char **)c = vtD0892f5f4;
    c -= 8;
    *(char **)(c + 24) = proxyA0892f5f4(sA0892f5f4);
    *(char **)(c + 28) = proxyB0892f5f4(sA0892f5f4);
    *(char **)(c + 32) = proxyC0892f5f4(sB0892f5f4);
    *(int *)(c + 36) = 0;
    *(int *)(c + 40) = 0;
    CHBTrace t(&i0892f5f4);
    if (*(char **)(c + 24) == 0)
        t.error(sC0892f5f4);
    if (*(char **)(c + 24) == 0)
        hbAssertFailed(61, sD0892f5f4);
    if (*(char **)(c + 28) == 0)
        t.error(sE0892f5f4);
    if (*(char **)(c + 28) == 0)
        hbAssertFailed(67, sD0892f5f4);
    if (*(char **)(c + 32) == 0)
        t.error(sF0892f5f4);
    if (*(char **)(c + 32) == 0)
        hbAssertFailed(73, sD0892f5f4);
    init0892f5f4(self);
}
