/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

extern const CHBTraceInfo trace08793c3c __asm__("d_09cf8f2c");
void callee08793c3c(char *p, int a) __asm__("FUN_087cc784");
void f08793c3c(char *self, int a) __asm__("FUN_08793c3c");

void f08793c3c(char *self, int a)
{
    CHBTrace trace(&trace08793c3c);
    callee08793c3c(self + 0x15c, a);
}

extern const CHBTraceInfo trace087b2544 __asm__("d_09cf9c30");
extern const char vt087b2544[] __asm__("d_0960c2d4");
extern const char str087b2544a[] __asm__("s_0960c324");
extern const char str087b2544b[] __asm__("s_0960c330");
extern const char dat087b2544[] __asm__("d_0960c324");
void base087b2544(void *self) __asm__("FUN_08c781e8");
int open087b2544(const char *s, int n) __asm__("FUN_0804cc5c");

struct T087b2544 {
    const char *m_vt;
    char m_4[40];
    int m_44;
};
void ctor087b2544(T087b2544 *self) __asm__("FUN_087b2544");

void ctor087b2544(T087b2544 *self)
{
    base087b2544(self);
    self->m_vt = vt087b2544;
    self->m_44 = 0;
    CHBTrace trace(&trace087b2544);
    int h = open087b2544(str087b2544a, 128);
    self->m_44 = h;
    if (h == 0)
        trace.error(str087b2544b);
}

extern const CHBTraceInfo trace08770a84 __asm__("d_09cf7828");
extern void *const g08770a84 __asm__("d_09a39684");
void h08770a84(void *o, int v) __asm__("FUN_08770a28");
int f08770a84(int a) __asm__("FUN_08770a84");

int f08770a84(int a)
{
    CHBTrace trace(&trace08770a84);
    void *o = g08770a84;
    if (o) {
        if (a)
            h08770a84(o, 1);
        else
            h08770a84(o, 0);
    }
    return 0;
}

extern const CHBTraceInfo trace087c03d8 __asm__("d_09cfa1bc");

struct Obj087c03d8 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
};
struct Sub087c03d8 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11(int a, int b);
};
struct L087c03d8 {
    int m_count;
};
struct T087c03d8 {
    char m_0[8];
    L087c03d8 m_list;
    char m_c[36];
    Sub087c03d8 *m_48;
};
Obj087c03d8 *const &at087c03d8(L087c03d8 *l, int i) __asm__("FUN_087bcff0");
void clear087c03d8(L087c03d8 *l) __asm__("FUN_087c039c");
void f087c03d8(T087c03d8 *self) __asm__("FUN_087c03d8");

void f087c03d8(T087c03d8 *self)
{
    CHBTrace trace(&trace087c03d8);
    for (int i = 0; i < self->m_list.m_count; i++) {
        if (at087c03d8(&self->m_list, i))
            at087c03d8(&self->m_list, i)->v4();
    }
    clear087c03d8(&self->m_list);
    if (self->m_48) {
        self->m_48->v11(0, 0);
        self->m_48 = 0;
    }
}

extern const CHBTraceInfo trace087c3114 __asm__("d_09cfa27c");
extern const char msg087c3114a[] __asm__("s_09613cb0");
extern const char msg087c3114b[] __asm__("s_09613cd0");
struct S087c3114;
struct O087c3114 {
    virtual void v0();
    virtual void v1();
    virtual int v2(S087c3114 *s, int a, int b, int c, int d, int e, int f, int g);
};
struct S087c3114 {
    char m_0[16];
    int m_16;
};
void f087c3114(S087c3114 *self, O087c3114 *o, int a, int b, int s0, int s1, int s2, int s3, int s4) __asm__("FUN_087c3114");

void f087c3114(S087c3114 *self, O087c3114 *o, int a, int b, int s0, int s1, int s2, int s3, int s4)
{
    CHBTrace trace(&trace087c3114);
    if (self->m_16 == 0) {
        if (o)
            self->m_16 = o->v2(self, a, b, s0, s1, s2, s3, s4);
        else
            trace.warning(msg087c3114a);
    } else
        trace.warning(msg087c3114b);
}

extern const CHBTraceInfo trace087a4f48 __asm__("d_09cf95fc");
extern const char msg087a4f48a[] __asm__("s_09603a20");
extern const char msg087a4f48b[] __asm__("s_09603a40");
struct S087a4f48;
struct O087a4f48 {
    virtual void v0();
    virtual void v1();
    virtual int v2(S087a4f48 *s, int a, int b, int c, int d, int e, int f, int g);
};
struct S087a4f48 {
    char m_0[16];
    int m_16;
};
void f087a4f48(S087a4f48 *self, O087a4f48 *o, int a, int b, int s0, int s1, int s2, int s3, int s4) __asm__("FUN_087a4f48");

void f087a4f48(S087a4f48 *self, O087a4f48 *o, int a, int b, int s0, int s1, int s2, int s3, int s4)
{
    CHBTrace trace(&trace087a4f48);
    if (self->m_16 == 0) {
        if (o)
            self->m_16 = o->v2(self, a, b, s0, s1, s2, s3, s4);
        else
            trace.warning(msg087a4f48a);
    } else
        trace.warning(msg087a4f48b);
}

extern const CHBTraceInfo trace087728e4 __asm__("d_09cf793c");

struct Obj087728e4 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
};
struct Sub087728e4 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11(int a, int b);
};
struct L087728e4 {
    int m_count;
};
struct T087728e4 {
    char m_0[8];
    L087728e4 m_list;
    char m_c[36];
    Sub087728e4 *m_48;
};
Obj087728e4 *const &at087728e4(L087728e4 *l, int i) __asm__("FUN_0876f9d8");
void clear087728e4(L087728e4 *l) __asm__("FUN_087728a8");
void f087728e4(T087728e4 *self) __asm__("FUN_087728e4");

void f087728e4(T087728e4 *self)
{
    CHBTrace trace(&trace087728e4);
    for (int i = 0; i < self->m_list.m_count; i++) {
        if (at087728e4(&self->m_list, i))
            at087728e4(&self->m_list, i)->v4();
    }
    clear087728e4(&self->m_list);
    if (self->m_48) {
        self->m_48->v11(0, 0);
        self->m_48 = 0;
    }
}

extern const CHBTraceInfo trace087b4814 __asm__("d_09cf9d08");

struct Obj087b4814 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
};
struct Sub087b4814 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11(int a, int b);
};
struct L087b4814 {
    int m_count;
};
struct T087b4814 {
    char m_0[8];
    L087b4814 m_list;
    char m_c[36];
    Sub087b4814 *m_48;
};
Obj087b4814 *const &at087b4814(L087b4814 *l, int i) __asm__("FUN_087b4390");
void clear087b4814(L087b4814 *l) __asm__("FUN_087b47d8");
void f087b4814(T087b4814 *self) __asm__("FUN_087b4814");

void f087b4814(T087b4814 *self)
{
    CHBTrace trace(&trace087b4814);
    for (int i = 0; i < self->m_list.m_count; i++) {
        if (at087b4814(&self->m_list, i))
            at087b4814(&self->m_list, i)->v4();
    }
    clear087b4814(&self->m_list);
    if (self->m_48) {
        self->m_48->v11(0, 0);
        self->m_48 = 0;
    }
}

extern const CHBTraceInfo trace087d0a28 __asm__("d_09cfa4a4");

struct Obj087d0a28 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
};
struct Sub087d0a28 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11(int a, int b);
};
struct L087d0a28 {
    int m_count;
};
struct T087d0a28 {
    char m_0[8];
    L087d0a28 m_list;
    char m_c[36];
    Sub087d0a28 *m_48;
};
Obj087d0a28 *const &at087d0a28(L087d0a28 *l, int i) __asm__("FUN_087cffd0");
void clear087d0a28(L087d0a28 *l) __asm__("FUN_087d09ec");
void f087d0a28(T087d0a28 *self) __asm__("FUN_087d0a28");

void f087d0a28(T087d0a28 *self)
{
    CHBTrace trace(&trace087d0a28);
    for (int i = 0; i < self->m_list.m_count; i++) {
        if (at087d0a28(&self->m_list, i))
            at087d0a28(&self->m_list, i)->v4();
    }
    clear087d0a28(&self->m_list);
    if (self->m_48) {
        self->m_48->v11(0, 0);
        self->m_48 = 0;
    }
}
