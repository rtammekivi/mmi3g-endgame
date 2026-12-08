/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN1TC1Ev=0x09182524 _ZN1TD1Ev=0x09182574 */
#include "CHBTrace.h"

extern const CHBTraceInfo trace08790b70 __asm__("d_09cf8c1c");
extern const char fmt08790b70[] __asm__("s_095f7708");
extern const char warn08790b70[] __asm__("s_095f7764");

struct T {
    T();
    ~T();
    long long m_0;
    int m_8;
};

struct Rec08790b70 {
    int m_0;
    int m_4;
    int m_8;
    int m_c;
    int m_10;
    int m_14;
};

struct Src08790b70 {
    char m_pad[104];
    Rec08790b70 m_68;
    char m_pad80[0x138 - 104 - sizeof(Rec08790b70)];
    int m_138;
};

struct Sink08790b70 {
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
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14(T *t);
};

struct Blk1 {
    char m_pad[52];
    long long m_34;
};

struct Blk2 {
    char m_pad[8];
    long long m_8;
};

struct Cls08790b70 {
    void f() __asm__("FUN_08790b70");

    char m_pad0[8];
    Sink08790b70 *m_8;
    char m_pad0c[4];
    Src08790b70 *m_10;
    char m_pad14[0x77c - 0x14];
    char m_77c[52];
    long long m_7b0;
    char m_pad7b8[12];
    long long m_7c4;
};

void Cls08790b70::f()
{
    CHBTrace trace(&trace08790b70);
    Src08790b70 *s = m_10;
    if (s->m_138 == 2) {
        Rec08790b70 *r = &s->m_68;
        trace.info(fmt08790b70, r->m_0, r->m_4, r->m_c / 1000, r->m_10, r->m_14);
        T t;
        t.m_0 = (unsigned)r->m_4;
        t.m_8 = r->m_c;
        ((Blk1 *)((char *)this + 0x77c))->m_34 = (unsigned)r->m_4;
        ((Blk2 *)((char *)this + 0x7bc))->m_8 = (unsigned)r->m_4;
        m_8->v14(&t);
    } else {
        trace.warning(warn08790b70);
    }
}
