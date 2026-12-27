/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: */
#include "CHBMOSTControlClientBase.h"

extern const char fileName[] __asm__("s_09801534");

class CHBMessage {
public:
    int m_0[6];
    int m_kind;
    unsigned m_id;
    int m_sequence;
};

void CHBMOSTControlClientBase::onMessage(CHBMessage *msg)
{
    CHBMOSTControlClientBaseBroker *broker = m_broker;
    if (!broker) {
        hbAssertFailed(161, fileName);
        return;
    }
    int kind = msg->m_kind;
    unsigned id = msg->m_id;
    m_sequence = msg->m_sequence;
    switch (kind) {
    case 0x202:
    case 0x203: {
        int state;
        switch (id) {
        case 0xc0000000:
            state = broker->data().m_availabilityState;
            onAvailability(broker->data().m_availability, state);
            break;
        case 0xc0000001:
            state = broker->data().m_connectionStateState;
            onConnectionState(broker->data().m_connectionState, state);
            break;
        }
        break;
    }
    case 0x204:
    case 0x205:
        switch (id) {
        case 2:
            onRequest2(kind);
            break;
        case 0:
            onRequest0(kind);
            break;
        case 1:
            onRequest1(kind);
            break;
        }
        break;
    case 0x200:
    case 0x201:
        switch (id) {
        case 0x80000002:
            if (kind == 0x200) {
                const CHBMOSTControlData &data = broker->data();
                int state = data.m_resultState;
                const int &result = data.m_result;
                if (state == 2) {
                    onResult2(result);
                    return;
                }
            }
            break;
        case 0x80000000:
            if (kind == 0x200) {
                const CHBMOSTControlData &data = broker->data();
                int state = data.m_resultState;
                const int &result = data.m_result;
                if (state == 2) {
                    onResult0(result);
                    return;
                }
            }
            break;
        case 0x80000001:
            if (kind == 0x200) {
                const CHBMOSTControlData &data = broker->data();
                int state = data.m_resultState;
                const int &result = data.m_result;
                if (state == 2) {
                    onResult1(result);
                    return;
                }
            }
            break;
        }
        onError(id);
        break;
    }
}
