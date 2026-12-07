/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

struct S085d6170 {
    int m_0;
    int m_4;
    int m_8;
    int m_c;
    int m_10;
};

int sub080641d0(int *d, const int *s) __asm__("FUN_080641d0");
S085d6170 *f085d6170(S085d6170 *d, const S085d6170 &s) __asm__("FUN_085d6170");

S085d6170 *f085d6170(S085d6170 *d, const S085d6170 &s)
{
    d->m_0 = s.m_0;
    d->m_4 = s.m_4;
    d->m_8 = s.m_8;
    sub080641d0(&d->m_c, &s.m_c);
    d->m_10 = s.m_10;
    return d;
}

extern const CHBTraceInfo trace085d1c34 __asm__("d_09ce17e0");
void *opNew085d1c34(unsigned n) __asm__("FUN_0807e738");
void ctor085d1c34(void *p) __asm__("FUN_085d1c10");
void *f085d1c34() __asm__("FUN_085d1c34");

void *f085d1c34()
{
    CHBTrace trace(&trace085d1c34);
    void *p = opNew085d1c34(4);
    if (p)
        ctor085d1c34(p);
    return p;
}

extern const CHBTraceInfo trace085d1ccc __asm__("d_09ce17d4");
void ctor085d1ccc(void *p, int a, int b) __asm__("FUN_085d7388");
void *f085d1ccc(int self, int a, int b) __asm__("FUN_085d1ccc");

void *f085d1ccc(int self, int a, int b)
{
    CHBTrace trace(&trace085d1ccc);
    void *p = opNew085d1c34(0x144);
    if (p)
        ctor085d1ccc(p, a, b);
    return p;
}

int sub0809d088(char *p) __asm__("FUN_0809d088");
int sub0809b520(char *p, int a) __asm__("FUN_0809b520");
void sub0809b566(char *p, int a) __asm__("FUN_0809b566");
int f085d1f4c(char *self) __asm__("FUN_085d1f4c");
int f085d1fa4(char *self) __asm__("FUN_085d1fa4");

int f085d1f4c(char *self)
{
    int r = sub0809d088(self + 0x1f0);
    if (!sub0809b520(self + 0x190, 0)) {
        if (r)
            sub0809b566(self + 0x190, 0);
    }
    return r;
}

int f085d1fa4(char *self)
{
    int r = sub0809d088(self + 0x1f0);
    if (!sub0809b520(self + 0x19c, 0)) {
        if (r)
            sub0809b566(self + 0x19c, 0);
    }
    return r;
}

void *sub0804b7cc(void *p, int c, unsigned n) __asm__("FUN_0804b7cc");
struct VObj;
extern VObj *g09a37c78 __asm__("d_09a37c78");
extern const char flag0958d9f4 __asm__("d_0958d9f4");
int f085d4728(int a) __asm__("FUN_085d4728");
int f085d479c(int a) __asm__("FUN_085d479c");

int f085d4728(int a)
{
    if (g09a37c78) {
        char buf[0x264];
        a = a >= 0 ? a : 0;
        sub0804b7cc(buf, 0, 0x264);
        buf[8] = flag0958d9f4;
        sub0804b7cc(buf + 9, 0, 0x258);
        *(int *)buf = a;
        (*(void (**)(VObj *, char *))(*(char **)g09a37c78 + 136))(g09a37c78, buf);
    }
    return 0;
}

int f085d479c(int a)
{
    if (g09a37c78) {
        char buf[0x268];
        a = a >= 0 ? a : 0;
        sub0804b7cc(buf, 0, 0x268);
        buf[12] = flag0958d9f4;
        sub0804b7cc(buf + 13, 0, 0x258);
        *(int *)buf = a;
        (*(void (**)(VObj *, char *))(*(char **)g09a37c78 + 144))(g09a37c78, buf);
    }
    return 0;
}

int sub085d0020(char *a, char *b) __asm__("FUN_085d0020");
int f085d004c(char *a, char *b) __asm__("FUN_085d004c");

int f085d004c(char *a, char *b)
{
    int result = 0;
    if (sub085d0020(a + 8, b + 8)) {
        if (sub085d0020(a + 40, b + 40)) {
            if (sub085d0020(a + 72, b + 72))
                result = 1;
        }
    }
    return result;
}

int sub08049c04(int a) __asm__("FUN_08049c04");
int sub0804d110(int a, int b) __asm__("FUN_0804d110");
int *errnoPtr() __asm__("FUN_0804acc0");
const char *strerrorOf(int e) __asm__("FUN_080491bc");
extern const CHBTraceInfo trace085d0c80 __asm__("d_09ce175c");
extern const CHBTraceInfo trace085d0d00 __asm__("d_09ce1750");
extern const char fmt085d0c80[] __asm__("d_0958b810");
extern const char fmt085d0d00[] __asm__("d_0958b834");
short f085d0c80(int a) __asm__("FUN_085d0c80");
short f085d0d00(int a) __asm__("FUN_085d0d00");

short f085d0c80(int a)
{
    CHBTrace trace(&trace085d0c80);
    int r = sub08049c04(a);
    if (r) {
        int e = *errnoPtr();
        trace.error(fmt085d0c80, a, e, strerrorOf(e));
    }
    return r;
}

short f085d0d00(int a)
{
    CHBTrace trace(&trace085d0d00);
    int r = sub0804d110(a, 0x1ed);
    if (r) {
        int e = *errnoPtr();
        trace.error(fmt085d0d00, a, e, strerrorOf(e));
    }
    return r;
}

int f085d46f4(int a) __asm__("FUN_085d46f4");

int f085d46f4(int a)
{
    if (g09a37c78) {
        if (a < 0)
            a = 0;
        (*(void (**)(VObj *, int *))(*(char **)g09a37c78 + 32))(g09a37c78, &a);
    }
    return 0;
}
