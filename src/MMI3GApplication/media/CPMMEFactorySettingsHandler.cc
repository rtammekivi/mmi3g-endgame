/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN27CPMMEFactorySettingsHandlerC1EP17CPMMEFactoryOwner=0x087ae028 _ZN27CPMMEFactorySettingsHandlernwEj=0x0807e738 _ZN27CPMMEFactorySettingsHandlerD1Ev=0x087adf48 _ZN27CPMMEFactorySettingsHandlerD0Ev=0x087ade80 _ZN14CPMMEBaseStateD2Ev=0x087ade60 _ZN9CIODeviceD1Ev=0x0807ff4c _ZdlPv=0x0807e414 _ZN14CPMMEBaseStateC2Ev=0x087ae004 _ZN9CIODeviceC1Ev=0x0807ff34 _ZTV27CPMMEFactorySettingsHandler=0x09608820 */
#pragma interface
#include "CHBTrace.h"

extern const CHBTraceInfo traceDestroy __asm__("d_09cf99ec");
extern const CHBTraceInfo traceCtor __asm__("d_09cf9a28");
extern const CHBTraceInfo traceGet __asm__("d_09cf9a10");
extern const CHBTraceInfo lockInfo __asm__("d_09cf99e4");
extern const CHBTraceInfo traceDtor __asm__("d_09cf9a1c");
extern const char textDtor[] __asm__("s_096088e0");
extern const char textClosed[] __asm__("s_0960887c");
extern const char textCloseFail[] __asm__("s_0960889c");
extern const char textCtor[] __asm__("s_0960890c");
extern const char textCreate[] __asm__("s_09608938");
extern const char textExists[] __asm__("s_0960894c");
extern const CHBTraceInfo traceCommand __asm__("d_09cf9a04");
extern const char textDevName[] __asm__("s_09608960");
extern const char textOpened[] __asm__("s_0960896c");
extern const char textOpenFail[] __asm__("s_0960898c");
extern const char textAlreadyOpen[] __asm__("s_096089c4");
extern const char textCmd1Ok[] __asm__("s_096089e8");
extern const char textCmd1Fail[] __asm__("s_09608a10");
extern const char textCmd3Ok[] __asm__("s_09608a3c");
extern const char textCmd3Fail[] __asm__("s_09608a8c");
extern const char textUnknownCmd[] __asm__("s_09608ac8");
extern const char textTimerName[] __asm__("s_09608a74");
int *errnoPtr() __asm__("FUN_0804acc0");
int timerId(const char *name) __asm__("FUN_087ae1b0");
void lockEnter(const void *l) __asm__("FUN_0807c6b4");
void lockLeave(const void *l) __asm__("FUN_0807c6cc");
int registerExit(void (*fn)()) __asm__("FUN_0804bfac");
extern const CHBTraceInfo traceProcessEvent __asm__("d_09cf99f8");
extern const char textProcessEvent[] __asm__("s_09608848");
extern const char textSourceFile[] __asm__("s_096088c0");
int hbCancelThread(unsigned short id) __asm__("FUN_080836a4");
void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");

struct CLockGuard {
    const void *m_l;
    CLockGuard(const void *l) : m_l(l) { lockEnter(l); }
    ~CLockGuard() { lockLeave(m_l); }
};

struct CPMMEFactoryOwner {
    char m_0[0x3c0];
};

struct SWorkerId {
    unsigned low;
    unsigned high;
};

struct CPMMEPlayerWorkerNotifyEvent {
    char m_0[20];
    SWorkerId m_id;
};

struct CPMMEFactoryNotifier {
    virtual void v0();
    virtual void v1();
    virtual void notify(unsigned low, unsigned high);
};

class CPMMEBaseState {
public:
    CPMMEBaseState();
    virtual ~CPMMEBaseState();
    char m_4[12];
};

struct CIODevice {
    CIODevice();
    ~CIODevice();
    int isOpen() __asm__("FUN_08082e38");
    int close() __asm__("FUN_0808001c");
    int lastResult() __asm__("FUN_08082e10");
    int open(const char *name, int flags) __asm__("FUN_0807ff70");
    int devctl(int dcmd, void *data, int size, int *info, int timeout) __asm__("FUN_0808028c");
    int m_0;
    int m_4;
    int m_8;
};

class CPMMEFactorySettingsHandler : public CPMMEBaseState {
public:
    CPMMEFactorySettingsHandler(CPMMEFactoryOwner *owner);
    virtual ~CPMMEFactorySettingsHandler();
    void *operator new(unsigned size) throw();
    static void destroy() __asm__("FUN_087add48");
    static CPMMEFactorySettingsHandler *instance(CPMMEFactoryOwner *owner) __asm__("FUN_087ae0b0");
    void start() __asm__("FUN_087add10");
    void stop() __asm__("FUN_087add2c");
    void processEvent(const CPMMEPlayerWorkerNotifyEvent *event) __asm__("FUN_087add94");
    int command(CPMMEFactoryOwner *owner, int *mode) __asm__("FUN_087ae1d0");
    static CPMMEFactorySettingsHandler *s_instance __asm__("d_09a39d1c");

private:
    CIODevice m_dev;
    unsigned short m_tid;
    CPMMEFactoryOwner *m_owner;
    int m_36;
};

CPMMEFactorySettingsHandler::CPMMEFactorySettingsHandler(CPMMEFactoryOwner *owner)
{
    m_tid = 0;
    m_owner = owner + 1;
    CHBTrace trace(&traceCtor);
    trace.info(textCtor, m_tid);
    start();
}

CPMMEFactorySettingsHandler *CPMMEFactorySettingsHandler::instance(CPMMEFactoryOwner *owner)
{
    CHBTrace trace(&traceGet);
    CLockGuard guard(&lockInfo);
    if (!s_instance) {
        trace.info(textCreate);
        s_instance = new CPMMEFactorySettingsHandler(owner);
        registerExit(destroy);
    } else {
        trace.info(textExists);
    }
    return s_instance;
}

CPMMEFactorySettingsHandler::~CPMMEFactorySettingsHandler()
{
    CHBTrace trace(&traceDtor);
    trace.info(textDtor, m_tid);
    stop();
    if (m_dev.isOpen() == 1) {
        if (m_dev.close() == 1)
            trace.info(textClosed);
        else
            trace.info(textCloseFail, m_dev.lastResult());
    }
}

void CPMMEFactorySettingsHandler::processEvent(const CPMMEPlayerWorkerNotifyEvent *event)
{
    CHBTrace trace(&traceProcessEvent);
    trace.info(textProcessEvent);
    SWorkerId id = event->m_id;
    ((CPMMEFactoryNotifier *)m_owner)->notify(id.low, id.high);
    if (m_dev.close() == 1)
        trace.info(textClosed);
    else
        trace.info(textCloseFail, m_dev.lastResult());
    if (m_tid && hbCancelThread(m_tid) == 0)
        hbAssertFailed(0xb1, textSourceFile);
    destroy();
}

void CPMMEFactorySettingsHandler::destroy()
{
    CHBTrace trace(&traceDestroy);
    delete s_instance;
    s_instance = 0;
}

int CPMMEFactorySettingsHandler::command(CPMMEFactoryOwner *owner, int *mode)
{
    CHBTrace trace(&traceCommand);
    if (!m_dev.isOpen()) {
        if (m_dev.open(textDevName, 1) == 1) {
            trace.info(textOpened);
        } else {
            int code = m_dev.lastResult();
            trace.info(textOpenFail, code, *errnoPtr());
            return 0;
        }
    } else
        trace.info(textAlreadyOpen);
    switch (*mode) {
    case 1:
        if (m_dev.devctl(0x501, 0, 0, 0, 3000) == 1)
            trace.info(textCmd1Ok, 0x501);
        else
            trace.info(textCmd1Fail, 0x501, m_dev.lastResult());
        break;
    case 3:
        if (m_dev.devctl(0x502, 0, 0, 0, 3000) == 1) {
            trace.info(textCmd3Ok);
            m_tid = timerId(textTimerName);
        } else
            trace.info(textCmd3Fail, m_dev.lastResult());
        break;
    default:
        trace.info(textUnknownCmd, *mode);
        break;
    }
    return 1;
}
