/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _Znwj=0x0807e738 _ZN12CCarPresCtrlC2Ev=0x08075388 _ZN16CCarPresListenerC2Ev=0x0915cc90 _ZN25CCarParkingSystemPresCtrlC1Ev=0x0886b148 _ZTV25CCarParkingSystemPresCtrl=0x09677b00 _ZN27CCarParkingSystemBAPHandlerC1EP16CCarPresListenerP28CCarParkingSystemCDEFHandler=0x088719b4 _ZN28CCarParkingSystemCDEFHandlerC1EP16CCarPresListenerP27CCarParkingSystemBAPHandler=0x0886e2f4 _ZN22CCarSideViewBAPHandlerC1EP16CCarPresListener=0x0886c75c */
#pragma interface
#include "CHBTrace.h"

extern const CHBTraceInfo traceCtor __asm__("d_09cfec88");
extern const char sourceFile[] __asm__("s_09677bf4");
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

class CCarParkingSystemCDEFHandler;

class CCarParkingSystemBAPHandler {
public:
    CCarParkingSystemBAPHandler(CCarPresListener *owner, CCarParkingSystemCDEFHandler *cdef);
    virtual ~CCarParkingSystemBAPHandler();
    void setCDEFHandler(CCarParkingSystemCDEFHandler *cdef) __asm__("FUN_0886eac4");
    char m_pad[56];
};

class CCarParkingSystemCDEFHandler {
public:
    CCarParkingSystemCDEFHandler(CCarPresListener *owner, CCarParkingSystemBAPHandler *bap);
    virtual ~CCarParkingSystemCDEFHandler();
    char m_pad[60];
};

class CCarSideViewBAPHandler {
public:
    CCarSideViewBAPHandler(CCarPresListener *owner);
    virtual ~CCarSideViewBAPHandler();
    char m_pad[40];
};

class CCarParkingSystemPresCtrl : public CCarPresCtrl, public CCarPresListener {
public:
    CCarParkingSystemPresCtrl();
    virtual ~CCarParkingSystemPresCtrl();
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
    char m_pad2[0x138 - 24];
    CCarParkingSystemBAPHandler *m_bap;
    CCarParkingSystemCDEFHandler *m_cdef;
    CCarSideViewBAPHandler *m_sideView;
};

CCarParkingSystemPresCtrl::CCarParkingSystemPresCtrl() : m_bap(0), m_cdef(0), m_sideView(0)
{
    CHBTrace trace(&traceCtor);
    m_bap = new CCarParkingSystemBAPHandler(this, 0);
    m_cdef = new CCarParkingSystemCDEFHandler(this, m_bap);
    m_bap->setCDEFHandler(m_cdef);
    m_sideView = new CCarSideViewBAPHandler(this);
    if (!m_bap)
        hbAssertFailed(64, sourceFile);
    if (!m_cdef)
        hbAssertFailed(65, sourceFile);
}
