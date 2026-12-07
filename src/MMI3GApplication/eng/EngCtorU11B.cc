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
