/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN16CHBTimerListenerC2Ev=0x0808581c _ZN12CHBAllocatednwEj=0x0807e738 _ZN8CHBTimerC1EP16CHBTimerListener=0x08094968 _ZN9CHBObjectC2Ev=0x08075388 _ZN14CSPDiagDVDTestC1Ev=0x085e1314 _ZN18CSPDiagDVDTestStubC2Ev=0x085f1384 _ZN22CDVDTestResultListenerC2Ev=0x085e1284 _ZN21CDVDTestBlockListenerC2Ev=0x085e12a8 _ZN22CDVDTestStatusListenerC2Ev=0x085e12cc _ZN21CDVDTestErrorListenerC2Ev=0x085e12f0 _ZN9CHBThreadC1EPKci=0x08c77d14 _ZTV14CSPDiagDVDTest=0x095932c4 _ZN16CHBTimerListenerD2Ev=0x080857fc _ZN9CHBObjectD2Ev=0x080753b4 _ZdlPv=0x0807e414 _ZN14CSPDiagDVDTestD1Ev=0x085e1134 _ZN14CSPDiagDVDTestD0Ev=0x085e0f7c _ZN18CSPDiagDVDTestStubD2Ev=0x085f13c4 _ZN22CDVDTestResultListenerD2Ev=0x085e0e9c _ZN21CDVDTestBlockListenerD2Ev=0x085e0ebc _ZN22CDVDTestStatusListenerD2Ev=0x085e0edc _ZN21CDVDTestErrorListenerD2Ev=0x085e0efc _ZN9CHBThreadD1Ev=0x08c779a4 _ZN8CHBTimerD1Ev=0x08094ab4 */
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

class CHBAllocated {
public:
    void *operator new(unsigned size) throw();
};

class CHBTimer : public CHBAllocated {
public:
    CHBTimer(CHBTimerListener *listener);
    ~CHBTimer();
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

struct CDVDTestRequest;

class CHBThread : public CHBAllocated {
public:
    CHBThread(const char *name, int priority);
    ~CHBThread();
    int cancel(const CDVDTestRequest &request) __asm__("FUN_08c77a40");
    void stop() __asm__("FUN_08c779f8");

private:
    int m_0[10];
};

class CSPDiagDVDTestStub {
public:
    CSPDiagDVDTestStub();
    virtual ~CSPDiagDVDTestStub();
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
    virtual void slot16();
    virtual void slot17();
    void setStatus(int value) __asm__("FUN_085f1b08");
    void setMinRate(int value) __asm__("FUN_085f1acc");
    void setMaxRate(int value) __asm__("FUN_085f1a90");
    void setAverageRate(int value) __asm__("FUN_085f1a54");
    void setBlockCount(int value) __asm__("FUN_085f1a1c");
    void setDefectBlocks(int value) __asm__("FUN_085f19e0");
    void setCountBlocks(int value) __asm__("FUN_085f19ac");
    void setProgress(int value) __asm__("FUN_085f1970");

private:
    int m_4[41];
};

class CDVDTestResultListener {
public:
    CDVDTestResultListener();
    virtual ~CDVDTestResultListener();
    virtual void slot2();

private:
    int m_4[3];
};

class CDVDTestBlockListener {
public:
    CDVDTestBlockListener();
    virtual ~CDVDTestBlockListener();
    virtual void slot2();

private:
    int m_4[3];
};

class CDVDTestStatusListener {
public:
    CDVDTestStatusListener();
    virtual ~CDVDTestStatusListener();
    virtual void slot2();

private:
    int m_4[3];
};

class CDVDTestErrorListener {
public:
    CDVDTestErrorListener();
    virtual ~CDVDTestErrorListener();
    virtual void slot2();

private:
    int m_4[3];
};

struct CDVDTestRequest {
    CDVDTestRequest() : m_id(0), m_source(0) {}
    int m_id;
    int m_source;
};

class CSPDiagDVDTest : public CSPDiagDVDTestStub,
                       public CHBObject,
                       public CDVDTestResultListener,
                       public CDVDTestBlockListener,
                       public CDVDTestStatusListener,
                       public CDVDTestErrorListener,
                       public CHBTimerListener {
public:
    CSPDiagDVDTest();
    virtual ~CSPDiagDVDTest();
    virtual void processResult();
    virtual void processBlock();
    virtual void processStatus();
    virtual void processError();
    virtual void processTimer();

private:
    CDVDTestRequest m_request;
    CHBThread *m_thread;
    CHBTimer *m_timer;
    int m_284;
};

extern const CHBTraceInfo traceDestructor __asm__("d_09ce1dac");
extern const char sDestructor[] __asm__("s_095935a8");
extern const CHBTraceInfo traceDVDTest __asm__("d_09ce1db8");
extern const char sConstructor[] __asm__("s_095935c0");
extern const char sThread[] __asm__("s_095935dc");
extern const char sFile[] __asm__("s_09593408");

CSPDiagDVDTest::CSPDiagDVDTest()
    : m_thread(0), m_timer(0), m_284(0)
{
    CHBTrace trace(&traceDVDTest);
    trace.info(sConstructor);
    setStatus(0);
    setMinRate(0);
    setMaxRate(0);
    setAverageRate(0);
    setBlockCount(0);
    setDefectBlocks(0);
    setCountBlocks(0);
    setProgress(0);
    m_thread = new CHBThread(sThread, 1);
    if (m_thread == 0)
        hbAssertFailed(69, sFile);
    m_timer = new CHBTimer(this);
    if (m_timer == 0)
        hbAssertFailed(72, sFile);
}

CSPDiagDVDTest::~CSPDiagDVDTest()
{
    CHBTrace trace(&traceDestructor);
    trace.info(sDestructor);
    if (!m_thread->cancel(m_request))
        m_thread->stop();
    delete m_thread;
    delete m_timer;
}
