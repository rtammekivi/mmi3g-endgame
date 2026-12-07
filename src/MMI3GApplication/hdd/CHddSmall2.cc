/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN2XXD1Ev=0x08c779a4 _ZdlPv=0x0807e414 */
#include "CHBTrace.h"

struct H0853cec4 { unsigned long long m_0; long long m_8; int m_16; };
long long now0853cec4(int) __asm__("FUN_080807f0");
void g0853cec4(H0853cec4 *s, unsigned ms) __asm__("FUN_0853cec4");
void g0853cec4(H0853cec4 *s, unsigned ms)
{
    if (ms) {
        s->m_16 = 1;
        s->m_0 = (unsigned long long)ms * 1000000;
        s->m_8 = now0853cec4(0);
    }
}

void *operator new(unsigned) __asm__("FUN_0807e738");
struct H0853a984 { char pad[0x2ac]; };
void octor0853a984(H0853a984 *, const int *, int, int) __asm__("FUN_0852d4c0");
H0853a984 *g0853a984(void *, const int *s) __asm__("FUN_0853a984");
H0853a984 *g0853a984(void *, const int *s)
{
    H0853a984 *o = new H0853a984;
    if (o)
        octor0853a984(o, s + 2, 0x202, s[0]);
    return o;
}
extern int guard0852c0c0 __asm__("d_09a379e8");
extern int obj0852c0c0[] __asm__("d_09cdf768");
extern int va0852c0c0 __asm__("d_09a379ec");
extern int vb0852c0c0 __asm__("d_09a379f0");
extern const char sa0852c0c0[] __asm__("s_0954f968");
extern const char sb0852c0c0[] __asm__("s_0954fa88");
int *get0852c0c0() __asm__("FUN_0852c0c0");
int *get0852c0c0()
{
    if (!guard0852c0c0) {
        va0852c0c0 = (int)sa0852c0c0;
        vb0852c0c0 = (int)sb0852c0c0;
        obj0852c0c0[0] = 19;
        obj0852c0c0[1] = 19;
        obj0852c0c0[2] = 8;
        obj0852c0c0[3] = 72;
        obj0852c0c0[6] = va0852c0c0;
        obj0852c0c0[7] = vb0852c0c0;
        obj0852c0c0[4] = 18;
        obj0852c0c0[5] = 0;
        guard0852c0c0 = 1;
    }
    return obj0852c0c0;
}

void *operator new(unsigned) __asm__("FUN_0807e738");
struct H0853754c { char pad[40]; int m_40; char pad2[40]; };
void octor0853754c(H0853754c *, const int *, int, int) __asm__("FUN_08538aec");
void fin0853754c(void *, H0853754c *) __asm__("FUN_0806ebec");
void g0853754c(void *self, const int *s) __asm__("FUN_0853754c");
void g0853754c(void *self, const int *s)
{
    H0853754c *o = new H0853754c;
    if (o)
        octor0853754c(o, s + 2, 0x205, s[0]);
    o->m_40 = s[1];
    fin0853754c(self, o);
}

extern const CHBTraceInfo i085306b4 __asm__("d_09cdf990");
extern const char s085306b4[] __asm__("s_09550c80");
int g085306b4(int x) __asm__("FUN_085306b4");
int g085306b4(int x)
{
    int r = 0;
    CHBTrace t(&i085306b4);
    if (x == 1)
        r = 1;
    else if (x != 0)
        t.error(s085306b4, x);
    return r;
}

extern int cnt085339b8 __asm__("d_09a37a00");
struct XX { ~XX(); };
void pre085339b8(XX *) __asm__("FUN_08c779f8");
extern XX *obj085339b8 __asm__("d_09a379fc");
void g085339b8() __asm__("FUN_085339b8");
void g085339b8()
{
    if (--cnt085339b8 == 0 && obj085339b8) {
        pre085339b8(obj085339b8);
        delete obj085339b8;
        obj085339b8 = 0;
    }
}

struct Sub { int a; };
struct H08539af8 { int m_0; Sub m_4; int m_8; long long m_12, m_20, m_28; };
Sub *asg08539af8(Sub *, const Sub *) __asm__("FUN_080641d0");
H08539af8 *g08539af8(H08539af8 *a, const H08539af8 *b) __asm__("FUN_08539af8");
H08539af8 *g08539af8(H08539af8 *a, const H08539af8 *b)
{
    if (b != a) {
        a->m_0 = b->m_0;
        asg08539af8(&a->m_4, &b->m_4);
        a->m_8 = b->m_8;
        a->m_12 = b->m_12;
        a->m_20 = b->m_20;
        a->m_28 = b->m_28;
    }
    return a;
}

extern int guard0853fe8c __asm__("d_09a37a24");
extern int obj0853fe8c[] __asm__("d_09cdfce8");
extern int va0853fe8c __asm__("d_09a37a28");
extern int vb0853fe8c __asm__("d_09a37a2c");
extern const char sa0853fe8c[] __asm__("s_09554470");
extern const char sb0853fe8c[] __asm__("s_09554474");
int *get0853fe8c() __asm__("FUN_0853fe8c");
int *get0853fe8c()
{
    if (!guard0853fe8c) {
        va0853fe8c = (int)sa0853fe8c;
        vb0853fe8c = (int)sb0853fe8c;
        obj0853fe8c[0] = 3;
        obj0853fe8c[2] = 0;
        obj0853fe8c[1] = 1;
        obj0853fe8c[3] = 1;
        obj0853fe8c[6] = va0853fe8c;
        obj0853fe8c[7] = vb0853fe8c;
        obj0853fe8c[4] = 1;
        obj0853fe8c[5] = 0;
        guard0853fe8c = 1;
    }
    return obj0853fe8c;
}

extern const CHBTraceInfo i08530658 __asm__("d_09cdf990");
extern const char s08530658[] __asm__("s_09550c60");
int g08530658(int x) __asm__("FUN_08530658");
int g08530658(int x)
{
    int r = 1;
    CHBTrace t(&i08530658);
    if (x == 0)
        r = 0;
    else if (x != 1)
        t.error(s08530658, x);
    return r;
}
extern int guard0853822c __asm__("d_09a37a0c");
extern int obj0853822c[] __asm__("d_09cdfb48");
extern int va0853822c __asm__("d_09a37a10");
extern int vb0853822c __asm__("d_09a37a14");
extern const char sa0853822c[] __asm__("s_09553348");
extern const char sb0853822c[] __asm__("s_09553398");
int *get0853822c() __asm__("FUN_0853822c");
int *get0853822c()
{
    if (!guard0853822c) {
        va0853822c = (int)sa0853822c;
        vb0853822c = (int)sb0853822c;
        obj0853822c[0] = 5;
        obj0853822c[1] = 5;
        obj0853822c[2] = 1;
        obj0853822c[3] = 20;
        obj0853822c[6] = va0853822c;
        obj0853822c[7] = vb0853822c;
        obj0853822c[4] = 6;
        obj0853822c[5] = 0;
        guard0853822c = 1;
    }
    return obj0853822c;
}

extern char vt0853c52c[] __asm__("d_095535c4");
extern const char s0853c52c[] __asm__("d_0955365c");
void base0853c52c(char *) __asm__("FUN_0853ef08");
void sub0853c52c(char *, const char *) __asm__("FUN_0853f8ec");
void c0853c52c(char *self) __asm__("FUN_0853c52c");
void c0853c52c(char *self)
{
    base0853c52c(self);
    char *b = self + 108;
    sub0853c52c(b, s0853c52c);
    *(char **)self = vt0853c52c;
    *(char **)b = vt0853c52c + 64;
    char *c = self + 124;
    *(char **)c = vt0853c52c + 112;
    *(int *)(c + 12) = -1;
    *(int *)(c + 16) = 0;
    *(int *)(c + 20) = 0;
    *(int *)(c + 24) = 0;
    *(int *)(c + 28) = 0;
    *(int *)(c + 32) = 0;
}

void base0852edc4(char *, char *) __asm__("FUN_0852e720");
void sub0852edc4(char *, char *) __asm__("FUN_08530f78");
void c0852edc4(char *self, char *src) __asm__("FUN_0852edc4");
void c0852edc4(char *self, char *src)
{
    base0852edc4(self, src);
    sub0852edc4(self + 372, src + 20);
}

struct E085380bc {
    char pad[52];
    int m52;
    struct E085380bcS {
        int f0, f4, f8;
    } s;
};
typedef E085380bc::E085380bcS E085380bcS;
void a085380bc(char *, unsigned, int, int) __asm__("FUN_08094130");
E085380bc *b085380bc(char *, int) __asm__("FUN_0853806c");
void c085380bc(char *, E085380bc *) __asm__("FUN_08093164");
int f085380bc(char *self, int b, const int *c, int d) __asm__("FUN_085380bc");
int f085380bc(char *self, int b, const int *c, int d)
{
    int n = *(int *)(self + 16) + 1;
    *(int *)(self + 16) = n;
    a085380bc(self, 0x80000000, n, b);
    E085380bc *e = b085380bc(self, 0);
    E085380bcS *p = &e->s;
    p->f4 = *c;
    p->f8 = d;
    e->m52 = *(int *)(self + 16);
    c085380bc(self, e);
    return *(int *)(self + 16);
}
