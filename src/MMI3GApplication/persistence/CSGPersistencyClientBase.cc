/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-optimize-sibling-calls -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
#include "CSGPersistencyMessages.h"

extern const char sSourceFile[] __asm__("s_0954f4f4");

void CSGPersistencyClientBase::handleEvent(const CHBClientEvent &event)
{
    if (!m_proxy) {
        hbAssertFailed(166, sSourceFile);
        return;
    }
    unsigned type = event.m_type;
    unsigned id = event.m_id;
    m_sequence = event.m_sequence;
    switch (type) {
    case CHBProxyMessage::Attribute:
    case CHBProxyMessage::AttributeError:
        if (id == 0xc0000000) {
            int state = m_proxy->m_stateState;
            onState(m_proxy->m_state, state);
        }
        break;
    case CHBProxyMessage::RequestRejected:
    case CHBProxyMessage::RequestCancelled:
        switch (id) {
        case 4:
            errorGetGeneralData(type);
            break;
        case 5:
            errorGetProfileData(type);
            break;
        case 2:
            errorRegisterClient(type);
            break;
        case 0:
            errorStoreGeneralData(type);
            break;
        case 1:
            errorStoreProfileData(type);
            break;
        case 3:
            errorUnregisterClient(type);
            break;
        }
        break;
    case CHBProxyMessage::Response:
    case CHBProxyMessage::RequestError:
        switch (id) {
        case 0x80000000:
            if (type == CHBProxyMessage::Response) {
                int isComplete = 1;
                const CHBString &roleName = m_proxy->m_roleName;
                int hasRoleName = isComplete && m_proxy->m_roleNameState == 2;
                int setIdState = m_proxy->m_setIdState;
                const unsigned char &setId = m_proxy->m_setId;
                int hasSetId = 0;
                if (hasRoleName) {
                    if (setIdState == 2)
                        hasSetId = 1;
                }
                int successState = m_proxy->m_successState;
                const int &success = m_proxy->m_success;
                if (hasSetId) {
                    if (successState == 2) {
                        responseStoreGeneralData(roleName, setId, success);
                        return;
                    }
                }
            }
            break;
        case 0x80000001:
            if (type == CHBProxyMessage::Response) {
                int isComplete = 1;
                const CHBString &roleName = m_proxy->m_roleName;
                int hasRoleName = isComplete && m_proxy->m_roleNameState == 2;
                int setIdState = m_proxy->m_setIdState;
                const unsigned char &setId = m_proxy->m_setId;
                int hasSetId = 0;
                if (hasRoleName) {
                    if (setIdState == 2)
                        hasSetId = 1;
                }
                int successState = m_proxy->m_successState;
                const int &success = m_proxy->m_success;
                if (hasSetId) {
                    if (successState == 2) {
                        responseStoreProfileData(roleName, setId, success);
                        return;
                    }
                }
            }
            break;
        }
        unexpectedMessage(id);
        break;
    }
}
