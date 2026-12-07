/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN7CMSKeyXC1Ev=0x091825b2 _ZN7CMSKeyXD1Ev=0x091825ec _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN5CMsK2C1Ev=0x08773fc8 _ZN5CMsK2D1Ev=0x08773fec */
#include "CHBTrace.h"

struct CMSKeyX {
    CMSKeyX();
    ~CMSKeyX();
    long long m_id;
    int m_a;
};

extern const char s095e9750[] __asm__("s_095e9750");
void *h9190fa0(const char *s) __asm__("FUN_09190fa0");
void h9190fcc(void *o) __asm__("FUN_09190fcc");
void rc807c07c(const char *a, const char *b, int *v) __asm__("FUN_0807c07c");
extern const char g09cf7cd4[] __asm__("d_09cf7cd4");
extern const char g09cf7cc4[] __asm__("d_09cf7cc4");
extern const char g09cf7cb4[] __asm__("d_09cf7cb4");
extern const CHBTraceInfo t08776564 __asm__("d_09cf7e28");
void h9191090(void *o, long long id, int a) __asm__("FUN_09191090");

int f08776564() __asm__("FUN_08776564");
int f08776564()
{
    CHBTrace trace(&t08776564);
    int a = 0;
    int b = 0;
    rc807c07c(g09cf7cd4, g09cf7cc4, &a);
    rc807c07c(g09cf7cd4, g09cf7cb4, &b);
    void *o = h9190fa0(s095e9750);
    if (o) {
        CMSKeyX k;
        k.m_a = a;
        k.m_id = b;
        h9191090(o, k.m_id, k.m_a);
        h9190fcc(o);
    }
    return 0;
}

extern const char g09cf7ad4[] __asm__("d_09cf7ad4");
extern const char g09cf7ac4[] __asm__("d_09cf7ac4");
extern const char g09cf7ab4[] __asm__("d_09cf7ab4");
extern const CHBTraceInfo t08776b1c __asm__("d_09cf7db0");
void h9191358(void *o, long long id, int a) __asm__("FUN_09191358");

int f08776b1c() __asm__("FUN_08776b1c");
int f08776b1c()
{
    CHBTrace trace(&t08776b1c);
    int b = 0;
    int a = 0;
    rc807c07c(g09cf7ad4, g09cf7ac4, &b);
    rc807c07c(g09cf7ad4, g09cf7ab4, &a);
    void *o = h9190fa0(s095e9750);
    if (o) {
        CMSKeyX k;
        k.m_a = a;
        k.m_id = b;
        h9191358(o, k.m_id, k.m_a);
        h9190fcc(o);
    }
    return 0;
}

struct CMsK2 {
    CMsK2();
    ~CMsK2();
    int m_a[4];
};
extern const char g09cf7c7c[] __asm__("d_09cf7c7c");
extern const char g09cf7c5c[] __asm__("d_09cf7c5c");
extern const char g09cf7c6c[] __asm__("d_09cf7c6c");
extern const char g09cf7c4c[] __asm__("d_09cf7c4c");
extern const CHBTraceInfo t08776684 __asm__("d_09cf7e10");
int h9191110(void *o, CMsK2 *k, long long id, int *p, int b, int a) __asm__("FUN_09191110");

int f08776684() __asm__("FUN_08776684");
int f08776684()
{
    CHBTrace trace(&t08776684);
    CMsK2 k;
    int a = 0;
    int b = 0;
    int c = 0;
    rc807c07c(g09cf7c7c, g09cf7c5c, &a);
    rc807c07c(g09cf7c7c, g09cf7c6c, &b);
    rc807c07c(g09cf7c7c, g09cf7c4c, &c);
    void *o = h9190fa0(s095e9750);
    if (o) {
        long long id = c;
        int one = 1;
        h9191110(o, &k, id, &one, b, a);
        h9190fcc(o);
    }
    return 0;
}

extern const char g09cf7bac[] __asm__("d_09cf7bac");
extern const char g09cf7b9c[] __asm__("d_09cf7b9c");
extern const char g09cf7b8c[] __asm__("d_09cf7b8c");
extern const char g09cf7b7c[] __asm__("d_09cf7b7c");
void h91911b4(void *o, int f, int *a, int *b, long long id, int *c) __asm__("FUN_091911b4");

int f08776890() __asm__("FUN_08776890");
int f08776890()
{
    int v[3];
    v[0] = 0;
    v[1] = 0;
    v[2] = 0;
    rc807c07c(g09cf7bac, g09cf7b9c, &v[0]);
    rc807c07c(g09cf7bac, g09cf7b8c, &v[1]);
    rc807c07c(g09cf7bac, g09cf7b7c, &v[2]);
    int flag = v[0] == 1;
    int p[3];
    if (v[1] == 0) {
        p[1] = 0;
        p[0] = 1;
    } else {
        p[1] = 1;
        p[0] = 7;
    }
    p[2] = 1;
    void *o = h9190fa0(s095e9750);
    if (o) {
        h91911b4(o, flag, &p[1], &p[2], v[2], &p[0]);
        h9190fcc(o);
    }
    return 0;
}

extern const char g09cf7bf8[] __asm__("d_09cf7bf8");
extern const char g09cf7be8[] __asm__("d_09cf7be8");
extern const char g09cf7bd8[] __asm__("d_09cf7bd8");
extern const char g09cf7bc8[] __asm__("d_09cf7bc8");

int f087767c4() __asm__("FUN_087767c4");
int f087767c4()
{
    int v[3];
    v[0] = 0;
    v[1] = 0;
    v[2] = 0;
    rc807c07c(g09cf7bf8, g09cf7be8, &v[0]);
    rc807c07c(g09cf7bf8, g09cf7bd8, &v[1]);
    rc807c07c(g09cf7bf8, g09cf7bc8, &v[2]);
    int flag = v[0] == 1;
    int p[3];
    if (v[1] == 0) {
        p[1] = 0;
        p[0] = 1;
    } else if (v[1] == 1) {
        p[1] = 1;
        p[0] = 7;
    } else {
        p[1] = 1;
        p[0] = 5;
    }
    p[2] = 0;
    void *o = h9190fa0(s095e9750);
    if (o) {
        h91911b4(o, flag, &p[1], &p[2], v[2], &p[0]);
        h9190fcc(o);
    }
    return 0;
}

extern const CHBTraceInfo t087764a4 __asm__("d_09cf7ef4");
extern const char m087764a4a[] __asm__("s_095e964c");
extern const char m087764a4b[] __asm__("s_095e9680");
extern const char m087764a4c[] __asm__("s_095e96c8");
extern const char m087764a4d[] __asm__("s_095e971c");
void h08776270(void *self, int a, int *p) __asm__("FUN_08776270");

void f087764a4(char *self, int *ev) __asm__("FUN_087764a4");
void f087764a4(char *self, int *ev)
{
    CHBTrace trace(&t087764a4);
    trace.info(m087764a4a);
    if (!*(int *)(self + 0x1af4)) {
        trace.info(m087764a4b);
        return;
    }
    if (ev[7] != (int)0x80000000) {
        trace.info(m087764a4c);
        return;
    }
    int loc;
    char *b = *(char **)(self + 0x338) + 64;
    int st = *(int *)(b + 36);
    char *c = b + 40;
    loc = *(int *)c;
    if (st != 2) {
        trace.info(m087764a4d);
        return;
    }
    h08776270(self, 3, &loc);
}

extern char gd09cf86f0 __asm__("d_09cf86f0");
extern char go09cf8728[] __asm__("d_09cf8728");
void c0877b894(void *o) __asm__("FUN_0877b894");
int rx0804bfac(void (*fn)()) __asm__("FUN_0804bfac");
void d0877f9b0() __asm__("FUN_0877f9b0");
void *g0918547c(const char *s) __asm__("FUN_0918547c");
extern const char s095ede6c[] __asm__("s_095ede6c");
void h09185c3c(void *o, void *k, int *v) __asm__("FUN_09185c3c");
void h091854c0(void *o) __asm__("FUN_091854c0");

int f0877f9cc(unsigned k) __asm__("FUN_0877f9cc");
int f0877f9cc(unsigned k)
{
    int v[4];
    if (!gd09cf86f0) {
        c0877b894(go09cf8728);
        gd09cf86f0 = 1;
        rx0804bfac(d0877f9b0);
    }
    void *o = g0918547c(s095ede6c);
    if (o) {
        switch (k) {
        case 0:
            v[0] = 0;
            h09185c3c(o, go09cf8728, &v[0]);
            break;
        case 1:
            v[1] = 1;
            h09185c3c(o, go09cf8728, &v[1]);
            break;
        case 2:
            v[2] = 2;
            h09185c3c(o, go09cf8728, &v[2]);
            break;
        case 3:
            v[3] = 3;
            h09185c3c(o, go09cf8728, &v[3]);
            break;
        }
        h091854c0(o);
    }
    return 0;
}

extern const CHBTraceInfo t0877f320 __asm__("d_09cf8690");
extern char gd09cf86f8 __asm__("d_09cf86f8");
extern char go09cf8718[] __asm__("d_09cf8718");
extern const char g09cf82c0[] __asm__("d_09cf82c0");
extern const char g09cf82a0[] __asm__("d_09cf82a0");
extern const char g09cf82b0[] __asm__("d_09cf82b0");
extern const char g09cf8290[] __asm__("d_09cf8290");
void d0877f304() __asm__("FUN_0877f304");
int h09185960(void *o, void *k, long long id, int *a, int b, int c) __asm__("FUN_09185960");

int f0877f320() __asm__("FUN_0877f320");
int f0877f320()
{
    CHBTrace trace(&t0877f320);
    if (!gd09cf86f8) {
        c0877b894(go09cf8718);
        gd09cf86f8 = 1;
        rx0804bfac(d0877f304);
    }
    int a = 0;
    int b = 0;
    int c = 0;
    rc807c07c(g09cf82c0, g09cf82a0, &a);
    rc807c07c(g09cf82c0, g09cf82b0, &b);
    rc807c07c(g09cf82c0, g09cf8290, &c);
    void *o = g0918547c(s095ede6c);
    if (o) {
        long long id = c;
        int one = 1;
        h09185960(o, go09cf8718, id, &one, b, a);
    }
    return 0;
}

extern const CHBTraceInfo t08774518 __asm__("d_09cf7f6c");
extern const char m08774518a[] __asm__("s_095e8a50");
extern const char m08774518b[] __asm__("s_095e8a84");
void h087a6870(void *p, int a) __asm__("FUN_087a6870");
int h0918f940(void *p, unsigned id) __asm__("FUN_0918f940");

struct V08774518 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7(int a);
};

void f08774518(char *self, int a) __asm__("FUN_08774518");
void f08774518(char *self, int a)
{
    CHBTrace trace(&t08774518);
    char *b = self + 0x18bc;
    trace.info(m08774518a);
    if (*(int *)(b + 24)) {
        if (*(int *)(self + 0x1ae0))
            h087a6870(self + 0x33c, a);
        h0918f940(self + 20, 0xc0000004u);
        h0918f940(self + 20, 0xc0000002u);
        (*(V08774518 **)(b + 24))->v7(a);
    } else
        trace.error(m08774518b);
}
