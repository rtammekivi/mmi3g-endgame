/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

class CBthsHmiCtrl24B {
public:
    int bthsId() const __asm__("FUN_08825314");

    char m_0[0x134];
    char *m_134;
};

struct Count24C {
    int m_0[9];
    int count;
    unsigned limit;
    int flag;
};

typedef void (*Fn24B)(char *, int, int, int);

extern const CHBTraceInfo trace08837444 __asm__("d_09cfd604");
extern const char msg08837444[] __asm__("s_096634d0");

class CBthsPhonebook24B {
public:
    void f08837444(const unsigned *a) __asm__("FUN_08837444");

private:
    char m_0[0xbc];
    Count24C m_bc;
    char m_ec[0x300 - 0xec];
    CBthsHmiCtrl24B *m_hmi;
};

void CBthsPhonebook24B::f08837444(const unsigned *a)
{
    CHBTrace trace(&trace08837444);
    if (trace.isEnabled(64))
        trace.debug(msg08837444, m_hmi->bthsId());
    Count24C *c = &m_bc;
    c->count++;
    unsigned v = *a;
    c->limit = v;
    if (v > 20)
        c->limit = 20;
    c->flag = 1;
    register CBthsHmiCtrl24B *h __asm__("r0") = m_hmi;
    char *proxy = h->m_134;
    if (proxy) {
        register Fn24B fn __asm__("r0") = (Fn24B)(*(int **)proxy)[0x1b0 / 4];
        fn(proxy, 2, c->count, 1);
    }
}
