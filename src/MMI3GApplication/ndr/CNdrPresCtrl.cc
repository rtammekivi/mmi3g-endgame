/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN11CNdrMessageC1Ev=0x08f514c0 _ZN11CNdrMessageD1Ev=0x08f51538 _ZN11CNdrMessageC1ERKS_=0x08f51850 _ZTV11CNdrMessage=0x0992e528 _ZN11CNdrPayloadC1ERKS_=0x08f52770 _ZN11CNdrPayloadD1Ev=0x08f51b00 */
#include "CHBTrace.h"
#include "CNdrInfoEvent.h"

class CNdrService {
public:
    void restoreNotifications() __asm__("FUN_08540e3c");
    void reconnect() __asm__("FUN_08540e54");
    void dispatch(const CNdrMessage &message) __asm__("FUN_08540df4");
};

struct CNdrInfoMessage {
    int m_0[5];
    CNdrInfoEvent m_event;
};

class CNdrPresCtrl {
public:
    void handleInfo(const CNdrInfoMessage &message) __asm__("FUN_08540f70");

private:
    int m_0[4];
    CNdrService *m_service;
};

enum { TRACE_VERBOSE = 8 };

extern const CHBTraceInfo traceInfo __asm__("d_09cdfd40");
extern const char s_restarted[] __asm__("s_09554600");
extern const char s_message[] __asm__("s_09554618");
extern const char s_closed[] __asm__("s_09554658");

void CNdrPresCtrl::handleInfo(const CNdrInfoMessage &message)
{
    CHBTrace trace(&traceInfo);
    const CNdrInfoEvent &event = message.m_event;
    switch (event.info()) {
    case NDR_RESTARTED:
        m_service->restoreNotifications();
        trace.info(s_restarted);
        break;
    case NDR_MESSAGE:
        if (m_service) {
            {
                CNdrMessage received = event.message();
                m_service->dispatch(received);
            }
            if (trace.isEnabled(TRACE_VERBOSE)) {
                int id = event.message().id();
                CNdrPayload payload(event.message().payload());
                const unsigned char *data = payload.data() + 8;
                int type = payload.type();
                int length = payload.length();
                trace.info(s_message, id, type, length, data[0], data[1], data[2], data[3]);
            }
        }
        break;
    case NDR_CLOSED:
        trace.info(s_closed);
        m_service->reconnect();
        break;
    }
}
