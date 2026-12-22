/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN16CHBTimerListenerC2Ev=0x0808581c _ZN8CHBTimernwEj=0x0807e738 _ZN8CHBTimerC1EP16CHBTimerListener=0x08094968 _ZN9CHBObjectC2Ev=0x08075388 _ZN16CKeyPanelDevCtrlC1Ev=0x085fb92c _ZN20CKeyPanelDevCtrlStubC2Ev=0x08707ab4 _ZN22CKeyPanelProcessClientC2Ev=0x085fb908 _ZN15CKeyPanelWorkerC1EP16CKeyPanelDevCtrl=0x085fcdc0 _ZTV16CKeyPanelDevCtrl=0x0959aa34 _ZN16CHBTimerListenerD2Ev=0x080857fc _ZN9CHBObjectD2Ev=0x080753b4 _ZdlPv=0x0807e414 _ZN16CKeyPanelDevCtrlD1Ev=0x085fb840 _ZN16CKeyPanelDevCtrlD0Ev=0x085fb744 _ZN20CKeyPanelDevCtrlStubD2Ev=0x08707b00 _ZN22CKeyPanelProcessClientD2Ev=0x085fb6f8 _ZN15CKeyPanelWorkerD1Ev=0x085fcd40 */
#include "CHBTrace.h"

#pragma interface

enum { INVALID_PROCESS = 32767 };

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
    ~CHBTimer();
    void *operator new(unsigned size) throw();
    void start(int milliseconds, int repeat) __asm__("FUN_08094afc");
    void stop() __asm__("FUN_08094a38");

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

class CKeyPanelDevCtrlStub {
public:
    CKeyPanelDevCtrlStub();
    virtual ~CKeyPanelDevCtrlStub();
    virtual void slot2();
    virtual void slot3();
    virtual void slot4();
    virtual void slot5();
    virtual void requestSetIllumination(const int &keyboard, const int &key, const int &light);
    virtual void slot7();
    virtual void slot8();

private:
    int m_4[34];
};

class CKeyPanelProcessClient {
public:
    CKeyPanelProcessClient();
    virtual ~CKeyPanelProcessClient();
    virtual void processStarted();

private:
    int m_4[3];
};

class CKeyPanelDevCtrl;

class CKeyPanelWorker {
public:
    CKeyPanelWorker(CKeyPanelDevCtrl *controller);
    ~CKeyPanelWorker();

private:
    int m_0[69];
};

class CKeyPanelDevCtrl : public CHBObject, public CKeyPanelDevCtrlStub, public CKeyPanelProcessClient, public CHBTimerListener {
public:
    CKeyPanelDevCtrl();
    virtual ~CKeyPanelDevCtrl();
    virtual void slot3();
    virtual void requestSetIllumination(const int &keyboard, const int &key, const int &light);
    virtual void processEvent(const CHBTimerEvent &event);
    virtual void processStarted();

private:
    unsigned short m_worker;
    CKeyPanelWorker m_reader;
    CHBTimer *m_onOffTimer;
};

int waitForProcess(unsigned short process) __asm__("FUN_080836a4");
void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
unsigned short startWorker(const char *name) __asm__("FUN_085fb6d8");

extern CKeyPanelDevCtrl *keyPanelDevCtrl __asm__("d_09a383b0");
extern const CHBTraceInfo traceKeyPanel __asm__("d_09ce2a98");
extern const char sFile[] __asm__("s_0959ace8");
extern const char sWorker[] __asm__("s_0959afc0");
extern const char sStarted[] __asm__("s_0959afd0");

CKeyPanelDevCtrl::CKeyPanelDevCtrl()
    : m_worker(startWorker(sWorker)), m_reader(this), m_onOffTimer(0)
{
    CHBTrace trace(&traceKeyPanel);
    trace.info(sStarted);
    m_onOffTimer = new CHBTimer(this);
    keyPanelDevCtrl = this;
}

CKeyPanelDevCtrl::~CKeyPanelDevCtrl()
{
    if (!waitForProcess(m_worker))
        hbAssertFailed(90, sFile);
    m_worker = INVALID_PROCESS;
    m_onOffTimer->stop();
}
