/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

extern const CHBTraceInfo trace9ce1948 __asm__("d_09ce1948");
extern const CHBTraceInfo trace9ce1bb8 __asm__("d_09ce1bb8");
extern const char text958cb90[] __asm__("s_0958cb90");

struct ExtIface {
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
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19(const int &a, const int &b, const int &c);
};

struct ExtDev {
    char m_0[4];
    ExtIface *m_4;
    char m_8[36];
    void *m_44;
    char m_48[8];
    int m_56;
    char m_60[240];
    int m_300;
    char m_304[4];
    int m_308;
    void f085d25b8(const int a, const int b, const int c) __asm__("FUN_085d25b8");
};

void ExtDev::f085d25b8(const int a, const int b, const int c)
{
    CHBTrace trace(&trace9ce1948);
    m_4->v19(a, b, c);
}

struct ExtSink {
    virtual void v0();
    virtual void v1(int a, int b);
};

struct ExtDev2 {
    char m_0[8];
    ExtSink *m_8;
    char m_12[36];
    void *m_48;
    int m_52;
    char m_56[36];
    int m_92;
    void f085d307c() __asm__("FUN_085d307c");
};

void ExtDev2::f085d307c()
{
    CHBTrace trace(&trace9ce1bb8);
    int m = 0;
    switch (m_92) {
    case 0:
        m = 0;
        break;
    case 1:
        m = 1;
        break;
    case 2:
        m = 2;
        break;
    case 3:
        m = 3;
        break;
    case 4:
        m = 4;
        break;
    case 5:
        m = 4;
        break;
    }
    trace.info(text958cb90, m);
    m_8->v1(m, 0);
}
