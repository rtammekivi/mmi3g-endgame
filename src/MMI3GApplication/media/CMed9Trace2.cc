/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

struct Self08790474 {
    char m_0[16];
    char *m_16;
};
extern const CHBTraceInfo trace08790474 __asm__("d_09cf8d54");
extern const char fmt08790474a[] __asm__("s_095f7254");
extern const char fmt08790474b[] __asm__("s_095f7284");
extern const char fmt08790474c[] __asm__("s_095f72b4");
void cb08790474(char *o, const int *v) __asm__("FUN_084590ec");
void f08790474(Self08790474 *self, const int *p) __asm__("FUN_08790474");

void f08790474(Self08790474 *self, const int *p)
{
    CHBTrace trace(&trace08790474);
    int a;
    int b;
    switch (*p) {
    case 0:
        a = 17;
        cb08790474(self->m_16, &a);
        trace.info(fmt08790474a);
        break;
    case 1:
        b = 18;
        cb08790474(self->m_16, &b);
        trace.info(fmt08790474b);
        break;
    default:
        trace.warning(fmt08790474c);
        break;
    }
}

extern const CHBTraceInfo trace08793b84 __asm__("d_09cf8e9c");
void c08793b84a(char *p) __asm__("FUN_0879364a");
void c08793b84b(char *p) __asm__("FUN_087cc8f4");
void c08793b84c(char *p) __asm__("FUN_087cd02e");
void c08793b84d(char *p) __asm__("FUN_087cd414");
void f08793b84(char *self) __asm__("FUN_08793b84");

void f08793b84(char *self)
{
    CHBTrace trace(&trace08793b84);
    void (*f)(char *) = c08793b84c;
    *(int *)(self + 0x534) = -1;
    c08793b84a(self + 0x2e4);
    c08793b84b(self + 0x15c);
    f(self + 0x2fc);
    f(self + 0x31c);
    c08793b84d(self + 0x33c);
    f(self + 0x3b8);
    f(self + 0x418);
    f(self + 0x478);
    f(self + 0x4d8);
}

struct Ctl08791580 {
    char m_0[8];
    char *m_8;
    char m_c[4];
    char *m_16;
};
struct Obj08791580 {
    char m_0[0x98];
    int m_98;
};
extern const CHBTraceInfo trace08791580 __asm__("d_09cf8c94");
extern const char fmt08791580a[] __asm__("s_095f7ffc");
extern const char fmt08791580b[] __asm__("s_095f8024");
int find08791580(char *list, char *q) __asm__("FUN_08791530");
void post08791580(char *o, int ev) __asm__("FUN_091832a8");
void f08791580(Ctl08791580 *self) __asm__("FUN_08791580");

void f08791580(Ctl08791580 *self)
{
    CHBTrace trace(&trace08791580);
    char *o = self->m_16;
    if (*(int *)(o + 0xfc + 16) == 2 && *(int *)(o + 0xfc + 24) == 2) {
        int idx = find08791580(o + 0x98, o + 0x98 - 24);
        if (idx >= 0) {
            trace.info(fmt08791580a, idx);
            char *t = self->m_8;
            ((void (**)(char *, int))(*(char **)t + 64))[5](t, idx);
            goto done;
        }
    }
    trace.info(fmt08791580b);
    post08791580(self->m_8, 0xc000000d);
done:;
}

struct T087af614 {
    int m_0;
    const int &v() const { return m_0; }
};
struct S087af614 {
    char m_0[48];
    char *m_48;
    char m_52[12];
    int m_64[10];
    int m_104;
};
extern const CHBTraceInfo trace087af614 __asm__("d_09cf9b30");
extern const char fmt087af614[] __asm__("s_09609bc4");
int c087af614a(S087af614 *self) __asm__("FUN_087ae70c");
int c087af614b(S087af614 *self) __asm__("FUN_087af2c0");
void c087af614c(S087af614 *self, int a) __asm__("FUN_087aea38");
void f087af614(S087af614 *self, int ev, const int *p) __asm__("FUN_087af614");

void f087af614(S087af614 *self, int ev, const int *p)
{
    CHBTrace trace(&trace087af614);
    if (ev == 1 && self->m_104 == 1) {
        trace.info(fmt087af614, p[0], p[1]);
        self->m_104 = 2;
        if (c087af614a(self) == 1 && c087af614b(self) != 3 && ((T087af614 *)(self->m_48 + 120))->v() != 11)
            c087af614c(self, 1);
    }
}
