/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

extern const CHBTraceInfo traceNotify __asm__("d_09cfefe8");
extern const char sRole[] __asm__("s_0967cbfc");
extern const char sNoProxy[] __asm__("s_0967cc98");
extern const char sSet[] __asm__("s_0967ccd0");
extern const char sReleased[] __asm__("s_0967cd00");

class CTelephonyStatesListener {
public:
    int m_0[4];
};

class CSPHTelephonyStatesProxy {
public:
    static CSPHTelephonyStatesProxy *getProxy(const char *role) __asm__("FUN_091b7230");
    void addListener(unsigned id, CTelephonyStatesListener *listener) __asm__("FUN_091b7304");
    void removeListener(CTelephonyStatesListener *listener) __asm__("FUN_091b732c");
    void release() __asm__("FUN_091b72a4");
};

class CServiceBase {
public:
    char m_0[0x1fc];
};

class CCarServicePresCtrl : public CServiceBase, public CTelephonyStatesListener {
public:
    static CTelephonyStatesListener *listenerOf(CCarServicePresCtrl *self) { return self; }
    void setTelephonyNotification(const int &on) __asm__("FUN_08873b10");
    void notificationSet(const int &on) __asm__("FUN_08873af8");

    char m_20c[0x24c - 0x20c];
    CSPHTelephonyStatesProxy *m_proxy;
    char m_250[0x25c - 0x250];
    int m_on;
};

void CCarServicePresCtrl::setTelephonyNotification(const int &on)
{
    CHBTrace trace(&traceNotify);
    m_on = on;
    m_proxy = CSPHTelephonyStatesProxy::getProxy(sRole);
    if (!m_proxy) {
        trace.info(sNoProxy);
        return;
    }
    if (m_on) {
        m_proxy->addListener(0xc0000000, listenerOf(this));
        notificationSet(1);
        trace.info(sSet);
    } else {
        m_proxy->removeListener(listenerOf(this));
        m_proxy->release();
        notificationSet(0);
        trace.info(sReleased);
    }
}
