/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
#include "CHBNetBlockInformationClientBase.h"

struct CHBMessage {
    enum { RESPONSE = 0x200, RESPONSE_ERROR, ATTRIBUTE, ATTRIBUTE_ERROR, REQUEST_REJECTED, REQUEST_FAILED };

    int m_0[6];
    int m_type;
    int m_id;
    int m_sequence;
};

enum { STATE_VALID = 2 };

extern const char sourceFile[] __asm__("s_09859030");

void CHBNetBlockInformationClientBase::onMessage(CHBMessage *message)
{
    if (m_broker == 0) {
        hbAssertFailed(170, sourceFile);
        return;
    }
    int type = message->m_type;
    int id = message->m_id;
    int sequence = message->m_sequence;
    m_24 = sequence;
    int state;
    switch (type) {
    case CHBMessage::ATTRIBUTE:
    case CHBMessage::ATTRIBUTE_ERROR:
        switch (static_cast<unsigned>(id)) {
        case 0xc0000000:
            state = m_broker->m_nodeCountState;
            nodeCountChanged(m_broker->m_nodeCount, state);
            break;
        case 0xc0000001:
            state = m_broker->m_networkStateState;
            networkStateChanged(m_broker->m_networkState, state);
            break;
        case 0xc0000002:
            state = m_broker->m_ownAddressState;
            ownAddressChanged(m_broker->m_ownAddress, state);
            break;
        case 0xc0000003:
            state = m_broker->m_versionState;
            versionChanged(m_broker->m_version, state);
            break;
        case 0xc0000004:
            state = m_broker->m_configurationState;
            configurationChanged(m_broker->m_configuration, state);
            break;
        }
        break;
    case CHBMessage::REQUEST_REJECTED:
    case CHBMessage::REQUEST_FAILED:
        switch (static_cast<unsigned>(id)) {
        case 0:
            requestInformationFailed(type);
            break;
        case 1:
            requestCancelFailed(type);
            break;
        case 2:
            requestNotificationFailed(type);
            break;
        }
        break;
    case CHBMessage::RESPONSE:
    case CHBMessage::RESPONSE_ERROR:
        bool isHandled = false;
        switch (static_cast<unsigned>(id)) {
        case 0x80000000:
            if (type == CHBMessage::RESPONSE) {
                bool isValid = true;
                int resultState = m_broker->m_resultState;
                const int &result = m_broker->m_result;
                isValid = isValid && resultState == STATE_VALID;
                int functionIdState = m_broker->m_functionIdState;
                const unsigned short &functionId = m_broker->m_functionId;
                isValid = isValid && functionIdState == STATE_VALID;
                int positionState = m_broker->m_positionState;
                const unsigned char &position = m_broker->m_position;
                isValid = isValid && positionState == STATE_VALID;
                int typeState = m_broker->m_typeState;
                const int &type = m_broker->m_type;
                isValid = isValid && typeState == STATE_VALID;
                int informationState = m_broker->m_informationState;
                const CHBStream &information = m_broker->m_information;
                isValid = isValid && informationState == STATE_VALID;
                if (isValid) {
                    responseInformation(result, functionId, position, type, information);
                    isHandled = true;
                }
            }
            break;
        }
        if (!isHandled)
            responseFailed(id);
        break;
    }
}
