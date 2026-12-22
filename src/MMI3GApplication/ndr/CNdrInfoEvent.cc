/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN11CNdrMessageC1Ev=0x08f514c0 _ZN11CNdrMessageD1Ev=0x08f51538 _ZN11CNdrMessageC1ERKS_=0x08f51850 _ZTV11CNdrMessage=0x0992e528 _ZN13CNdrInfoEventC1ERKS_=0x08542ebc _ZTV13CNdrInfoEvent=0x09554bb4 _ZN13CNdrInfoEventC1Eii=0x08542c90 _ZN13CNdrInfoEventD1Ev=0x08542cb0 */
#include "CHBTrace.h"
#include "CNdrInfoEvent.h"

extern const CHBTraceInfo traceReceive __asm__("d_09cdfe2c");

CNdrInfoEvent::CNdrInfoEvent(const CNdrInfoEvent &event) : m_info(event.m_info), m_message(event.m_message)
{
}

class CNdrReceiver {
public:
    int execute() __asm__("FUN_08542f94");

private:
    int m_0[11];
    CNdrChannel *m_channel;
    int m_closed;
};

int CNdrReceiver::execute()
{
    CHBTrace trace(&traceReceive);
    if (m_channel) {
        switch (m_channel->wait(1000)) {
        case -1: {
            CNdrInfoEvent event(NDR_CLOSED, 0);
            event.send();
            m_channel->close();
            m_closed = 1;
            return 3000;
        }
        case 0:
            break;
        default: {
            CNdrMessage message;
            int result;
            do {
                result = m_channel->receive(message);
                if (result == 1) {
                    if (message.type() == NDR_STATUS) {
                        CNdrInfoEvent event(NDR_MESSAGE, 0);
                        event.setMessage(message);
                        event.send();
                    }
                } else if (result < 0) {
                    CNdrInfoEvent event(NDR_CLOSED, 0);
                    event.send();
                    m_channel->close();
                    m_closed = 1;
                    return 3000;
                }
            } while (result > 0);
        }
        }
    } else {
        return 1000;
    }
    return 0;
}
