/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN16CHBTimerListenerC2Ev=0x0808581c _ZN8CHBTimernwEj=0x0807e738 _ZN8CHBTimerC1EP16CHBTimerListener=0x08094968 _ZN9CHBObjectC2Ev=0x08075388 _ZN13CMlDeviceInfoC1Ev=0x085ddf48 _ZN17CMlDeviceInfoStubC2Ev=0x085f7f08 _ZN15CMlReadListenerC2Ev=0x085dd7dc _ZN16CMlQueryListenerC2Ev=0x085dd800 _ZN11CMlQueryJobC1EPKci=0x08c77d14 _ZTV13CMlDeviceInfo=0x09592590 */
#include "CHBTrace.h"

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

class CMlDeviceInfoStub {
public:
    CMlDeviceInfoStub();
    virtual ~CMlDeviceInfoStub();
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
    virtual void slot14();
    virtual void slot15();

private:
    int m_4[38];
};

class CMlReadListener {
public:
    CMlReadListener();
    virtual ~CMlReadListener();
    virtual void processRead();

private:
    int m_4[3];
};

class CMlQueryListener {
public:
    CMlQueryListener();
    virtual ~CMlQueryListener();
    virtual void processQuery();

private:
    int m_4[3];
};

class CMlQueryJob {
public:
    CMlQueryJob(const char *name, int priority);

private:
    int m_0[10];
};

class CMlDeviceInfo : public CMlDeviceInfoStub, public CHBObject, public CHBTimerListener, public CMlReadListener, public CMlQueryListener {
public:
    CMlDeviceInfo();
    virtual ~CMlDeviceInfo();
    virtual void processRead();
    virtual void processQuery();
    virtual void processEvent(const CHBTimerEvent &event);

private:
    int openDevice() __asm__("FUN_085ddd88");

    int m_device;
    short m_228;
    CMlQueryJob m_queryJob;
    int m_272;
    int m_276;
    int m_280;
    int m_284;
    short m_288;
    CHBTimer *m_openTimer;
};

enum { OPEN_RETRY_INTERVAL = 3000 };

extern const char *const mediaLauncherDevice __asm__("d_09a38380");
extern const CHBTraceInfo traceDeviceInfo __asm__("d_09ce1d2c");
extern const char sQueryJob[] __asm__("s_09592820");
extern const char sOpened[] __asm__("s_095927a8");
extern const char sOpenFailed[] __asm__("s_09592838");

CMlDeviceInfo::CMlDeviceInfo()
    : m_228(0x7fff), m_queryJob(sQueryJob, 0), m_272(0), m_276(0), m_280(0), m_284(0), m_288(0)
{
    CHBTrace trace(&traceDeviceInfo);
    m_device = -1;
    if (openDevice()) {
        trace.info(sOpened, mediaLauncherDevice);
    } else {
        trace.info(sOpenFailed, mediaLauncherDevice);
        m_openTimer = new CHBTimer(this);
        m_openTimer->start(OPEN_RETRY_INTERVAL, -1);
    }
}
