/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/swdl -fno-optimize-sibling-calls */
/* asmtree-syms: _ZN9CHBStringD1Ev=0x08077774 _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN12CASWDLStringC1Ev=0x08609ac0 _ZN12CASWDLStringC1EPKc=0x08609af8 _ZN12CASWDLStringC1ERKS_=0x08609b84 _ZN12CASWDLStringD1Ev=0x08609ae0 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZdlPv=0x0807e414 _ZdaPv=0x0807e79c _Znwj=0x0807e738 _Znaj=0x0807e760 __udivsi3_i4=0x0804a33c _ZN9CDSIProxyC1EssPKcS1_S1_Pv=0x086fdd74 _ZTV9CDSIProxy=0x095d4ca4 _ZTV13CDSIProxyBase=0x095d4d08 _ZN19CDSIServiceListenerC2Ev=0x090891e4 _ZN20CDSINotificationListC1Ev=0x08099b5c _ZN13CDSICallTimesC1Ei=0x086fda6c _ZN17CDSITimeHistogramC1Ei=0x086fdd5c */
#include "CHBString.h"
#include "CHBTrace.h"
#pragma interface

extern const CHBTraceInfo s_exceptionTrace __asm__("d_09cf6034");
extern const char s_sendException[] __asm__("s_095d50cc");

class CDSICallTimes {
public:
    CDSICallTimes(int size);
    int m_0[11];
};

class CDSITimeHistogram {
public:
    CDSITimeHistogram(int size);
    int m_0[7];
};

class CDSINotificationList {
public:
    CDSINotificationList();
    int m_0[4];
};

struct CDSIAccess;

struct CDSIMsgChannel {
    int sendException(int id, short type, int code, CHBString text, int argument) __asm__("FUN_086fef64");
};

class CDSIProxyBase {
public:
    CDSIProxyBase() {}
    virtual void v0();
    virtual void v1();
    virtual void v2();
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
    virtual void v16();
};

class CDSIServiceListener {
public:
    CDSIServiceListener();
    virtual void l0();
    int m_4[3];
};

class CDSIProxy : public CDSIProxyBase, public CDSIServiceListener {
public:
    virtual void v0();
    virtual void l0();
    int sendAsyncException(int code, const CHBString &text, int argument) __asm__("FUN_086fe5dc");
    void recordCall(int, short function, int duration, unsigned size) __asm__("FUN_086fe4dc");
    const char *name() __asm__("FUN_086fcfd8") __attribute__((pure));
    int id() __asm__("FUN_086fcf64") __attribute__((pure));
    short type() __asm__("FUN_086fcf76") __attribute__((pure));

    struct CDSIComponent *m_component;
    short m_type;
    short m_instance;
    const char *m_name;
    const char *m_version;
    const char *m_interfaceName;
    char *m_fullName;
    CDSIMsgChannel *m_channel;
    CDSINotificationList m_notifications;
    int m_initialNotifications;
    CDSIAccess *m_access;
    CDSICallTimes m_callTimes;
    CDSITimeHistogram m_histogram;
    int m_isRecording;
};

int CDSIProxy::sendAsyncException(int code, const CHBString &text, int argument)
{
    CHBTrace trace(&s_exceptionTrace);
    if (trace.isEnabled(64))
        trace.debug(s_sendException, name(), code, text.c_str(), argument);
    if (m_isRecording)
        recordCall(1, -26224, 0, 0);
    int result = m_channel->sendException(id(), type(), code, text, argument);
    return result;
}
