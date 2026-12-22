/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");

extern const CHBTraceInfo proxyTrace __asm__("d_09d7ddc4");
extern const CHBTraceInfo setTrace __asm__("d_09d7dda0");
extern const char setMessage[] __asm__("s_09985e30");
extern const char setSkippedMessage[] __asm__("s_09985e3c");
extern const CHBTraceInfo clearTrace __asm__("d_09d7dd94");
extern const char clearMessage[] __asm__("s_09985e50");
extern const char clearSkippedMessage[] __asm__("s_09985e60");
extern const char sourceFile[] __asm__("s_09985e18");

class CSPHIconrendererSAListener {
    char m_0[16];
};

class CSPHIconrendererSAConnection {
public:
    void registerListener() __asm__("FUN_09051338");

private:
    char m_0[16];
};

class CSPHIconrendererSAProxy {
public:
    static CSPHIconrendererSAProxy *instance(void *context) __asm__("FUN_0905ecfc");
    void setNotification(unsigned id, CSPHIconrendererSAListener *listener) __asm__("FUN_0905edb8");
    void clearNotification(unsigned id, CSPHIconrendererSAListener *listener) __asm__("FUN_0905edcc");
};

class CSPHIconrendererSA {
public:
    void connect() __asm__("FUN_09051354");
    void setNotification(unsigned id) __asm__("FUN_09051418");
    void clearNotification(unsigned id) __asm__("FUN_090514ec");

private:
    void *context() __asm__("FUN_086fd11c");
    int updateNotification(unsigned id, int set) __asm__("FUN_086fd088");
    const char *name() __asm__("FUN_086fcfd8");
    const char *notificationName(unsigned id) __asm__("FUN_086fd0ec");

    char m_0[148];
    CSPHIconrendererSAListener m_listener;
    CSPHIconrendererSAConnection m_connection;
    CSPHIconrendererSAProxy *m_proxy;
};

void CSPHIconrendererSA::connect()
{
    CHBTrace trace(&proxyTrace);
    m_proxy = CSPHIconrendererSAProxy::instance(context());
    m_connection.registerListener();
}

void CSPHIconrendererSA::setNotification(unsigned id)
{
    CHBTrace trace(&setTrace);
    if (!m_proxy)
        hbAssertFailed(119, sourceFile);
    if (!updateNotification(id, 1)) {
        m_proxy->setNotification(id, &m_listener);
        const char *client = name();
        trace.info(setMessage, client, notificationName(id));
    } else {
        const char *client = name();
        trace.info(setSkippedMessage, client, notificationName(id));
    }
}

void CSPHIconrendererSA::clearNotification(unsigned id)
{
    CHBTrace trace(&clearTrace);
    if (!m_proxy)
        hbAssertFailed(138, sourceFile);
    if (!updateNotification(id, 0)) {
        m_proxy->clearNotification(id, &m_listener);
        const char *client = name();
        trace.info(clearMessage, client, notificationName(id));
    } else {
        const char *client = name();
        trace.info(clearSkippedMessage, client, notificationName(id));
    }
}
