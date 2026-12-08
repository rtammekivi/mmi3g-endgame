/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

extern const CHBTraceInfo traceA __asm__("d_09cfd394");
extern const char msgA[] __asm__("s_096631ec");

extern const CHBTraceInfo trace08836b88 __asm__("d_09cfd388");
extern const char msg08836b88[] __asm__("s_09663220");
extern const CHBTraceInfo trace08836c14 __asm__("d_09cfd37c");
extern const char msg08836c14[] __asm__("s_09663258");
extern const CHBTraceInfo trace08836ca0 __asm__("d_09cfd370");
extern const char msg08836ca0[] __asm__("s_09663290");
extern const CHBTraceInfo trace08836d2c __asm__("d_09cfd364");
extern const char msg08836d2c[] __asm__("s_096632c0");

struct Item {
    int m_0;
};

struct Dev {
    char m_0[140];
    Item m_8c;
    char m_90[192];
    int m_150;
};

class CBthsHmiCtrl {
public:
    int bthsId() const __asm__("FUN_08825314");
};

class Pb {
public:
    virtual ~Pb();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void request5(const Item &item, const int &state);
    virtual void request6(const Item &item, const int &state);
    virtual void request7(const Item &item, const int &state);
    virtual void request8(const Item &item, const int &state);
    virtual void request9(const Item &item, const int &state);
    void onA() __asm__("FUN_08836afc");
    void on08836b88() __asm__("FUN_08836b88");
    void on08836c14() __asm__("FUN_08836c14");
    void on08836ca0() __asm__("FUN_08836ca0");
    void on08836d2c() __asm__("FUN_08836d2c");

private:
    char m_4[16];
    Dev *m_20;
    char m_24[744];
    CBthsHmiCtrl *m_300;
};

void Pb::onA()
{
    CHBTrace trace(&traceA);
    if (trace.isEnabled(64))
        trace.debug(msgA, m_300->bthsId());
    Dev *d = m_20;
    int state = d->m_150;
    const Item &item = d->m_8c;
    if (d->m_150 == 2) {
        if (state == 2)
            request5(item, state);
    }
}

void Pb::on08836b88()
{
    CHBTrace trace(&trace08836b88);
    if (trace.isEnabled(64))
        trace.debug(msg08836b88, m_300->bthsId());
    char *d = (char *)m_20;
    int state = *(int *)(d + 340);
    const Item &item = *(const Item *)(d + 176);
    if (*(int *)(d + 340) == 2) {
        if (state == 2)
            request6(item, state);
    }
}

void Pb::on08836c14()
{
    CHBTrace trace(&trace08836c14);
    if (trace.isEnabled(64))
        trace.debug(msg08836c14, m_300->bthsId());
    char *d = (char *)m_20;
    int state = *(int *)(d + 344);
    const Item &item = *(const Item *)(d + 212);
    if (*(int *)(d + 344) == 2) {
        if (state == 2)
            request7(item, state);
    }
}

void Pb::on08836ca0()
{
    CHBTrace trace(&trace08836ca0);
    if (trace.isEnabled(64))
        trace.debug(msg08836ca0, m_300->bthsId());
    char *d = (char *)m_20;
    int state = *(int *)(d + 352);
    const Item &item = *(const Item *)(d + 248);
    if (*(int *)(d + 352) == 2) {
        if (state == 2)
            request8(item, state);
    }
}

void Pb::on08836d2c()
{
    CHBTrace trace(&trace08836d2c);
    if (trace.isEnabled(64))
        trace.debug(msg08836d2c, m_300->bthsId());
    char *d = (char *)m_20;
    int state = *(int *)(d + 348);
    const Item &item = *(const Item *)(d + 284);
    if (*(int *)(d + 348) == 2) {
        if (state == 2)
            request9(item, state);
    }
}
