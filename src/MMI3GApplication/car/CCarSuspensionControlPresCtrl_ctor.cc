/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _Znwj=0x0807e738 _ZN12CCarPresCtrlC2Ev=0x08075388 _ZN16CCarPresListenerC2Ev=0x0916399c _ZN29CCarSuspensionControlPresCtrlC1Ev=0x088752c0 _ZTV29CCarSuspensionControlPresCtrl=0x0967dbb4 _ZN31CCarSuspensionControlBAPHandlerC1EP16CCarPresListener=0x08879440 _ZN32CCarSuspensionControlCDEFHandlerC1EP16CCarPresListener=0x08876a1c */
#pragma interface
#include "CHBTrace.h"

extern const CHBTraceInfo traceCtor __asm__("d_09cff204");
extern const char sourceFile[] __asm__("s_0967dcc4");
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

class CCarSuspensionControlBAPHandler {
public:
    CCarSuspensionControlBAPHandler(CCarPresListener *owner);
    virtual ~CCarSuspensionControlBAPHandler();
    char m_pad[40];
};

class CCarSuspensionControlCDEFHandler {
public:
    CCarSuspensionControlCDEFHandler(CCarPresListener *owner);
    virtual ~CCarSuspensionControlCDEFHandler();
    char m_pad[36];
};

class CCarSuspensionControlPresCtrl : public CCarPresCtrl, public CCarPresListener {
public:
    CCarSuspensionControlPresCtrl();
    virtual ~CCarSuspensionControlPresCtrl();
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
    virtual void k15();
    char m_pad2[0x18c - 24];
    CCarSuspensionControlBAPHandler *m_bap;
    CCarSuspensionControlCDEFHandler *m_cdef;
};

CCarSuspensionControlPresCtrl::CCarSuspensionControlPresCtrl() : m_bap(0), m_cdef(0)
{
    CHBTrace trace(&traceCtor);
    m_bap = new CCarSuspensionControlBAPHandler(this);
    m_cdef = new CCarSuspensionControlCDEFHandler(this);
    if (!m_bap)
        hbAssertFailed(63, sourceFile);
    if (!m_cdef)
        hbAssertFailed(64, sourceFile);
}
