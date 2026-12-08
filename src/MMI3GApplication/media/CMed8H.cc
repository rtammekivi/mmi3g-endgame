/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZdlPv=0x0807e414 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */

extern char v095f04a0[] __asm__("d_095f04a0");
extern char v095f0560[] __asm__("d_095f0560");
extern char v095f0574[] __asm__("d_095f0574");
extern char v095f0580[] __asm__("d_095f0580");
void *g08784190(void *p) __asm__("FUN_08784190");
void g08787952(void *p) __asm__("FUN_08787952");
void g087b6510(void *p) __asm__("FUN_087b6510");
void g08776d68(void *p) __asm__("FUN_08776d68");
void g08784d08(void *p) __asm__("FUN_08784d08");
void g0878ac0c(void *p) __asm__("FUN_0878ac0c");
void g08463194(void *p) __asm__("FUN_08463194");
void g087ad590(void *p) __asm__("FUN_087ad590");
void operator delete(void *p);

void f08784d48(char *self) __asm__("FUN_08784d48");
void f08784d48(char *self)
{
    char *a = self + 56;
    char *b = self + 32;
    *(char **)self = v095f04a0;
    *(char **)(self + 32) = v095f0560;
    *(char **)(self + 48) = v095f0574;
    *(char **)(self + 52) = v095f0580;
    g08787952(g08784190(a));
    g087b6510(self + 0x4f0);
    g08776d68(self + 0x4bc);
    g08784d08(self + 0x468);
    g0878ac0c(a);
    g08463194(b);
    g087ad590(self);
    operator delete(self);
}

#include "CHBTrace.h"

extern const CHBTraceInfo t0878fbec __asm__("d_09cf8dc0");
extern const char m0878fbec0[] __asm__("s_095f6d28");
extern const char m0878fbec3[] __asm__("s_095f6d58");
extern const char m0878fbec4[] __asm__("s_095f6d90");
extern const char m0878fbecd[] __asm__("s_095f6dc8");
int g0879e4ac(int *p) __asm__("FUN_0879e4ac");
void g084590ec(void *o, int *p) __asm__("FUN_084590ec");

void f0878fbec(char *self, int *p) __asm__("FUN_0878fbec");
void f0878fbec(char *self, int *p)
{
    CHBTrace trace(&t0878fbec);
    int l0, l1, l2;
    trace.info(m0878fbec0, g0879e4ac(p), *p);
    switch (*p) {
    case 0:
        l0 = 15;
        g084590ec(*(void **)(self + 16), &l0);
        break;
    case 1:
        l1 = 16;
        g084590ec(*(void **)(self + 16), &l1);
        break;
    case 2:
        l2 = 19;
        g084590ec(*(void **)(self + 16), &l2);
        break;
    case 3:
        trace.warning(m0878fbec3);
        break;
    case 4:
        trace.warning(m0878fbec4);
        break;
    default:
        trace.warning(m0878fbecd);
        break;
    }
}

extern const CHBTraceInfo t0878fe94 __asm__("d_09cf8da8");
extern const char m0878fe94a[] __asm__("s_095f700c");
extern const char m0878fe94b[] __asm__("s_095f703c");
int g08f757c8(int v) __asm__("FUN_08f757c8");

void f0878fe94(char *self, int *p) __asm__("FUN_0878fe94");
void f0878fe94(char *self, int *p)
{
    CHBTrace trace(&t0878fe94);
    int v = 0x80;
    switch (*p) {
    case 0:
        v = 1;
        break;
    case 1:
        v = 0;
        break;
    case 2:
        v = 9;
        break;
    case 3:
        v = 7;
        break;
    case 4:
        v = 8;
        break;
    case 5:
        v = 6;
        break;
    case 6:
        v = 5;
        break;
    case 8:
        v = 15;
        break;
    case 9:
        v = 16;
        break;
    }
    if (v != 0x80) {
        g084590ec(*(void **)(self + 16), &v);
        trace.info(m0878fe94a, g08f757c8(v));
    } else
        trace.warning(m0878fe94b);
}

extern const char g09cf8748[] __asm__("d_09cf8748");
extern const char g09cf8738[] __asm__("d_09cf8738");
extern char *g09a39cc4 __asm__("d_09a39cc4");
void rc807c07c(const char *a, const char *b, int *v) __asm__("FUN_0807c07c");
void k08784c44(void *o) __asm__("FUN_08784c44");
void k08784b88(void *o, int a) __asm__("FUN_08784b88");
void k08784bc8(void *o, int a) __asm__("FUN_08784bc8");

int f08784c68() __asm__("FUN_08784c68");
int f08784c68()
{
    int v;
    int flag = 0;
    rc807c07c(g09cf8748, g09cf8738, &v);
    if (v > 255)
        flag = 1;
    v = (unsigned char)v;
    if (g09a39cc4) {
        switch (v) {
        case 0:
            k08784c44(g09a39cc4);
            break;
        case 1:
            k08784b88(g09a39cc4, flag);
            break;
        case 2:
            k08784c44(g09a39cc4);
            k08784b88(g09a39cc4, flag);
            break;
        case 3:
            k08784bc8(g09a39cc4, flag);
            break;
        }
    }
    return 0;
}

extern const CHBTraceInfo t0877ef74 __asm__("d_09cf8648");
extern const char m0877ef74a[] __asm__("s_095edd00");
extern const char m0877ef74b[] __asm__("s_095edd3c");
void g0879e174(void *o, void *p) __asm__("FUN_0879e174");
typedef void (*Fn0877ef74)(void *, int *, int *);

void f0877ef74(char *self, int *p) __asm__("FUN_0877ef74");
void f0877ef74(char *self, int *p)
{
    CHBTrace trace(&t0877ef74);
    trace.info(m0877ef74a);
    g0879e174(self + 0x260, p);
    char *b = self + 0x8bc;
    int *c = (int *)(self + 0xd8);
    int st = *(int *)(b + 36);
    if (st == 3 && p[7] == (int)0xc0000000 && *c > 0) {
        trace.info(m0877ef74b);
        int one = 1;
        int arg = st;
        (*(Fn0877ef74 *)(*(char **)self + 0x108))(self, &arg, &one);
        *(int *)(b + 36) = 0;
    }
}

extern const char g09cf8110[] __asm__("d_09cf8110");
extern const char g09cf8100[] __asm__("d_09cf8100");
extern const char g09cf80f0[] __asm__("d_09cf80f0");
extern const char g09cf80e0[] __asm__("d_09cf80e0");
extern const char g09cf80d0[] __asm__("d_09cf80d0");
extern const char g09cf80c0[] __asm__("d_09cf80c0");
extern const char g09cf80b0[] __asm__("d_09cf80b0");
extern const char s095edec8[] __asm__("s_095edec8");
void *g08461f58(const char *s) __asm__("FUN_08461f58");
struct S0877f784 {
    int a, b, c, d, e;
};
void h0846253c(void *o, long long id, S0877f784 *s) __asm__("FUN_0846253c");

int f0877f784() __asm__("FUN_0877f784");
int f0877f784()
{
    S0877f784 s;
    int v0 = 0, v1 = 0, v2 = 0, v3 = 0, v4 = 0, v5 = 0;
    rc807c07c(g09cf8110, g09cf8100, &v0);
    rc807c07c(g09cf8110, g09cf80f0, &v1);
    rc807c07c(g09cf8110, g09cf80e0, &v2);
    rc807c07c(g09cf8110, g09cf80d0, &v3);
    rc807c07c(g09cf8110, g09cf80c0, &v4);
    rc807c07c(g09cf8110, g09cf80b0, &v5);
    void *o = g08461f58(s095edec8);
    s.a = v1;
    s.b = v2;
    s.c = v3;
    s.d = v4;
    s.e = v5;
    h0846253c(o, v0, &s);
    return 0;
}
