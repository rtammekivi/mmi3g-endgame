#ifndef MOIP_CHBMOSTOVERIPDAEMONINTERFACEIMPLEX_H
#define MOIP_CHBMOSTOVERIPDAEMONINTERFACEIMPLEX_H

#include "CHBMOSTOverIPManager.h"

#pragma interface

class CMoipDaemonStub {
public:
    CMoipDaemonStub();
    virtual ~CMoipDaemonStub();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();

private:
    int m_4[26];
};

class CMoipDeviceStub {
public:
    CMoipDeviceStub();
    virtual ~CMoipDeviceStub();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();

private:
    int m_4[26];
};

class CHBMostOverIPDaemonInterfaceImplEx : public CMoipDaemonStub, public CMoipObject, public CMoipDeviceStub {
public:
    CHBMostOverIPDaemonInterfaceImplEx(IMoipConfiguration &configuration);
    virtual ~CHBMostOverIPDaemonInterfaceImplEx();

private:
    CHBMOSTOverIPManager *m_manager;
};

class CMoipDaemon : public CHBMostOverIPDaemonInterfaceImplEx {
public:
    CMoipDaemon();
    virtual ~CMoipDaemon();
};

class CMoipConfiguration : public IMoipConfiguration {
public:
    virtual int options();
    virtual IMoipPort *port();
};

extern CMoipConfiguration moipConfiguration __asm__("d_09a75948");

#endif
