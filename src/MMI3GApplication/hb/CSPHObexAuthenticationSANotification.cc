/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN31CSPHObexAuthenticationSARequestC1Ev=0x090e7e8c _ZN11RequestDataD1Ev=0x090e7e60 */
#include "CHBTrace.h"

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");

extern const CHBTraceInfo notificationTrace __asm__("d_09d7f510");
extern const char sourceFile[] __asm__("s_099b8af0");
extern const char setText[] __asm__("s_099b90b4");
extern const char clearText[] __asm__("s_099b90b8");
extern const char notificationMessage[] __asm__("s_099b90c0");

struct RequestData {
    ~RequestData();

    int m_0[3];
};

struct CSPHObexAuthenticationSARequestHeader {
    short m_client;
    short m_type;
    int *m_notification;
};

struct CSPHObexAuthenticationSARequest : CSPHObexAuthenticationSARequestHeader {
    CSPHObexAuthenticationSARequest();
    void send() __asm__("FUN_090e8a20");

    RequestData m_data;
};

class CSPHObexAuthenticationSA {
public:
    void setNotification(int *notification, bool set) __asm__("FUN_090e8b88");

private:
    short id() __asm__("FUN_086fcf76");
    const char *name() __asm__("FUN_086fcfd8");
};

void CSPHObexAuthenticationSA::setNotification(int *notification, bool set)
{
    CHBTrace trace(&notificationTrace);
    if (!notification)
        hbAssertFailed(154, sourceFile);
    int id = *notification;
    trace.info(notificationMessage, name(), id, set ? setText : clearText);
    CSPHObexAuthenticationSARequest request;
    request.m_notification = notification;
    request.m_type = set ? 0x9000 : 0x9001;
    request.m_client = this->id();
    request.send();
}
