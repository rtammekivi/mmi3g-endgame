/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN21CSPHTIMTunerSARequestC1Ev=0x0911289c */
#include "CHBTrace.h"

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");

extern const CHBTraceInfo notificationTrace __asm__("d_09d7fe70");
extern const char sourceFile[] __asm__("s_099cb4cc");
extern const char setText[] __asm__("s_099cbcc8");
extern const char clearText[] __asm__("s_099cbccc");
extern const char notificationMessage[] __asm__("s_099cbcd4");

struct CSPHTIMTunerSARequestHeader {
    short m_client;
    short m_type;
    int *m_notification;
};

struct CSPHTIMTunerSARequest : CSPHTIMTunerSARequestHeader {
    CSPHTIMTunerSARequest();
    void send() __asm__("FUN_09113d8c");

    int m_8[5];
};

class CSPHTIMTunerSA {
public:
    void setNotification(int *notification, bool set) __asm__("FUN_09113f20");

private:
    short id() __asm__("FUN_086fcf76");
    const char *name() __asm__("FUN_086fcfd8");
};

void CSPHTIMTunerSA::setNotification(int *notification, bool set)
{
    CHBTrace trace(&notificationTrace);
    if (!notification)
        hbAssertFailed(174, sourceFile);
    int id = *notification;
    trace.info(notificationMessage, name(), id, set ? setText : clearText);
    CSPHTIMTunerSARequest request;
    request.m_notification = notification;
    request.m_type = set ? 0x9000 : 0x9001;
    request.m_client = this->id();
    request.send();
}
