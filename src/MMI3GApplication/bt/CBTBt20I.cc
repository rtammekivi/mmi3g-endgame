/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringD1Ev=0x08077774 _ZN12CBrowserDtorD1Ev=0x0881fd6c _ZN5BListD1Ev=0x0881fae4 _ZTV12CBrowserDtor=0x096577e8 _ZN12CBrowserDtorD0Ev=0x0881fcbc _ZdlPv=0x0807e414 */
#pragma interface
#include "CHBTrace.h"
#include "CHBString.h"

struct BItem {
    virtual ~BItem();
};

struct BList {
    ~BList();
    BItem *&at(int i) __asm__("FUN_0881fca4");
    int m_count;
    int m_cap;
    BItem **m_data;
    BItem *m_dflt;
};

struct CBrowserDtorBase {
    virtual void s0();
    int m_4[2];
};

struct CBrowserDtor : public CBrowserDtorBase {
    virtual ~CBrowserDtor();
    CHBString m_c;
    int m_10[2];
    CHBString m_18;
    CHBString m_1c;
    CHBString m_20;
    CHBString m_24;
    CHBString m_28;
    CHBString m_2c;
    int m_30;
    BList m_34;
};

extern const CHBTraceInfo trace0881fd6c __asm__("d_09cfc8a0");

CBrowserDtor::~CBrowserDtor()
{
    CHBTrace trace(&trace0881fd6c);
    for (int i = 0; i < m_34.m_count; i++) {
        BItem *o = m_34.at(i);
        if (o)
            delete o;
    }
}
