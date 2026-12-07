/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CLocal22EC1EPKv=0x08736bb4 _ZN9CLocal22ED1Ev=0x08736bd4 */
#include "CHBTrace.h"

struct CLocal22E {
    CLocal22E(const void *src);
    ~CLocal22E();
    int m_0;
    int m_4;
    int m_8;
    int m_c;
};

struct Ev22E {
    char m_0[20];
    void *m_timer;
};

struct Sink22E {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void put(CLocal22E *l);
};

int timerEq22E(void *a, void *b) __asm__("FUN_080949b0");
extern const CHBTraceInfo trace0898e0a0 __asm__("d_09d06fb4");
extern const char msg0898e0a0[] __asm__("s_096ff748");

class CSms22E {
public:
    void f0898e0a0(Ev22E *ev) __asm__("FUN_0898e0a0");
    int act() __asm__("FUN_0898dfc4");

private:
    char m_0[44];
    Sink22E *m_2c;
    void *m_30;
    char m_34[12];
    int m_40;
    int m_44;
};

void CSms22E::f0898e0a0(Ev22E *ev)
{
    CHBTrace trace(&trace0898e0a0);
    if (timerEq22E(ev->m_timer, m_30)) {
        act();
    } else if (timerEq22E(ev->m_timer, m_34)) {
        trace.info(msg0898e0a0);
        CLocal22E loc((char *)m_2c + 0x94);
        loc.m_0 = m_44;
        m_2c->put(&loc);
    }
}
