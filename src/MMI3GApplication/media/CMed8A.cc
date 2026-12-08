/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

int l08771b50(int *self, const int *key) __asm__("FUN_08771b50");
void *e0876f988(void *self, int a) __asm__("FUN_0876f988");
int c08771a80(void *o, void *a, const int *b) __asm__("FUN_08771a80");

int f08773d7c(int *self, const int *key) __asm__("FUN_08773d7c");
int f08773d7c(int *self, const int *key)
{
    int idx = l08771b50(self, key);
    if (idx >= *self || c08771a80((char *)self + 36, e0876f988(self, idx), key) != 0)
        idx = -1;
    return idx;
}

void *m0804b7cc(void *p, int v, unsigned n) __asm__("FUN_0804b7cc");
void k0876f888(void *key, int a, void *buf) __asm__("FUN_0876f888");
void k0876f8a8(void *key) __asm__("FUN_0876f8a8");

int f08773dd4(int *self, int a) __asm__("FUN_08773dd4");
int f08773dd4(int *self, int a)
{
    char key[20];
    char buf[16];
    m0804b7cc(buf, 0, 16);
    k0876f888(key, a, buf);
    int r = f08773d7c(self, (const int *)key);
    k0876f8a8(key);
    return r;
}

void g087b6414(void *p, int a) __asm__("FUN_087b6414");
void g0878aa1c(void *p, int *z) __asm__("FUN_0878aa1c");

void f087841f4(char *self) __asm__("FUN_087841f4");
void f087841f4(char *self)
{
    *(int *)(self + 0x4ec) = 0;
    *(int *)(self + 0x60c) = 0;
    *(int *)(self + 0x610) = 0;
    g087b6414(self + 0x4f0, 0);
    int z = 0;
    g0878aa1c(self + 56, &z);
}

typedef void (*Fn087756cc)(void *, int *);
struct Sub087756cc {
    char *m_0;
};

void f087756cc(char *self, int *p) __asm__("FUN_087756cc");
void f087756cc(char *self, int *p)
{
    Sub087756cc *sub = (Sub087756cc *)(self + 20);
    int a = *p;
    if (a == 1) {
        char *o = sub->m_0 + 64;
        int x = a;
        (*(Fn087756cc *)(o + 16))(sub, &x);
    } else {
        char *o = sub->m_0 + 64;
        int y = 0;
        (*(Fn087756cc *)(o + 16))(sub, &y);
    }
}

extern const char m0878c954[] __asm__("s_095f51e0");
int p0806a21c(void *a, const char *s) __asm__("FUN_0806a21c");
char *e0878c91c(void *l, int i) __asm__("FUN_0878c91c");
int p0806a1f4(void *a, char *s) __asm__("FUN_0806a1f4");

void f0878c954(char *self, void *a) __asm__("FUN_0878c954");
void f0878c954(char *self, void *a)
{
    int i = 0;
    char *l;
    if (i < *(int *)(self + 0x194)) {
        do {
            p0806a21c(a, m0878c954);
            l = self + 0x194;
            char *e = e0878c91c(l, i++);
            p0806a1f4(a, e + 28);
        } while (i < *(int *)l);
    }
}

void g08465b68(void *a, void *b) __asm__("FUN_08465b68");
void g0845be24(void *a, void *b) __asm__("FUN_0845be24");
void g0852bd58(void *a, void *b) __asm__("FUN_0852bd58");
void g0918a1a0(void *a, void *b) __asm__("FUN_0918a1a0");
void g08718b30(void *a, unsigned b, int c) __asm__("FUN_08718b30");

void f08774b60(char *self) __asm__("FUN_08774b60");
void f08774b60(char *self)
{
    g08465b68(*(void **)(self + 0x220), self + 0x1f8);
    char *b = self + 0x2fc;
    g0845be24(*(void **)(b + 52), self + 0x260);
    g0852bd58(*(void **)(b + 56), self + 0x270);
    g0918a1a0(*(void **)(b + 60), self + 0x280);
    g08718b30(self + 0x314, 0x80000001u, 0);
}

extern const char o095ede6c[] __asm__("s_095ede6c");
void *g0918547c(const char *s) __asm__("FUN_0918547c");
int *h0918572c(void *t, int *p) __asm__("FUN_0918572c");

int f0877f5bc(unsigned k) __asm__("FUN_0877f5bc");
int f0877f5bc(unsigned k)
{
    int v[5];
    void *t = g0918547c(o095ede6c);
    if (t) {
        switch (k) {
        case 0:
            v[0] = 0;
            h0918572c(t, &v[0]);
            break;
        case 1:
            v[1] = 1;
            h0918572c(t, &v[1]);
            break;
        case 2:
            v[2] = 2;
            h0918572c(t, &v[2]);
            break;
        case 3:
            v[3] = 3;
            h0918572c(t, &v[3]);
            break;
        case 4:
            v[4] = 4;
            h0918572c(t, &v[4]);
            break;
        }
    }
    return 0;
}

extern const CHBTraceInfo t0877f50c __asm__("d_09cf8414");
extern const char o095ede98[] __asm__("s_095ede98");
extern const char m0877f50c[] __asm__("s_095edea8");
void *g0844cbe8(const char *s) __asm__("FUN_0844cbe8");
int h0844cd88(void *o, int k) __asm__("FUN_0844cd88");

int f0877f50c(unsigned k) __asm__("FUN_0877f50c");
int f0877f50c(unsigned k)
{
    CHBTrace trace(&t0877f50c);
    void *o = g0844cbe8(o095ede98);
    trace.info(m0877f50c);
    if (o) {
        switch (k) {
        case 0:
            h0844cd88(o, 0);
            break;
        case 1:
            h0844cd88(o, 1);
            break;
        case 2:
            h0844cd88(o, 2);
            break;
        case 3:
            h0844cd88(o, 3);
            break;
        case 4:
            h0844cd88(o, 4);
            break;
        case 5:
            h0844cd88(o, 5);
            break;
        }
    }
    return 0;
}

struct S0878b6e0 {
    int a, b, c, d;
};
void h0878b524(void *o, int z, S0878b6e0 *s) __asm__("FUN_0878b524");
void h0878b6c4(void *o, S0878b6e0 *s) __asm__("FUN_0878b6c4");

void f0878b6e0(void *self, void *o) __asm__("FUN_0878b6e0");
void f0878b6e0(void *self, void *o)
{
    S0878b6e0 s;
    m0804b7cc(&s, 0, 16);
    h0878b524(o, 0, &s);
    s.a = 0;
    s.d = 1;
    s.c = 1;
    s.b = 2;
    h0878b6c4(o, &s);
    s.a = 1;
    s.b = 4;
    h0878b6c4(o, &s);
    s.a = 2;
    s.b = 1;
    h0878b6c4(o, &s);
    s.a = 3;
    s.c = 2;
    s.b = 2;
    h0878b6c4(o, &s);
    s.a = 4;
    s.b = 4;
    h0878b6c4(o, &s);
}
