/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

extern const CHBTraceInfo trace9cd9930 __asm__("d_09cd9930");
extern const char text94ec268[] __asm__("s_094ec268");
extern const char text94ec270[] __asm__("s_094ec270");
extern const char text94ec278[] __asm__("s_094ec278");
extern const char fileBrowser[] __asm__("s_094ec4c0");
void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");

struct Impl4 {
    char m_0[20];
    int m_20;
    char m_24[12];
    int m_36;
    void f083aae44(int a) __asm__("FUN_083aae44");
};

void c083aae44(int o, int a, int x) __asm__("FUN_08f64858");

void Impl4::f083aae44(int a)
{
    CHBTrace trace(&trace9cd9930);
    trace.info(text94ec278, a ? text94ec268 : text94ec270);
    c083aae44(m_36, a, m_20);
}

struct BrowserProxy4 {
    virtual int v0();
    virtual int v1();
    virtual int v2();
    virtual int v3();
    virtual int v4(void *self);
};

int f083abde0(void *self, BrowserProxy4 **p) __asm__("FUN_083abde0");

int f083abde0(void *self, BrowserProxy4 **p)
{
    if (p == 0) {
        hbAssertFailed(134, fileBrowser);
        return 2;
    }
    return (*p)->v4(self);
}

struct ProxyState {
    struct Target {
        virtual void v0();
        virtual void v1();
        virtual void v2(const void *ev);
    } *m_0;
    int m_4;
};

struct ProxyEvent {
    int m_0;
    int m_4;
    int m_8;
};

void f083abcec(void *self, ProxyState *p, const ProxyEvent *ev) __asm__("FUN_083abcec");

void f083abcec(void *self, ProxyState *p, const ProxyEvent *ev)
{
    if (p == 0) {
        hbAssertFailed(90, fileBrowser);
        return;
    }
    if (ev == 0) {
        hbAssertFailed(90, fileBrowser);
        return;
    }
    if (ev->m_0 != 1) {
        if (ev->m_0 == 2)
            p->m_4 = ev->m_8;
    } else
        p->m_4 = 0;
    p->m_0->v2(ev);
}
