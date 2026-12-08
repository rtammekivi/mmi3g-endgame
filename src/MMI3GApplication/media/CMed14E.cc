/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN9O0879abf0C1EPv=0x09182560 _ZN9O0879abf0D1Ev=0x09182574 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"
#include "CHBString.h"

extern const CHBTraceInfo trace0879abf0 __asm__("d_09cf9304");
extern const char s0_0879abf0[] __asm__("s_095fe4cc");
extern const char s1_0879abf0[] __asm__("s_095fe4c8");

class Obj0879abf0;
typedef void (*Fn7)(Obj0879abf0 *, int *);

struct O0879abf0 {
    O0879abf0(void *p);
    ~O0879abf0();
    long long m_0;
    int m_8;
};

class Obj0879abf0 {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7(int *p);
    char m_pad[0x170 - 4];
    char m_170[1];
};

struct Sub0879abf0 {
    char pad0[28];
    long long m_28;
    long long m_36;
    long long m_44;
    int m_52;
    int m_56;
};

struct Part0879abf0 {
    void a0879abf0(const long long *p) __asm__("FUN_08795548");
};

class Cls0879abf0 {
public:
    void f0879abf0(const long long *a, const int *b) __asm__("FUN_0879abf0");

    char m_pad0[8];
    Obj0879abf0 *m_8;
};

void Cls0879abf0::f0879abf0(const long long *a, const int *b)
{
    CHBTrace trace(&trace0879abf0);
    trace.info(s0_0879abf0, *a, *b);
    Obj0879abf0 *obj = m_8;
    int vt = *(int *)obj;
    int x = 2;
    (*(Fn7 *)(vt + 28))(obj, &x);
    O0879abf0 o(m_8->m_170);
    Sub0879abf0 *s = (Sub0879abf0 *)((char *)this + 0x5bc);
    s->m_52 = 1;
    s->m_28 = o.m_0;
    s->m_36 = *a;
    s->m_56 = *b;
    *(CHBString *)((char *)this + 0x5fc) = s1_0879abf0;
    s->m_44 = 0;
    long long c = *a;
    ((Part0879abf0 *)((char *)this + 48))->a0879abf0(&c);
}
