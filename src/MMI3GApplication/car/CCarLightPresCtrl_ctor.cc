/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _Znwj=0x0807e738 _ZN12CCarPresCtrlC2Ev=0x08075388 _ZN16CCarPresListenerC2Ev=0x0915a014 _ZN17CCarLightPresCtrlC1Ev=0x08866294 _ZTV17CCarLightPresCtrl=0x096757c4 _ZN19CCarLightBAPHandlerC1EP16CCarPresListener=0x0886a64c _ZN20CCarLightCDEFHandlerC1EP16CCarPresListener=0x08868484 */
#pragma interface
#include "CHBTrace.h"

extern const CHBTraceInfo traceCtor __asm__("d_09cfe970");
extern const char sourceFile[] __asm__("s_096758a8");
void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
void *operator new(unsigned int size) throw();

class CCarPresCtrl {
public:
    CCarPresCtrl();
    virtual ~CCarPresCtrl();
    char m_pad[16];
};

class CCarPresListener {
public:
    CCarPresListener();
    virtual ~CCarPresListener();
};

class CCarLightBAPHandler {
public:
    CCarLightBAPHandler(CCarPresListener *owner);
    virtual ~CCarLightBAPHandler();
    char m_pad[68];
};

class CCarLightCDEFHandler {
public:
    CCarLightCDEFHandler(CCarPresListener *owner);
    virtual ~CCarLightCDEFHandler();
    char m_pad[44];
};

class CCarLightPresCtrl : public CCarPresCtrl, public CCarPresListener {
public:
    CCarLightPresCtrl();
    virtual ~CCarLightPresCtrl();
    virtual void k0();
    virtual void k1();
    virtual void k2();
    virtual void k3();
    virtual void k4();
    virtual void k5();
    virtual void k6();
    virtual void k7();
    virtual void k8();
    virtual void k9();
    virtual void k10();
    virtual void k11();
    virtual void k12();
    virtual void k13();
    virtual void k14();
    char m_pad2[0x130 - 24];
    CCarLightBAPHandler *m_bap;
    CCarLightCDEFHandler *m_cdef;
};

CCarLightPresCtrl::CCarLightPresCtrl() : m_bap(0), m_cdef(0)
{
    CHBTrace trace(&traceCtor);
    m_bap = new CCarLightBAPHandler(this);
    m_cdef = new CCarLightCDEFHandler(this);
    if (!m_bap)
        hbAssertFailed(55, sourceFile);
    if (!m_cdef)
        hbAssertFailed(56, sourceFile);
}
