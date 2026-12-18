/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9L0897c640C1EPv=0x087366f8 _ZN9L0897c640D1Ev=0x08736718 */
#include "CHBTrace.h"

extern const CHBTraceInfo trace0897c640 __asm__("d_09d0632c");

struct L0897c640 {
    L0897c640(void *src);
    ~L0897c640();
    int m_0;
    int m_pad[3];
};

struct O0897c640 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void send(L0897c640 *l);
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void level(int v);
    void handle(const int &code) __asm__("FUN_0897c640");
};

void O0897c640::handle(const int &code)
{
    CHBTrace trace(&trace0897c640);
    L0897c640 l((char *)this + 108);
    l.m_0 = code;
    send(&l);
    if (code == 11)
        level(0xff);
}
