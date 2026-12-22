/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");

extern const CHBTraceInfo setTrace __asm__("d_09d7df80");
extern const char setMessage[] __asm__("s_0998a868");
extern const char setSkippedMessage[] __asm__("s_0998a874");
extern const char sourceFile[] __asm__("s_0998a850");

class CSPHTmcOnRouteSAListener {
    char m_0[16];
};

class CSPHTmcOnRouteSAProxy {
public:
    void setNotification(unsigned id, CSPHTmcOnRouteSAListener *listener) __asm__("FUN_0906ee88");

    char m_0[492];
    int m_state492;
    int m_state496;
};

class CSPHTmcOnRouteSA {
public:
    void setNotification(unsigned id) __asm__("FUN_0905cbd4");

private:
    void setValid(unsigned id, bool valid) __asm__("FUN_086fd020");
    int updateNotification(unsigned id, int set) __asm__("FUN_086fd088");
    const char *name() __asm__("FUN_086fcfd8");
    const char *notificationName(unsigned id) __asm__("FUN_086fd0ec");

    char m_0[148];
    CSPHTmcOnRouteSAListener m_listener;
    char m_164[16];
    CSPHTmcOnRouteSAProxy *m_proxy;
};

void CSPHTmcOnRouteSA::setNotification(unsigned id)
{
    CHBTrace trace(&setTrace);
    if (!m_proxy)
        hbAssertFailed(122, sourceFile);
    switch (id) {
    case 0xc0000000:
        setValid(0xc0000000, m_proxy->m_state492 == 2);
        break;
    case 0xc0000001:
        setValid(0xc0000001, m_proxy->m_state496 == 2);
        break;
    }
    if (!updateNotification(id, 1)) {
        m_proxy->setNotification(id, &m_listener);
        const char *client = name();
        trace.info(setMessage, client, notificationName(id));
    } else {
        const char *client = name();
        trace.info(setSkippedMessage, client, notificationName(id));
    }
}
