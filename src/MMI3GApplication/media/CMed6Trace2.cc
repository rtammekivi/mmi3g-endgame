/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9T08777610C1EPKc=0x087775b0 _ZN9T08777610D1Ev=0x08776dc0 _ZN9T08777610D2Ev=0x08776dc0 */
#include "CHBTrace.h"

extern const CHBTraceInfo trace08793cec __asm__("d_09cf8f5c");
void callee08793cec(char *p, int a, int b, int c, int d, int e, int f, char *g) __asm__("FUN_087cfbd4");
void f08793cec(char *self, int b, int c, int d, int s0, int s1, int s2, int s3) __asm__("FUN_08793cec");

void f08793cec(char *self, int b, int c, int d, int s0, int s1, int s2, int s3)
{
    CHBTrace trace(&trace08793cec);
    char *q = self + 100;
    callee08793cec(self + 0x158, s3, b, c, d, s0, s1, q);
}

extern const CHBTraceInfo trace08793f28 __asm__("d_09cf8efc");
extern const char msg08793f28[] __asm__("s_095f9830");
void callee08793f28a(char *p, int a) __asm__("FUN_087938f8");
void callee08793f28b(char *p, int a) __asm__("FUN_087cd1b0");
void f08793f28(char *self, int a) __asm__("FUN_08793f28");

void f08793f28(char *self, int a)
{
    CHBTrace trace(&trace08793f28);
    int *p = (int *)(self + 64);
    if (p[1]) {
        char *q = self + 0x31c;
        callee08793f28a(q, a);
        callee08793f28b(q, p[1]);
    } else
        trace.error(msg08793f28);
}

struct P08793834 {
    int m_a;
    int m_b;
};
struct S08793834 {
    virtual int v0();
    virtual int v1();
    virtual int v2();
    virtual int v3();
    virtual int v4();
    virtual int v5();
    virtual int v6();
    virtual int v7();
    virtual int v8();
    virtual int v9();
    virtual int v10();
    virtual int v11();
    virtual int v12();
    virtual int v13();
    virtual int v14();
    virtual int v15();
    virtual int v16();
    virtual int v17();
    virtual int v18();
    virtual int v19();
    virtual int v20();
    virtual int v21();
    virtual int v22();
    virtual void v23();
    char m_4[16];
    int m_20;
    int m_24;
    int m_28;
};
void f08793834(S08793834 *self, const P08793834 *p, int c) __asm__("FUN_08793834");

void f08793834(S08793834 *self, const P08793834 *p, int c)
{
    if (self->v15() == 0) {
        self->v23();
        *(P08793834 *)&self->m_20 = *p;
        self->m_28 = c;
    }
}

extern const CHBTraceInfo trace0879d230 __asm__("d_09cf934c");
extern const char msg0879d230a[] __asm__("s_095ffc98");
extern const char msg0879d230b[] __asm__("s_095ffcc4");
struct L0879d230 {
    virtual void v0(int a, int state);
};
struct S0879d230 {
    char m_0[16];
    int m_16;
    char m_20[4];
    L0879d230 *m_24;
};
void f0879d230(S0879d230 *self, int a) __asm__("FUN_0879d230");

void f0879d230(S0879d230 *self, int a)
{
    CHBTrace trace(&trace0879d230);
    switch (self->m_16) {
    case 0:
        trace.info(msg0879d230a);
        break;
    case 1:
        trace.info(msg0879d230b);
        break;
    }
    if (self->m_24)
        self->m_24->v0(a, self->m_16);
}

extern const CHBTraceInfo trace08777610 __asm__("d_09cf7e40");
struct T08777610 {
    char m_d[36];
    T08777610(const char *p);
    ~T08777610();
};
struct S08777610 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4(T08777610 *t);
};
struct O08777610 {
    char m_0[20];
    S08777610 m_20;
};
void h08777610(S08777610 *s, unsigned v) __asm__("FUN_0918f940");
void f08777610(O08777610 *self) __asm__("FUN_08777610");

void f08777610(O08777610 *self)
{
    CHBTrace trace(&trace08777610);
    S08777610 *s = &self->m_20;
    T08777610 t((const char *)s + 108);
    h08777610(s, 0xc0000003);
    s->v4(&t);
}
