/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _ZN16CHBTimerListenerC2Ev=0x0808581c _ZN8CHBTimernwEj=0x0807e738 _ZN8CHBTimerC1EP16CHBTimerListener=0x08094968 _ZN9CHBObjectC2Ev=0x08075388 _ZN9CPDiagSerC1ERK9CHBString=0x085e5808 _ZN13CSPDiagSerStubC2Ev=0x085f2e98 _ZN14CSPDiagSerStubC2Ev=0x085f2e98 _ZN15CReaderListenerC2Ev=0x085e57e4 _ZN17CSPDiagSerClientC2Ev=0x085f3cac _ZN16CSPDiagSerClientC2Ev=0x085f3cac _ZTV9CPDiagSer=0x09594974 _ZN16CHBTimerListenerD2Ev=0x080857fc _ZN9CHBObjectD2Ev=0x080753b4 _ZdlPv=0x0807e414 _ZN9CPDiagSerD1Ev=0x085e571c _ZN9CPDiagSerD0Ev=0x085e5610 _ZN14CSPDiagSerStubD2Ev=0x085f2ecc _ZN15CReaderListenerD2Ev=0x085e55b4 _ZN16CSPDiagSerClientD2Ev=0x085f3cd0 */
#include "CHBString.h"
#include "CHBTrace.h"

#pragma interface

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");

class CHBTimerEvent;

class CHBTimerListener {
public:
    CHBTimerListener();
    virtual ~CHBTimerListener();
    virtual void processEvent(const CHBTimerEvent &event);

private:
    int m_4[3];
};

class CHBTimer {
public:
    CHBTimer(CHBTimerListener *listener);
    void *operator new(unsigned size) throw();
    void start(int milliseconds, int repeat) __asm__("FUN_08094afc");

private:
    int m_0[4];
};

class CHBObject {
public:
    CHBObject();
    virtual ~CHBObject();

private:
    int m_4[4];
};

class CSPDiagSerStub {
public:
    CSPDiagSerStub();
    virtual ~CSPDiagSerStub();
    virtual void slot2();
    virtual void slot3();
    virtual void slot4();
    virtual void slot5();
    virtual void slot6();
    virtual void slot7();
    virtual void slot8();
    virtual void slot9();
    virtual void slot10();
    virtual void slot11();
    virtual void slot12();
    virtual void slot13();
    void setState(const int &state) __asm__("FUN_085f3228");

private:
    int m_4[28];
};

class CReaderListener {
public:
    CReaderListener();
    virtual ~CReaderListener();
    virtual void slot2();

private:
    int m_4[3];
};

class CSPDiagSerClient {
public:
    CSPDiagSerClient();
    virtual ~CSPDiagSerClient();
    virtual void slot2();

private:
    int m_4[3];
};

class CSPDiagSerProxy;

class CPDiagSer : public CSPDiagSerStub, public CHBTimerListener, public CReaderListener, public CSPDiagSerClient, public CHBObject {
public:
    CPDiagSer(const CHBString &device);
    virtual ~CPDiagSer();
    virtual void processTimer();
    virtual void processRead();
    virtual void processResponse();

private:
    int m_184;
    CHBString m_manufacturer;
    CHBString m_device;
    int m_196;
    int m_200[3];
    int m_212;
    int m_216;
    int m_220;
    short m_224;
    CSPDiagSerProxy *m_proxy;
    int m_232;
};

CHBString deviceName(const CHBString &device) __asm__("FUN_085e4e10");
CSPDiagSerProxy *findDiagSerProxy(const char *name) __asm__("FUN_085f3588");

void removeClient(CSPDiagSerProxy *proxy, CSPDiagSerClient *client) __asm__("FUN_085f3610");
void releaseDiagSerProxy(const char *name) __asm__("FUN_085f35b4");

extern const CHBTraceInfo traceSerial __asm__("d_09ce1f24");
extern const char sManufacturer[] __asm__("s_09594cb8");
extern const char sProxyName[] __asm__("s_09594ca4");
extern const char sProxyMissing[] __asm__("s_09594cc8");
extern const char sFile[] __asm__("s_09594d24");

CPDiagSer::CPDiagSer(const CHBString &device)
    : m_184(0), m_manufacturer(sManufacturer), m_device(deviceName(device)), m_196(0), m_212(0), m_216(0), m_220(0), m_224(0),
      m_proxy(findDiagSerProxy(sProxyName)), m_232(0)
{
    CHBTrace trace(&traceSerial);
    setState(2);
    if (m_proxy == 0)
        trace.error(sProxyMissing);
    if (m_proxy == 0)
        hbAssertFailed(87, sFile);
}

CPDiagSer::~CPDiagSer()
{
    removeClient(m_proxy, this);
    releaseDiagSerProxy(sProxyName);
}
