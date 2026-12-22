/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");

extern const CHBTraceInfo notificationTrace __asm__("d_09d7f400");
extern const char sourceFile[] __asm__("s_099b1720");
extern const char notificationSet[] __asm__("s_099b1734");
extern const char notificationSkipped[] __asm__("s_099b1740");

class CSPHMOSTInfoSAListener {
    char m_0[32];
};

class CSPHMOSTInfoSAProxy {
public:
    void setNotification(int id, CSPHMOSTInfoSAListener *listener) __asm__("FUN_09195094");

private:
    char m_0[112];

public:
    int m_states[3];
};

class CSPHMOSTInfoSA {
public:
    void setNotification(int id) __asm__("FUN_090d5d18");

private:
    enum { Valid = 2 };

    void notify(int id, int valid) __asm__("FUN_086fd020");
    int addNotification(int id, int count) __asm__("FUN_086fd088");
    const char *notificationName(int id) __asm__("FUN_086fd0ec");
    const char *name() __asm__("FUN_086fcfd8");

    char m_0[148];
    CSPHMOSTInfoSAListener m_listener;
    CSPHMOSTInfoSAProxy *m_proxy;
};

void CSPHMOSTInfoSA::setNotification(int id)
{
    CHBTrace trace(&notificationTrace);
    if (!m_proxy)
        hbAssertFailed(125, sourceFile);
    switch (id) {
    case static_cast<int>(0xc0000000u):
        notify(id, m_proxy->m_states[0] == Valid);
        break;
    case static_cast<int>(0xc0000001u):
        notify(id, m_proxy->m_states[1] == Valid);
        break;
    case static_cast<int>(0xc0000002u):
        notify(id, m_proxy->m_states[2] == Valid);
        break;
    }
    if (!addNotification(id, 1)) {
        m_proxy->setNotification(id, &m_listener);
        trace.info(notificationSet, name(), notificationName(id));
    } else
        trace.info(notificationSkipped, name(), notificationName(id));
}
