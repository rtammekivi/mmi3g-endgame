/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */

#include "CHBTrace.h"

extern const CHBTraceInfo versionInfo __asm__("d_09cf6b88");
extern const char versionReason[] __asm__("d_095de168");
extern const char versionAutoStatus[] __asm__("d_095de1a4");
extern const char getVersionReason[] __asm__("d_095de1e4");
extern const char getVersionAutoStatus[] __asm__("d_095de224");

struct CMostMessage {
    char m_0[20];
    int m_20;
    short m_24;
    unsigned short m_26;
};

class CMostProperty {
public:
    virtual void v0();
    virtual void v1();
    virtual void cancel();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual int notify();
    void reset() __asm__("FUN_08741d84");
    int process() __asm__("FUN_08099b1a");

    struct State {
        void clear() { m_20 = 0; }
        char m_0[20];
        int m_20;
    };
    char m_4[60];
    State m_64;
};

struct CRemoteAccessProperties {
    char m_0[6092];
    CMostProperty m_6092;
    char m_6180[316];
    CMostProperty m_6496;
};

class CRemoteAccessDevImpl {
public:
    void processVersion(const CMostMessage &message) __asm__("FUN_08742120");
    void processGetVersion(const CMostMessage &message) __asm__("FUN_087421d4");

private:
    char m_0[160];
    CRemoteAccessProperties *m_160;
};

void CRemoteAccessDevImpl::processVersion(const CMostMessage &message)
{
    CHBTrace trace(&versionInfo);
    if (trace.isEnabled(64))
        trace.debug(versionReason, message.m_20, message.m_26);
    CMostProperty *property = &m_160->m_6092;
    if (message.m_20 == 16) {
        trace.info(versionAutoStatus);
        property->cancel();
        property->reset();
        property->m_64.clear();
        property->notify();
        property->process();
    }
}

void CRemoteAccessDevImpl::processGetVersion(const CMostMessage &message)
{
    CHBTrace trace(&versionInfo);
    if (trace.isEnabled(64))
        trace.debug(getVersionReason, message.m_20, message.m_26);
    CMostProperty *property = &m_160->m_6496;
    if (message.m_20 == 16) {
        trace.info(getVersionAutoStatus);
        property->cancel();
        property->reset();
        property->m_64.clear();
        property->notify();
        property->process();
    }
}
