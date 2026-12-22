/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

extern const CHBTraceInfo d_09d0849c __asm__("d_09d0849c");
extern const char s_097141fc[] __asm__("s_097141fc");
extern const char s_09714238[] __asm__("s_09714238");
extern const char s_09714280[] __asm__("s_09714280");
extern const char s_097142c8[] __asm__("s_097142c8");
extern const char s_0971430c[] __asm__("s_0971430c");
extern const char s_09714348[] __asm__("s_09714348");
extern const char s_0971438c[] __asm__("s_0971438c");
extern const char s_097143d4[] __asm__("s_097143d4");

enum ENotificationResult {
    RESULT_OK = 0x200,
    RESULT_INVALID = 0x201,
    RESULT_REQUEST_ERROR = 0x204,
    RESULT_REQUEST_BUSY = 0x205
};

enum {
    NOTIFICATION_ALL = 0x80000000,
    NOTIFICATION_NONE = 0x80000001
};

struct CNotificationEvent {
    char m_0[20];
    void *m_proxy;
    ENotificationResult m_result;
    int m_id;
};

class CTVTunerNotificationConsumer {
public:
    void processEvent(const CNotificationEvent *event) __asm__("FUN_089af228");
};

void CTVTunerNotificationConsumer::processEvent(const CNotificationEvent *event)
{
    CHBTrace trace(&d_09d0849c);
    if (!event->m_proxy) {
        trace.info(s_097141fc);
        return;
    }
    ENotificationResult result = event->m_result;
    int id = event->m_id;
    switch (result) {
    case RESULT_REQUEST_BUSY:
        trace.info(s_09714238, id);
        break;
    case RESULT_REQUEST_ERROR:
        trace.info(s_09714280, id);
        break;
    case RESULT_INVALID:
        trace.info(s_097142c8, id);
        break;
    case RESULT_OK:
        trace.info(s_0971430c, id);
        switch (id) {
        case NOTIFICATION_ALL:
            trace.info(s_09714348);
            break;
        case NOTIFICATION_NONE:
            trace.info(s_0971438c);
            break;
        }
        break;
    default:
        trace.info(s_097143d4, id);
        break;
    }
}
