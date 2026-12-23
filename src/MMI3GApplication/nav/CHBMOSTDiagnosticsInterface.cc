/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN17CInterfaceVersionD1Ev=0x08084da2 */
#include "CHBMOSTDiagnosticsInterface.h"

extern const CHBInterfaceEvents events __asm__("d_09d100dc");

enum {
    RESPONSE_ERRORS = 0x80000000,
    FIRST_ATTRIBUTE = 0xc0000000,
    ATTRIBUTE_LOCK_STATE = 0xc0000000,
    ATTRIBUTE_NETWORK_STATE,
    ATTRIBUTE_ERROR_COUNT,
    ATTRIBUTE_RING_BREAK,
    ATTRIBUTE_RESET_COUNT,
    ATTRIBUTE_STATISTICS,
    ATTRIBUTE_CONFIGURATION,
    ATTRIBUTE_WAKEUP_REASON,
    ATTRIBUTE_POSITION,
    ATTRIBUTE_LAST_ERROR
};

void CHBMOSTDiagnosticsStub::sendAttribute(unsigned id)
{
    int client;
    switch (id) {
    case ATTRIBUTE_LOCK_STATE:
        m_lockStateState = 2;
        client = findClient(id);
        if (client >= 0) {
            CHBMOSTDiagnosticsStubMessage *message = createMessage(m_clients.at(client));
            message->data().m_lockState = lockState();
            CHBStub::sendAttribute(client, message);
        }
        break;
    case ATTRIBUTE_NETWORK_STATE:
        m_networkStateState = 2;
        client = findClient(id);
        if (client >= 0) {
            CHBMOSTDiagnosticsStubMessage *message = createMessage(m_clients.at(client));
            message->data().m_networkState = networkState();
            CHBStub::sendAttribute(client, message);
        }
        break;
    case ATTRIBUTE_ERROR_COUNT:
        m_errorCountState = 2;
        client = findClient(id);
        if (client >= 0) {
            CHBMOSTDiagnosticsStubMessage *message = createMessage(m_clients.at(client));
            message->data().m_errorCount = errorCount();
            CHBStub::sendAttribute(client, message);
        }
        break;
    case ATTRIBUTE_RING_BREAK:
        m_ringBreakState = 2;
        client = findClient(id);
        if (client >= 0) {
            CHBMOSTDiagnosticsStubMessage *message = createMessage(m_clients.at(client));
            message->data().m_ringBreak = ringBreak();
            CHBStub::sendAttribute(client, message);
        }
        break;
    case ATTRIBUTE_RESET_COUNT:
        m_resetCountState = 2;
        client = findClient(id);
        if (client >= 0) {
            CHBMOSTDiagnosticsStubMessage *message = createMessage(m_clients.at(client));
            message->data().m_resetCount = resetCount();
            CHBStub::sendAttribute(client, message);
        }
        break;
    case ATTRIBUTE_STATISTICS:
        m_statisticsState = 2;
        client = findClient(id);
        if (client >= 0) {
            CHBMOSTDiagnosticsStubMessage *message = createMessage(m_clients.at(client));
            message->data().m_statistics = statistics();
            CHBStub::sendAttribute(client, message);
        }
        break;
    case ATTRIBUTE_POSITION:
        m_positionState = 2;
        client = findClient(id);
        if (client >= 0) {
            CHBMOSTDiagnosticsStubMessage *message = createMessage(m_clients.at(client));
            message->data().m_position = position();
            CHBStub::sendAttribute(client, message);
        }
        break;
    case ATTRIBUTE_CONFIGURATION:
        m_configurationState = 2;
        client = findClient(id);
        if (client >= 0) {
            CHBMOSTDiagnosticsStubMessage *message = createMessage(m_clients.at(client));
            message->data().m_configuration = configuration();
            CHBStub::sendAttribute(client, message);
        }
        break;
    case ATTRIBUTE_WAKEUP_REASON:
        m_wakeupReasonState = 2;
        client = findClient(id);
        if (client >= 0) {
            CHBMOSTDiagnosticsStubMessage *message = createMessage(m_clients.at(client));
            message->data().m_wakeupReason = wakeupReason();
            CHBStub::sendAttribute(client, message);
        }
        break;
    case ATTRIBUTE_LAST_ERROR:
        m_lastErrorState = 2;
        client = findClient(id);
        if (client >= 0) {
            CHBMOSTDiagnosticsStubMessage *message = createMessage(m_clients.at(client));
            message->data().m_lastError = lastError();
            CHBStub::sendAttribute(client, message);
        }
        break;
    }
}

void CHBMOSTDiagnosticsProxy::handleMessage(const CHBMOSTDiagnosticsMessage &message)
{
    unsigned id = message.m_id;
    unsigned attribute = id;
    unsigned type = message.m_type;
    int valid = 0;
    switch (type) {
    case CHBInterfaceMessage::ATTRIBUTE:
        valid = 1;
    case CHBInterfaceMessage::ATTRIBUTE_ERROR:
        setAttributeState(id, valid ? 2 : 1);
        if (valid) {
            switch (id) {
            case CHBInterfaceMessage::INTERFACE_VERSION:
                m_version = message.interfaceVersion();
                break;
            case ATTRIBUTE_LOCK_STATE:
                m_attributes.m_lockState = message.data().lockState();
                break;
            case ATTRIBUTE_NETWORK_STATE:
                m_attributes.m_networkState = message.data().networkState();
                break;
            case ATTRIBUTE_ERROR_COUNT:
                m_attributes.m_errorCount = message.data().errorCount();
                break;
            case ATTRIBUTE_RING_BREAK:
                m_attributes.m_ringBreak = message.data().ringBreak();
                break;
            case ATTRIBUTE_RESET_COUNT:
                m_attributes.m_resetCount = message.data().resetCount();
                break;
            case ATTRIBUTE_STATISTICS:
                m_attributes.m_statistics = message.data().statistics();
                break;
            case ATTRIBUTE_POSITION:
                m_attributes.m_position = message.data().position();
                break;
            case ATTRIBUTE_CONFIGURATION:
                m_attributes.m_configuration = message.data().configuration();
                break;
            case ATTRIBUTE_WAKEUP_REASON:
                m_attributes.m_wakeupReason = message.data().wakeupReason();
                break;
            case ATTRIBUTE_LAST_ERROR:
                m_attributes.m_lastError = message.data().lastError();
                break;
            }
        }
        break;
    case CHBInterfaceMessage::RESPONSE:
        valid = 1;
    case CHBInterfaceMessage::RESPONSE_ERROR:
        setAttributeState(id, valid ? 2 : 1);
        if (valid) {
            switch (id) {
            case RESPONSE_ERRORS:
                m_errors = message.data().errors();
                break;
            }
        }
        break;
    case CHBInterfaceMessage::REQUEST_REJECTED:
    case CHBInterfaceMessage::REQUEST_FAILED: {
        unsigned response = events.m_responses[id];
        if (response < FIRST_ATTRIBUTE) {
            setAttributeState(response, 1);
            attribute = response;
        }
        break;
    }
    }
    dispatch(attribute, id, type, message.m_sequence);
}
