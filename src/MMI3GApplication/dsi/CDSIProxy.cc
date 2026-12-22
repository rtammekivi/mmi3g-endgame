/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/swdl -fno-optimize-sibling-calls */
/* asmtree-syms: _ZN9CHBStringD1Ev=0x08077774 _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN12CASWDLStringC1Ev=0x08609ac0 _ZN12CASWDLStringC1EPKc=0x08609af8 _ZN12CASWDLStringC1ERKS_=0x08609b84 _ZN12CASWDLStringD1Ev=0x08609ae0 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZdlPv=0x0807e414 _ZdaPv=0x0807e79c _Znwj=0x0807e738 _Znaj=0x0807e760 _ZN20CDSINotificationListD1Ev=0x080728e0 __udivsi3_i4=0x0804a33c  */
#include "CHBString.h"
#include "CHBTrace.h"
#include "libcImports.h"

extern const CHBTraceInfo s_notifyTrace __asm__("d_09cf6040");
extern const CHBTraceInfo s_startTrace __asm__("d_09cf6010");
extern const CHBTraceInfo s_stateTrace __asm__("d_09cf5ff8");
extern const CHBTraceInfo s_notificationTrace __asm__("d_09cf6088");
extern const char s_alreadySet[] __asm__("s_095d4de8");
extern const char s_setOnce[] __asm__("s_095d4e1c");
extern const char s_started[] __asm__("s_095d4f08");
extern const char s_startFailed[] __asm__("s_095d4f30");
extern const char s_compatibility[] __asm__("s_095d4ec0");

struct CDSINotificationList {
    ~CDSINotificationList();
    int *at(int index) __asm__("FUN_08073230");

    int m_count;
    int m_4;
    int *m_data;
    int m_grow;
};

struct CDSIMessage {
    short m_type;
    unsigned short m_function;
    CDSINotificationList *m_notifications;
};

struct CDSIAccess {
    void setState(const CHBString &version) __asm__("FUN_09088ce4");
    void setNotification(unsigned mask, void *listener) __asm__("FUN_09088c80");
};

struct CDSIComponent {
    int implements(const char *name) __asm__("FUN_086f9b8c");
    void reportState(const short &type, const int &instance, const int &state) __asm__("FUN_086f9934");

    int m_0[68];
    int m_hasAttributeNotifications;
    int m_hasReplyNotifications;
    int m_118;
    int m_running;
};

class CDSIProxy {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void setAttributeNotifications();
    virtual void setReplyNotifications();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual int startProxy(const char *name);
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void setNotification(int id);
    virtual void clearNotification(int id);

    void setInitialNotifications() __asm__("FUN_086fd200");
    void createAccessProxy() __asm__("FUN_086fd12c");
    void reportOperable() __asm__("FUN_086fd3f8");
    int start() __asm__("FUN_086fd4c0");
    void changeNotifications(CDSINotificationList *list, int set) __asm__("FUN_086fd7c4");
    int handleMessage(CDSIMessage *message) __asm__("FUN_086fd83c");

    const char *name() __asm__("FUN_086fcfd8");
    const char *interfaceName() __asm__("FUN_086fd11c");
    const char *version() __asm__("FUN_086fd3e8");
    short type() __asm__("FUN_086fcf76");
    int state() __asm__("FUN_086fd060");
    CDSIComponent *component() __asm__("FUN_086fd076");

    int m_listener[4];
    CDSIComponent *m_component;
    short m_type;
    short m_instance;
    int m_1c[2];
    void *m_channel;
    int m_28[6];
    int m_initialNotifications;
    CDSIAccess *m_access;
};

void CDSIProxy::setInitialNotifications()
{
    CHBTrace trace(&s_notifyTrace);
    if (m_initialNotifications) {
        if (trace.isEnabled(64))
            trace.debug(s_alreadySet, name());
        return;
    }
    if (trace.isEnabled(64))
        trace.debug(s_setOnce, name());
    if (m_component->m_hasAttributeNotifications)
        setAttributeNotifications();
    if (m_component->m_hasReplyNotifications)
        setReplyNotifications();
    createAccessProxy();
    m_initialNotifications = 1;
}

void CDSIProxy::reportOperable()
{
    CHBTrace trace(&s_stateTrace);
    if (m_access) {
        m_access->setState(CHBString(version()));
    } else {
        m_component->reportState(m_type, m_instance, 1);
        if (trace.isEnabled(64))
            trace.debug(s_compatibility, name());
    }
}

int CDSIProxy::start()
{
    CHBTrace trace(&s_startTrace);
    if (startProxy(interfaceName())) {
        if (trace.isEnabled(64))
            trace.debug(s_started, name());
        setInitialNotifications();
        reportOperable();
        return 1;
    }
    if (trace.isEnabled(64))
        trace.debug(s_startFailed, name());
    return 0;
}

void CDSIProxy::changeNotifications(CDSINotificationList *list, int set)
{
    CHBTrace trace(&s_notificationTrace);
    int count = list->m_count;
    for (int i = 0; i < count; i++) {
        int id = *list->at(i);
        if (set)
            setNotification(id);
        else
            clearNotification(id);
    }
}

int CDSIProxy::handleMessage(CDSIMessage *message)
{
    short messageType = message->m_type;
    if (messageType != type())
        return 1;
    setInitialNotifications();
    short function = message->m_function;
    if (function == -28672) {
        changeNotifications(message->m_notifications, 1);
        if (message->m_notifications) {
            message->m_notifications->~CDSINotificationList();
            ::operator delete(message->m_notifications);
        }
        return 1;
    }
    if (function == -28671) {
        changeNotifications(message->m_notifications, 0);
        if (message->m_notifications) {
            message->m_notifications->~CDSINotificationList();
            ::operator delete(message->m_notifications);
        }
        return 1;
    }
    return 0;
}
