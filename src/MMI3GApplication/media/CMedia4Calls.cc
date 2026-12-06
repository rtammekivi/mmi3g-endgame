/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

extern const CHBTraceInfo trace087d075c __asm__("d_09cfa444");

int g085de09c(char *a) __asm__("FUN_085de09c");
void g085de7f8(char *a, int b, int c) __asm__("FUN_085de7f8");
int g085de0ec(char *a) __asm__("FUN_085de0ec");
void g085de8a8(char *a, int b, int c) __asm__("FUN_085de8a8");

void f085de870(char *a) __asm__("FUN_085de870");
void f085de920(char *a) __asm__("FUN_085de920");

void f085de870(char *a)
{
    int r = g085de09c(a);
    if (r >= 0)
        g085de7f8(a, r, r);
}

void f085de920(char *a)
{
    int r = g085de0ec(a);
    if (r >= 0)
        g085de8a8(a, r, r);
}

extern char vt087b25ec[] __asm__("d_0960c2d4");
int g087b25ec(int p) __asm__("FUN_0804d12c");
void b087b25ec(int *a) __asm__("FUN_08c78280");
void del087b25ec(void *a) __asm__("FUN_0807e414");
void f087b25ec(int *a) __asm__("FUN_087b25ec");

void f087b25ec(int *a)
{
    a[0] = (int)vt087b25ec;
    if (a[11])
        g087b25ec(a[11]);
    b087b25ec(a);
    del087b25ec(a);
}

struct T12 {
    char d[12];
};
void c087cb9a4(T12 *t) __asm__("FUN_087cb2f8");
void d087cb9a4(T12 *t) __asm__("FUN_087cb2c0");
int h087cb9a4(void *a, T12 *t) __asm__("FUN_087cb930");
int f087cb9a4(void *a) __asm__("FUN_087cb9a4");

int f087cb9a4(void *a)
{
    T12 t;
    c087cb9a4(&t);
    int r = h087cb9a4(a, &t);
    d087cb9a4(&t);
    return r;
}

struct T20 {
    char d[20];
};
void c087d04a8(T20 *t) __asm__("FUN_087cff10");
void d087d04a8(T20 *t) __asm__("FUN_087cff30");
int h087d04a8(void *a, T20 *t) __asm__("FUN_087d0434");
int f087d04a8(void *a) __asm__("FUN_087d04a8");

int f087d04a8(void *a)
{
    T20 t;
    c087d04a8(&t);
    int r = h087d04a8(a, &t);
    d087d04a8(&t);
    return r;
}

void *ms085deee8(void *p, int v, unsigned n) __asm__("FUN_08049910");
void f085deee8(char *a, int v, char b, char c) __asm__("FUN_085deee8");

void f085deee8(char *a, int v, char b, char c)
{
    ms085deee8(a, v, 0x178);
    a[0x178] = b;
    a[0x179] = c;
}

extern char vt087b5bdc[] __asm__("d_0960d70c");
void b087b5bdc(int *a, int b, int c, int d) __asm__("FUN_08454a38");
void f087b5bdc(struct S087b5bdc *a, int b, int c, int d, long long s) __asm__("FUN_087b5bdc");

struct S087b5bdc {
    void *m_vt;
    int m_4[3];
    int m_16;
    int m_20;
    long long m_24;
};

void f087b5bdc(S087b5bdc *a, int b, int c, int d, long long s)
{
    b087b5bdc((int *)a, b, c, d);
    a->m_vt = vt087b5bdc;
    a->m_16 = b;
    a->m_20 = c;
    a->m_24 = s;
}

struct T087cd07aP {
    virtual void vf0(void *a, int b);
};

struct T087cd07a {
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    void set(int v) __asm__("FUN_087cd07a");
    int m_4;
    T087cd07aP *m_8;
    int m_12;
};

void T087cd07a::set(int v)
{
    vf16();
    if (m_8)
        m_8->vf0(this, v);
    m_12 = v;
}

struct S087d075c {
    int m_0[5];
    int m_state;
};
void g087d075c(void *a) __asm__("FUN_087d0620");
void f087d075c(char *a) __asm__("FUN_087d075c");

void f087d075c(char *a)
{
    CHBTrace trace(&trace087d075c);
    S087d075c *s = (S087d075c *)(a + 64);
    if (s->m_state != 1) {
        s->m_state = 1;
        g087d075c(a);
    }
}

extern char vt087b4a28[] __asm__("d_0960c454");
void d1087b4a28(void *p) __asm__("FUN_087b2bc8");
void d2087b4a28(void *p) __asm__("FUN_087b4964");
void d3087b4a28(void *p) __asm__("FUN_0878372c");
void d4087b4a28(void *p) __asm__("FUN_08466704");
void b087b4a28(void *p) __asm__("FUN_0918de38");
void g087b49ac(char *a) __asm__("FUN_087b49ac");

void g087b49ac(char *a)
{
    char *sub = a + 16;
    *(char **)a = vt087b4a28;
    *(char **)sub = vt087b4a28 + 24;
    d1087b4a28(a + 0xe8);
    d2087b4a28(a + 0xa4);
    d3087b4a28(a + 32);
    d4087b4a28(sub);
    b087b4a28(a);
    del087b25ec(a);
}

struct S087a6774 {
    int m_n;
};
void *at087a6774(void *l, int i) __asm__("FUN_08777c78");
void g087a6774(void *a, int b, int *t, int c) __asm__("FUN_087a6494");
void f087a6774(char *a, int b, int c) __asm__("FUN_087a6774");

void f087a6774(char *a, int b, int c)
{
    int t = 0;
    S087a6774 *l = (S087a6774 *)(*(char **)(a + 4) + 0xe0);
    if (l->m_n > 1)
        t = ((int *)at087a6774(l, 1))[4];
    g087a6774(a, b, &t, c);
}

extern char vt087ccacc[] __asm__("d_09624888");
void g087ccacc(void *a, int b) __asm__("FUN_087cc974");
void d1087ccacc(void *p) __asm__("FUN_087cbd44");
void d2087ccacc(void *p) __asm__("FUN_087cbc40");
void d3087ccacc(void *p) __asm__("FUN_087cbd14");
void d4087ccacc(void *p) __asm__("FUN_087cbce4");
void d5087ccacc(void *p) __asm__("FUN_08776d68");
void d6087ccacc(void *p) __asm__("FUN_080857fc");
void b087ccacc(void *p) __asm__("FUN_08f5b1f4");
void f087ccacc(char *a) __asm__("FUN_087ccacc");

void f087ccacc(char *a)
{
    char *sub = a + 4;
    *(char **)a = vt087ccacc;
    *(char **)(a + 4) = vt087ccacc + 76;
    *(char **)(a + 20) = vt087ccacc + 96;
    *(char **)(a + 24) = vt087ccacc + 108;
    g087ccacc(a, 0);
    d1087ccacc(a + 0x138);
    d2087ccacc(a + 0x110);
    d2087ccacc(a + 0xf8);
    d3087ccacc(a + 0x98);
    d4087ccacc(a + 80);
    d5087ccacc(a + 40);
    d6087ccacc(sub);
    b087ccacc(a);
    del087b25ec(a);
}

extern char vtA087d2dec[] __asm__("d_09627e30");
extern char vtB087d2dec[] __asm__("d_09627ea4");
extern char vtC087d2dec[] __asm__("d_09627eb8");
extern char vtD087d2dec[] __asm__("d_09627ef8");
void g087d2dec(void *a) __asm__("FUN_087d2260");
void h087d2dec(int a, void *b) __asm__("FUN_0918d6cc");
void d1087d2dec(void *p) __asm__("FUN_087d2d94");
void d2087d2dec(void *p) __asm__("FUN_087d19ec");
void d3087d2dec(void *p) __asm__("FUN_0918de38");
void d4087d2dec(void *p) __asm__("FUN_08f5b1f4");
void d5087d2dec(void *p) __asm__("FUN_08456758");
void b087d2dec(void *p) __asm__("FUN_0878a408");
void f087d2dec(char *a) __asm__("FUN_087d2dec");

void f087d2dec(char *a)
{
    char *s4 = a + 4;
    char *s20 = a + 20;
    char *s24 = a + 24;
    *(char **)a = vtA087d2dec;
    *(char **)(a + 4) = vtB087d2dec;
    *(char **)(a + 20) = vtC087d2dec;
    *(char **)(a + 24) = vtD087d2dec;
    g087d2dec(a);
    if (*(int *)(a + 40))
        *(int *)(a + 40) = 0;
    h087d2dec(*(int *)(a + 48), s24);
    d1087d2dec(a + 0xfc);
    d2087d2dec(a + 56);
    d3087d2dec(s24);
    d4087d2dec(s20);
    d5087d2dec(s4);
    b087d2dec(a);
    del087b25ec(a);
}

extern char vt087af71c[] __asm__("d_09608e68");
void g087af71c(void *a, int b) __asm__("FUN_087ae884");
void h087af71c(int a) __asm__("FUN_08461f9c");
void d1087af71c(void *p) __asm__("FUN_08094ab4");
void d2087af71c(void *p) __asm__("FUN_08077774");
void d3087af71c(void *p) __asm__("FUN_0918c478");
void d4087af71c(void *p) __asm__("FUN_087af6ac");
void d5087af71c(void *p) __asm__("FUN_080857fc");
void d6087af71c(void *p) __asm__("FUN_08466704");
void b087af71c(void *p) __asm__("FUN_08463194");
void f087af71c(char *a) __asm__("FUN_087af71c");

void f087af71c(char *a)
{
    char *s32 = a + 32;
    char *s16 = a + 16;
    *(char **)a = vt087af71c;
    *(char **)(a + 16) = vt087af71c + 28;
    *(char **)(a + 32) = vt087af71c + 48;
    g087af71c(a, 0);
    h087af71c(*(int *)(a + 52));
    d1087af71c(a + 0xe8);
    d2087af71c(a + 0xdc);
    d2087af71c(a + 0xd0);
    d2087af71c(a + 0xb4);
    d2087af71c(a + 0xb0);
    d2087af71c(a + 0xac);
    d3087af71c(a + 116);
    d4087af71c(a + 68);
    d5087af71c(s32);
    d6087af71c(s16);
    b087af71c(a);
    del087b25ec(a);
}
