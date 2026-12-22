/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
#include "CHBMOSTServiceBrokerClientBase.h"

class CHBMessage {
public:
    int m_0[6];
    int m_type;
    int m_id;
    int m_sequence;
};

extern const char sourceFile[] __asm__("s_093d6ec0");

void CHBMOSTServiceBrokerClientBase::onMessage(CHBMessage *msg)
{
    if (m_broker == 0) {
        hbAssertFailed(275, sourceFile);
        return;
    }
    int type = msg->m_type;
    int id = msg->m_id;
    int sequence = msg->m_sequence;
    m_24 = sequence;
    CHBMOSTAttributeState state;
    bool handled;
    switch (type) {
    case CHBProxyMessage::Attribute:
    case CHBProxyMessage::AttributeError:
        switch ((unsigned)id) {
        case 0xc0000000:
            state = (CHBMOSTAttributeState)proxy()->m_registryState;
            vf3(proxy()->m_attributes.m_registry, state);
            break;
        case 0xc0000001:
            state = (CHBMOSTAttributeState)proxy()->m_instanceState;
            vf4(proxy()->m_attributes.m_instanceNotice, state);
            break;
        case 0xc0000002:
            state = (CHBMOSTAttributeState)proxy()->m_changesState;
            vf5(proxy()->m_attributes.m_changes, state);
            break;
        case 0xc0000003:
            state = (CHBMOSTAttributeState)proxy()->m_verificationState;
            vf6(proxy()->m_attributes.m_verification, state);
            break;
        case 0xc0000004:
            state = (CHBMOSTAttributeState)proxy()->m_pendingState;
            vf7(proxy()->m_attributes.m_pending, state);
            break;
        case 0xc0000005:
            state = (CHBMOSTAttributeState)proxy()->m_suspendedState;
            vf8(proxy()->m_attributes.m_suspended, state);
            break;
        case 0xc0000006:
            state = (CHBMOSTAttributeState)proxy()->m_powerState;
            vf9(proxy()->m_attributes.m_readyNodes, state);
            break;
        case 0xc0000007:
            state = (CHBMOSTAttributeState)proxy()->m_nodeStatesState;
            vf10(proxy()->m_attributes.m_nodeStates, state);
            break;
        }
        break;
    case CHBProxyMessage::RequestRejected:
    case CHBProxyMessage::RequestCancelled:
        switch ((unsigned)id) {
        case 5:
            vf22(type);
            break;
        case 8:
            vf25(type);
            break;
        case 3:
            vf17(type);
            break;
        case 6:
            vf23(type);
            break;
        case 12:
            vf24(type);
            break;
        case 9:
            vf26(type);
            break;
        case 1:
            vf12(type);
            break;
        case 11:
            vf28(type);
            break;
        case 2:
            vf13(type);
            break;
        case 13:
            vf15(type);
            break;
        case 4:
            vf18(type);
            break;
        case 7:
            vf19(type);
            break;
        case 10:
            vf27(type);
            break;
        case 0:
            vf11(type);
            break;
        }
        break;
    case CHBProxyMessage::Response:
    case CHBProxyMessage::RequestError:
        handled = false;
        switch ((unsigned)id) {
        case 0x80000000:
            if (type == CHBProxyMessage::Response) {
                bool valid = true;
                int state = proxy()->m_availableState;
                const CHBMOSTServiceTable &services = proxy()->m_replies.m_available;
                valid = valid && state == 2;
                int rejectedState = proxy()->m_rejectedState;
                const CHBMOSTServiceTable &rejected = proxy()->m_replies.m_rejected;
                valid = valid && rejectedState == 2;
                if (valid) {
                    vf20(services, rejected);
                    handled = true;
                }
            }
            break;
        case 0x80000001:
            if (type == CHBProxyMessage::Response) {
                bool valid = true;
                int state = proxy()->m_registeredState;
                const CHBMOSTServiceTable &services = proxy()->m_replies.m_registered;
                valid = valid && state == 2;
                int rejectedState = proxy()->m_rejectedState;
                const CHBMOSTServiceTable &rejected = proxy()->m_replies.m_rejected;
                valid = valid && rejectedState == 2;
                if (valid) {
                    vf21(services, rejected);
                    handled = true;
                }
            }
            break;
        case 0x80000002:
            if (type == CHBProxyMessage::Response) {
                vf14();
                handled = true;
            }
            break;
        case 0x80000003:
            if (type == CHBProxyMessage::Response) {
                vf16();
                handled = true;
            }
            break;
        }
        if (!handled)
            vf29(id);
        break;
    }
}
