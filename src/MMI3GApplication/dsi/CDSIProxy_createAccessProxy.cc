/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/swdl -fno-optimize-sibling-calls */
/* asmtree-syms: _ZN9CHBStringD1Ev=0x08077774 _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN12CASWDLStringC1Ev=0x08609ac0 _ZN12CASWDLStringC1EPKc=0x08609af8 _ZN12CASWDLStringC1ERKS_=0x08609b84 _ZN12CASWDLStringD1Ev=0x08609ae0 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZdlPv=0x0807e414 _ZdaPv=0x0807e79c _Znwj=0x0807e738 _Znaj=0x0807e760 _ZN20CDSINotificationListD1Ev=0x080728e0 __udivsi3_i4=0x0804a33c  */
#include "CHBString.h"
#include "CHBTrace.h"
#include "libcImports.h"

extern const CHBTraceInfo s_accessTrace __asm__("d_09cf601c");
extern const char s_noAccess[] __asm__("s_095d4d30");
extern const char s_accessCreated[] __asm__("s_095d4db0");

struct CDSIAccess {
    void setNotification(unsigned mask, void *listener) __asm__("FUN_09088c80");
};

struct CDSIComponent {
    int implements(const char *name) __asm__("FUN_086f9b8c");

    int m_0[68];
    int m_hasAttributeNotifications;
    int m_hasReplyNotifications;
    int m_118;
    int m_running;
};

CDSIAccess *createAccess(void *channel) __asm__("FUN_09088c0c");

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

    void createAccessProxy() __asm__("FUN_086fd12c");

    const char *name() __asm__("FUN_086fcfd8") __attribute__((pure));
    const char *interfaceName() __asm__("FUN_086fd11c") __attribute__((pure));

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

void CDSIProxy::createAccessProxy()
{
    CHBTrace trace(&s_accessTrace);
    if (!m_component->implements(interfaceName())) {
        if (trace.isEnabled(64))
            trace.debug(s_noAccess, interfaceName());
        return;
    }
    m_access = createAccess(m_channel);
    if (trace.isEnabled(64))
        trace.debug(s_accessCreated, name(), m_access);
    m_access->setNotification(0x80000000, &m_listener);
}
