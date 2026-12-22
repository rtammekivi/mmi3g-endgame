/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-optimize-sibling-calls -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN6C9c70b7onEventERK6SEv9c7=0x089c7084 */
#include "CHBTrace.h"

extern const CHBTraceInfo tr_09d08c64 __asm__("d_09d08c64");
extern const char str_0971d3a0[] __asm__("s_0971d3a0");
extern "C" int fn_08c6f78c(void *p) __asm__("FUN_08c6f78c");
extern "C" int fn_08c6f774(void *p) __asm__("FUN_08c6f774");
extern "C" void fn_089c6b88(void *p, unsigned short a) __asm__("FUN_089c6b88");
extern "C" void fn_089c6fc8(void *p, unsigned short a) __asm__("FUN_089c6fc8");

struct SSub9c7 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4(const int &);
    char pad[108 - 4];
    int m_6c;
    const int &get6c() const { return m_6c; }
};

struct SEvSub9c7 {
    int type;
    unsigned short pad4;
    unsigned short port;
    int a;
    int b;
    const unsigned short &getPort() const { return port; }
    int valA() const { return a; }
    int valB() const { return b; }
};

struct SEv9c7 {
    char pad[20];
    SEvSub9c7 sub;
};

struct B0_9c7 {
    virtual void bv0();
    char pad0[16];
};

struct C9c70b : B0_9c7, SSub9c7 {
    char pad1[0xc4 - 20 - sizeof(SSub9c7)];
    void *m_c4;
    void onEvent(const SEv9c7 &ev);
};

void C9c70b::onEvent(const SEv9c7 &ev) {
    CHBTrace trace(&tr_09d08c64);
    int val = 0;
    int t = ev.sub.type;
    switch (t) {
    case 11:
        v4(3);
        if (fn_08c6f78c(m_c4) != 1) {
            val = get6c();
            v4(0);
            v4(val);
        }
        break;
    case 12:
        v4(2);
        if (fn_08c6f774(m_c4) != 1) {
            val = get6c();
            v4(0);
            v4(val);
        }
        break;
    case 4:
    case 14:
        fn_089c6b88(this, ev.sub.port);
        break;
    case 1:
    case 7:
        fn_089c6fc8(this, ev.sub.port);
        break;
    default:
        trace.warning(str_0971d3a0, t, ev.sub.getPort(), ev.sub.valA(), ev.sub.valB());
        break;
    }
}
