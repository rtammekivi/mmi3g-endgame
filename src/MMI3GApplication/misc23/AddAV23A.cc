/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _Znwj=0x0807e738 */
#include "CHBTrace.h"
void *operator new(unsigned);

struct C {
    int f0;
    int f4;
    int f8;
    char b12, b13, b14;
    int f16;
    char b20, b21, b22;
    int f24;
    char b28;
    short s30;
    short s32;
    void init(int a, int b, int c, int d) __asm__("FUN_08436eb4");
};
struct E {
    int a;
    int b;
    C *p;
};
struct X {
    int k;
    int f;
};
extern const CHBTraceInfo ti[] __asm__("d_09cdc23c");
extern const char fmt1[] __asm__("s_09518820");
extern const char fmt2[] __asm__("s_09518898");
extern const char fmt3[] __asm__("s_095188d8");
extern const char fmt4[] __asm__("s_09518918");
extern const char fmt5[] __asm__("s_09518958");
struct L1 {
    int m_count;
    char m_pad[12];
    const int &count() const { return m_count; }
};
struct L2 {
    int m_count;
    char m_pad[12];
    const int &count() const { return m_count; }
};
typedef void (*FnC)(char **, C *);
typedef void (*FnX)(char **, X *);
struct Cnt {
    char m_pad[24];
    int m_cnt;
};
struct S {
    char m_pad0[20];
    char *m_vt;
    char m_pad1[0x1a4 - 24];
    L1 m_l1;
    L2 m_l2;
    int m_pad2[4];
    int m_cnt;
};
C **at1(L1 *, int) __asm__("FUN_0805f3e4");
E *at2(L2 *, int) __asm__("FUN_084383f0");
void app(L1 *, C *const &) __asm__("FUN_0805f580");
C **last(L1 *) __asm__("FUN_0805f418");
void xc(X *) __asm__("FUN_0844f81c");
void xd(X *) __asm__("FUN_0844f84c");
int s8(char *, int *) __asm__("FUN_08436e24");
int s16(char *, int *) __asm__("FUN_08436e64");

void f08438bf4(S *self, int *a, int *const b, int *const c, unsigned char *const s0, unsigned short *const s1,
               unsigned short *const s2) __asm__("FUN_08438bf4");
void f08438bf4(S *self, int *a, int *const b, int *const c, unsigned char *const s0, unsigned short *const s1,
               unsigned short *const s2)
{
    CHBTrace t(ti);
    t.info(fmt1, *a, *b, *c, *s0, *s1, *s2, self->m_cnt);
    register int i __asm__("r11");
    for (i = 0; i < self->m_l1.count(); i++) {
        if ((*at1(&self->m_l1, i))->f8 == *a && (*at1(&self->m_l1, i))->f16 == *b) {
            t.info(fmt2, (*at1(&self->m_l1, i))->f0);
            C *p = *at1(&self->m_l1, i);
            (*(FnC *)(self->m_vt + 32))(&self->m_vt, p);
            return;
        }
    }
    for (i = 0; i < self->m_l2.count(); i++) {
        if (at2(&self->m_l2, i)->p->f8 == *a && at2(&self->m_l2, i)->p->f16 == *b) {
            t.info(fmt3, at2(&self->m_l2, i)->p->f0);
            C *q = at2(&self->m_l2, i)->p;
            (*(FnC *)(self->m_vt + 32))(&self->m_vt, q);
            if (at2(&self->m_l2, i)->p->f4 == 5) {
                X x;
                X *xp = &x;
                xc(xp);
                x.k = at2(&self->m_l2, i)->p->f0;
                xp->f = 0;
                (*(FnX *)(self->m_vt + 16))(&self->m_vt, xp);
                t.info(fmt4, at2(&self->m_l2, i)->p->f0);
                xd(xp);
            }
            return;
        }
    }
    L1 *l = &self->m_l1;
    C *e = new C;
    if (e)
        e->init(1, self->m_cnt, *a, *b);
    app(l, (C *)e);
    C *d = *last(l);
    d->f24 = *c;
    d->b28 = *s0;
    d->s30 = *s1;
    d->s32 = *s2;
    (*(FnC *)(self->m_vt + 32))(&self->m_vt, (C *)&self->m_cnt);
    Cnt *m = (Cnt *)((char *)self + 0x1bc);
    t.info(fmt5, m->m_cnt);
    s8((char *)self + 0x10c, a);
    s16((char *)self + 0x10c, b);
    m->m_cnt += 1;
}
