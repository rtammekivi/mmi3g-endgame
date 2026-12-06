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
void lockEnter(const void *l) __asm__("FUN_0807c6b4");
void lockLeave(const void *l) __asm__("FUN_0807c6cc");
int registerExit(void (*fn)()) __asm__("FUN_0804bfac");

struct CLockGuard {
    const void *m_l;
    CLockGuard(const void *l) : m_l(l) { lockEnter(l); }
    ~CLockGuard() { lockLeave(m_l); }
};

struct CPMMEFactoryOwner {
    char m_0[0x3c0];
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

void CPMMEFactorySettingsHandler::destroy()
{
    CHBTrace trace(&traceDestroy);
    delete s_instance;
    s_instance = 0;
}
