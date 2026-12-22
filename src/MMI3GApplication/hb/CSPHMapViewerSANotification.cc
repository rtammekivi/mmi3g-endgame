/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");

extern const CHBTraceInfo proxyTrace __asm__("d_09d7de64");
extern const CHBTraceInfo setTrace __asm__("d_09d7de40");
extern const char setMessage[] __asm__("s_099869cc");
extern const char setSkippedMessage[] __asm__("s_099869d8");
extern const CHBTraceInfo clearTrace __asm__("d_09d7de34");
extern const char clearMessage[] __asm__("s_099869ec");
extern const char clearSkippedMessage[] __asm__("s_099869fc");
extern const char sourceFile[] __asm__("s_099869b8");

class CSPHMapViewerSAListener {
    char m_0[16];
};

class CSPHMapViewerSAConnection {
public:
    void registerListener() __asm__("FUN_09052c20");

private:
    char m_0[16];
};

class CSPHMapViewerSAProxy {
public:
    static CSPHMapViewerSAProxy *instance(void *context) __asm__("FUN_09064fd8");
    void setNotification(unsigned id, CSPHMapViewerSAListener *listener) __asm__("FUN_0906504c");
    void clearNotification(unsigned id, CSPHMapViewerSAListener *listener) __asm__("FUN_09065060");

    char m_0[508];
    int m_state508;
    int m_state512;
    int m_state516;
    int m_state520;
    int m_state524;
    int m_state528;
    int m_state532;
    int m_state536;
    int m_state540;
    int m_state544;
    int m_state548;
    int m_state552;
    int m_state556;
    int m_state560;
    int m_state564;
    int m_state568;
    int m_state572;
    int m_state576;
    int m_state580;
    int m_state584;
    int m_state588;
    int m_state592;
    int m_state596;
    int m_state600;
    int m_state604;
    int m_state608;
    int m_state612;
    int m_state616;
    int m_state620;
    int m_state624;
};

class CSPHMapViewerSA {
public:
    void connect() __asm__("FUN_09052c3c");
    void setNotification(unsigned id) __asm__("FUN_09052d00");
    void clearNotification(unsigned id) __asm__("FUN_09053140");

private:
    void *context() __asm__("FUN_086fd11c");
    void setValid(unsigned id, bool valid) __asm__("FUN_086fd020");
    int updateNotification(unsigned id, int set) __asm__("FUN_086fd088");
    const char *name() __asm__("FUN_086fcfd8");
    const char *notificationName(unsigned id) __asm__("FUN_086fd0ec");

    char m_0[148];
    CSPHMapViewerSAListener m_listener;
    CSPHMapViewerSAConnection m_connection;
    CSPHMapViewerSAProxy *m_proxy;
};

void CSPHMapViewerSA::connect()
{
    CHBTrace trace(&proxyTrace);
    m_proxy = CSPHMapViewerSAProxy::instance(context());
    m_connection.registerListener();
}

void CSPHMapViewerSA::setNotification(unsigned id)
{
    CHBTrace trace(&setTrace);
    if (!m_proxy)
        hbAssertFailed(209, sourceFile);
    switch (id) {
    case 0xc0000002:
        setValid(0xc0000002, m_proxy->m_state516 == 2);
        break;
    case 0xc0000006:
        setValid(0xc0000006, m_proxy->m_state532 == 2);
        break;
    case 0xc0000012:
        setValid(0xc0000012, m_proxy->m_state580 == 2);
        break;
    case 0xc0000014:
        setValid(0xc0000014, m_proxy->m_state588 == 2);
        break;
    case 0xc0000017:
        setValid(0xc0000017, m_proxy->m_state600 == 2);
        break;
    case 0xc0000008:
        setValid(0xc0000008, m_proxy->m_state540 == 2);
        break;
    case 0xc0000007:
        setValid(0xc0000007, m_proxy->m_state536 == 2);
        break;
    case 0xc0000005:
        setValid(0xc0000005, m_proxy->m_state528 == 2);
        break;
    case 0xc0000000:
        setValid(0xc0000000, m_proxy->m_state508 == 2);
        break;
    case 0xc0000009:
        setValid(0xc0000009, m_proxy->m_state544 == 2);
        break;
    case 0xc000000a:
        setValid(0xc000000a, m_proxy->m_state548 == 2);
        break;
    case 0xc0000001:
        setValid(0xc0000001, m_proxy->m_state512 == 2);
        break;
    case 0xc0000004:
        setValid(0xc0000004, m_proxy->m_state524 == 2);
        break;
    case 0xc0000003:
        setValid(0xc0000003, m_proxy->m_state520 == 2);
        break;
    case 0xc000000b:
        setValid(0xc000000b, m_proxy->m_state552 == 2);
        break;
    case 0xc000000c:
        setValid(0xc000000c, m_proxy->m_state556 == 2);
        break;
    case 0xc000000d:
        setValid(0xc000000d, m_proxy->m_state560 == 2);
        break;
    case 0xc000000e:
        setValid(0xc000000e, m_proxy->m_state564 == 2);
        break;
    case 0xc000000f:
        setValid(0xc000000f, m_proxy->m_state568 == 2);
        break;
    case 0xc0000016:
        setValid(0xc0000016, m_proxy->m_state596 == 2);
        break;
    case 0xc0000015:
        setValid(0xc0000015, m_proxy->m_state592 == 2);
        break;
    case 0xc0000010:
        setValid(0xc0000010, m_proxy->m_state572 == 2);
        break;
    case 0xc0000011:
        setValid(0xc0000011, m_proxy->m_state576 == 2);
        break;
    case 0xc0000013:
        setValid(0xc0000013, m_proxy->m_state584 == 2);
        break;
    case 0xc0000018:
        setValid(0xc0000018, m_proxy->m_state604 == 2);
        break;
    case 0xc0000019:
        setValid(0xc0000019, m_proxy->m_state608 == 2);
        break;
    case 0xc000001a:
        setValid(0xc000001a, m_proxy->m_state612 == 2);
        break;
    case 0xc000001b:
        setValid(0xc000001b, m_proxy->m_state616 == 2);
        break;
    case 0xc000001c:
        setValid(0xc000001c, m_proxy->m_state620 == 2);
        break;
    case 0xc000001d:
        setValid(0xc000001d, m_proxy->m_state624 == 2);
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

void CSPHMapViewerSA::clearNotification(unsigned id)
{
    CHBTrace trace(&clearTrace);
    if (!m_proxy)
        hbAssertFailed(262, sourceFile);
    if (!updateNotification(id, 0)) {
        m_proxy->clearNotification(id, &m_listener);
        const char *client = name();
        trace.info(clearMessage, client, notificationName(id));
    } else {
        const char *client = name();
        trace.info(clearSkippedMessage, client, notificationName(id));
    }
}
