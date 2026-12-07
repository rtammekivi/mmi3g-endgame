/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 */
#include "CHBTrace.h"
#include "CHBString.h"

extern const char sb74_0[] __asm__("s_097192bc");
extern const char sb74_1[] __asm__("s_097192c4");
extern const char sb74_2[] __asm__("s_097192d0");
extern const char sd8[] __asm__("s_097192d8");

CHBString f089b7b74(int v) __asm__("FUN_089b7b74");
CHBString f089b7b74(int v)
{
    switch (v) {
    case 0:
        return CHBString(sb74_0);
    case 1:
        return CHBString(sb74_1);
    case 2:
        return CHBString(sb74_2);
    default:
        return CHBString(sd8);
    }
}

extern const char sbec_1[] __asm__("s_097192e4");
extern const char sbec_2[] __asm__("s_097192ec");
extern const char sbec_3[] __asm__("s_097192fc");
extern const char sbec_4[] __asm__("s_09719308");
extern const char sbec_5[] __asm__("s_09719310");

CHBString f089b7bec(int v) __asm__("FUN_089b7bec");
CHBString f089b7bec(int v)
{
    switch (v) {
    case 1:
        return CHBString(sbec_1);
    case 2:
        return CHBString(sbec_2);
    case 3:
        return CHBString(sbec_3);
    case 4:
        return CHBString(sbec_4);
    case 5:
        return CHBString(sbec_5);
    default:
        return CHBString(sd8);
    }
}

extern const CHBTraceInfo tic7c __asm__("d_09d08940");
extern const char sc7c_0[] __asm__("s_09719320");
extern const char sc7c_1[] __asm__("s_09719334");
extern const char sc7c_2[] __asm__("s_09719348");
extern const char sc7c_3[] __asm__("s_0971935c");

void f089b7c7c(char *self, const unsigned *p) __asm__("FUN_089b7c7c");
void f089b7c7c(char *self, const unsigned *p)
{
    CHBTrace trace(&tic7c);
    switch (*p) {
    case 0:
        trace.info(sc7c_0);
        break;
    case 1:
        trace.info(sc7c_1);
        break;
    case 2:
        trace.info(sc7c_2);
        break;
    case 3:
        trace.info(sc7c_3);
        break;
    default:
        break;
    }
    char *sub = self + 20;
    (*(void (**)(char *, const unsigned *))(*(char **)sub + 40))(sub, p);
}

extern const CHBTraceInfo tid10 __asm__("d_09d088e0");
extern const char sd10[] __asm__("s_0971936c");
CHBString n089b7bec(int v) __asm__("FUN_089b7bec");

void f089b7d10(char *self, int v) __asm__("FUN_089b7d10");
void f089b7d10(char *self, int v)
{
    CHBTrace trace(&tid10);
    if (trace.isEnabled(64)) {
        CHBString s = n089b7bec(v);
        trace.debug(sd10, s.c_str());
    }
    *(int *)(self + 0xc4) = v;
}

extern const CHBTraceInfo tief8 __asm__("d_09d088f8");
extern const char sef8[] __asm__("s_097193ec");
char *a0904fc98(int p) __asm__("FUN_0904fc98");
int b089b77c0(char *p, int v) __asm__("FUN_089b77c0");
int c08c6d43a(char *p) __asm__("FUN_08c6d43a");
void d089b7d10(char *self, int v) __asm__("FUN_089b7d10");

void f089b7ef8(char *self) __asm__("FUN_089b7ef8");
void f089b7ef8(char *self)
{
    CHBTrace trace(&tief8);
    trace.info(sef8, *(int *)(self + 124 + 60));
    char *s = self + 0xbc;
    if (*(int *)(s + 8) == 2) {
        char *r = a0904fc98(*(int *)(s + 4));
        b089b77c0(r, 2);
        c08c6d43a(r);
        d089b7d10(self, 3);
    }
}

