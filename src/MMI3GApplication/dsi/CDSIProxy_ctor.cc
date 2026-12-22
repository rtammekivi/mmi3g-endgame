/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/swdl -fno-optimize-sibling-calls */
/* asmtree-syms: _ZN9CHBStringD1Ev=0x08077774 _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN12CASWDLStringC1Ev=0x08609ac0 _ZN12CASWDLStringC1EPKc=0x08609af8 _ZN12CASWDLStringC1ERKS_=0x08609b84 _ZN12CASWDLStringD1Ev=0x08609ae0 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZdlPv=0x0807e414 _ZdaPv=0x0807e79c _Znwj=0x0807e738 _Znaj=0x0807e760 __udivsi3_i4=0x0804a33c _ZN9CDSIProxyC1EssPKcS1_S1_Pv=0x086fdd74 _ZTV9CDSIProxy=0x095d4ca4 _ZTV13CDSIProxyBase=0x095d4d08 _ZN19CDSIServiceListenerC2Ev=0x090891e4 _ZN20CDSINotificationListC1Ev=0x08099b5c _ZN13CDSICallTimesC1Ei=0x086fda6c _ZN17CDSITimeHistogramC1Ei=0x086fdd5c */
#include "CHBString.h"
#include "CHBTrace.h"
#pragma interface

typedef __SIZE_TYPE__ size_t;
void *operator new[](size_t size);
extern "C" unsigned strlen(const char *text) __asm__("FUN_0804cc08");
int sprintf(char *to, const char *format, ...) __asm__("FUN_0804bf58");

extern const CHBTraceInfo s_createTrace __asm__("d_09cf60a0");
extern const CHBTraceInfo s_componentTrace __asm__("d_09cf5fec");
extern const char s_nameFormat[] __asm__("s_095d4f94");
extern const char s_stateChanged[] __asm__("s_095d4e44");
extern const char s_stateIgnored[] __asm__("s_095d4e84");

struct CDSICallTime {
    int m_count;
    int m_duration;
    unsigned m_shortest;
    unsigned m_longest;
    unsigned m_total;
};

class CDSICallTimes {
public:
    CDSICallTimes(int size);
    int find(const short &function) __asm__("FUN_086fe1c0");
    void add(const short &function, const CDSICallTime &time) __asm__("FUN_086fe478");
    CDSICallTime *at(int index) __asm__("FUN_086fa04c");
    int m_0[11];
};

class CDSITimeHistogram {
public:
    CDSITimeHistogram(int size);
    int find(const int &bucket) __asm__("FUN_0865f2b8");
    void set(const int &bucket, const int &count) __asm__("FUN_08663be4");
    int *at(int index) __asm__("FUN_0865c7c8");
    int m_0[7];
};

class CDSINotificationList {
public:
    CDSINotificationList();
    int m_0[4];
};

struct CDSIComponent {
    void reportState(const short &type, const int &instance, const int &state) __asm__("FUN_086f9934");
};

struct CDSIAccess {
    int m_0[27];
    const CHBString &componentName() const { return m_componentName; }
    const int &componentState() const { return m_componentState; }
    CHBString m_componentName;
    int m_componentState;
};

struct CDSIAccessEvent {
    int m_0[7];
    unsigned m_mask;
};

class CDSIMsgChannel;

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
    CDSIProxy(short type, short instance, const char *name, const char *version, const char *interfaceName, void *channel);
    virtual void v0();
    virtual void l0();
    void componentChanged(const CDSIAccessEvent *event) __asm__("FUN_086fd2d8");
    void recordCall(int, short function, int duration, unsigned size) __asm__("FUN_086fe4dc");
    const char *name() __asm__("FUN_086fcfd8");

    CDSIComponent *m_component;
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

CDSIProxy::CDSIProxy(short type, short instance, const char *name, const char *version, const char *interfaceName, void *channel)
    : m_callTimes(100), m_histogram(100)
{
    CHBTrace trace(&s_createTrace);
    m_type = type;
    m_instance = instance;
    m_name = name;
    m_version = version;
    m_interfaceName = interfaceName;
    m_channel = (CDSIMsgChannel *)channel;
    m_fullName = new char[strlen(interfaceName) + strlen(name) + 102];
    sprintf(m_fullName, s_nameFormat, interfaceName, name, m_type, m_instance);
    m_initialNotifications = 0;
    m_component = 0;
    m_access = 0;
}

void CDSIProxy::componentChanged(const CDSIAccessEvent *event)
{
    CHBTrace trace(&s_componentTrace);
    if (event->m_mask == 0x80000000) {
        int state = m_access->componentState();
        CHBString component(m_access->componentName());
        if (component == CHBString(m_name)) {
            if (trace.isEnabled(64))
                trace.debug(s_stateChanged, name());
            m_component->reportState(m_type, m_instance, state);
        } else {
            if (trace.isEnabled(64))
                trace.debug(s_stateIgnored, component.c_str(), name());
        }
    }
}

void CDSIProxy::recordCall(int, short function, int duration, unsigned size)
{
    int index = m_callTimes.find(function);
    if (index == -1) {
        CDSICallTime time;
        time.m_count = 1;
        time.m_duration = duration;
        time.m_shortest = size;
        time.m_longest = size;
        time.m_total = size;
        m_callTimes.add(function, time);
    } else {
        CDSICallTime *time = m_callTimes.at(index);
        time->m_count++;
        time->m_duration += duration;
        if (time->m_shortest >= size)
            time->m_shortest = size;
        if (time->m_longest <= size)
            time->m_longest = size;
        time->m_total += size;
    }
    int bucket = (duration + 50) / 100;
    index = m_histogram.find(bucket);
    if (index == -1)
        m_histogram.set(bucket, 1);
    else
        m_histogram.set(bucket, *m_histogram.at(index) + 1);
}
