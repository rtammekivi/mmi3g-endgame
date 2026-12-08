/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

class CBthsHmiCtrl27B {
public:
    int bthsId() const __asm__("FUN_08825314");
};

struct Cnt27B {
    int m_0[3];
    int count;
    unsigned val;
    int flag;
};

struct Link27B {
    char m_0[32];
    char *listener;
};

class CBthsPhonebook27B {
public:
    void f0883717c(const unsigned *a) __asm__("FUN_0883717c");

private:
    char m_0[0x2fc];
    int m_2fc;
    CBthsHmiCtrl27B *m_hmi;
};

extern const CHBTraceInfo trace0883717c __asm__("d_09cfd634");
extern const char msg0883717c[] __asm__("s_09663400");

void CBthsPhonebook27B::f0883717c(const unsigned *a)
{
    CHBTrace trace(&trace0883717c);
    if (trace.isEnabled(64))
        trace.debug(msg0883717c, m_hmi->bthsId());
    Cnt27B *c = (Cnt27B *)(0xbc + (int)this);
    c->count = c->count + 1;
    unsigned v = *a;
    c->val = v;
    if (v > 20)
        c->val = 20;
    c->flag = 1;
    char *proxy = ((Link27B *)((char *)m_hmi + 0x114))->listener;
    if (proxy)
        (*(int (**)(char *, int, int, int))(*(char **)proxy + 0x1b0))(proxy, 0, c->count, 1);
    __asm__("" ::: "memory");
    proxy = ((Link27B *)((char *)m_hmi + 0x114))->listener;
    if (proxy)
        (*(int (**)(char *, int, int, int, unsigned, int))(*(char **)proxy + 0x1b8))(proxy, 0, c->count, 1, c->val, 20);
}
