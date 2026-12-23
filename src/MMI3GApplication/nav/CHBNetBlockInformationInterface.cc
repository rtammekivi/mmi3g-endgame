/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN17CInterfaceVersionD1Ev=0x08084da2 */
#include "CHBNetBlockInformationInterface.h"

extern const CHBInterfaceEvents events __asm__("d_09d1008c");

enum {
    RESPONSE_INFORMATION = 0x80000000,
    FIRST_ATTRIBUTE = 0xc0000000,
    ATTRIBUTE_NODE_COUNT = 0xc0000000,
    ATTRIBUTE_NETWORK_STATE,
    ATTRIBUTE_OWN_ADDRESS,
    ATTRIBUTE_VERSION,
    ATTRIBUTE_CONFIGURATION
};

enum { REQUEST_INFORMATION };

void CHBNetBlockInformationStub::sendAttribute(unsigned id)
{
    int client;
    switch (id) {
    case ATTRIBUTE_NODE_COUNT:
        m_nodeCountState = 2;
        client = findClient(id);
        if (client >= 0) {
            CHBNetBlockInformationStubMessage *message = createMessage(m_clients.at(client));
            message->data().m_nodeCount = nodeCount();
            CHBStub::sendAttribute(client, message);
        }
        break;
    case ATTRIBUTE_NETWORK_STATE:
        m_networkStateState = 2;
        client = findClient(id);
        if (client >= 0) {
            CHBNetBlockInformationStubMessage *message = createMessage(m_clients.at(client));
            message->data().m_networkState = networkState();
            CHBStub::sendAttribute(client, message);
        }
        break;
    case ATTRIBUTE_OWN_ADDRESS:
        m_ownAddressState = 2;
        client = findClient(id);
        if (client >= 0) {
            CHBNetBlockInformationStubMessage *message = createMessage(m_clients.at(client));
            message->data().m_ownAddress = ownAddress();
            CHBStub::sendAttribute(client, message);
        }
        break;
    case ATTRIBUTE_VERSION:
        m_versionState = 2;
        client = findClient(id);
        if (client >= 0) {
            CHBNetBlockInformationStubMessage *message = createMessage(m_clients.at(client));
            message->data().m_version = version();
            CHBStub::sendAttribute(client, message);
        }
        break;
    case ATTRIBUTE_CONFIGURATION:
        m_configurationState = 2;
        client = findClient(id);
        if (client >= 0) {
            CHBNetBlockInformationStubMessage *message = createMessage(m_clients.at(client));
            message->data().m_configuration = configuration();
            CHBStub::sendAttribute(client, message);
        }
        break;
    }
}

int CHBNetBlockInformationProxy::requestInformation(void *listener, const unsigned char &position, const int &type)
{
    subscribe(RESPONSE_INFORMATION, ++m_sequence, listener);
    CHBNetBlockInformationRequest *request = createRequest(REQUEST_INFORMATION);
    request->data().m_position = position;
    request->data().m_type = type;
    request->m_requestSequence = m_sequence;
    post(request);
    return m_sequence;
}

void CHBNetBlockInformationProxy::handleMessage(const CHBNetBlockInformationMessage &message)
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
            case ATTRIBUTE_NODE_COUNT:
                m_attributes.m_nodeCount = message.data().nodeCount();
                break;
            case ATTRIBUTE_NETWORK_STATE:
                m_attributes.m_networkState = message.data().networkState();
                break;
            case ATTRIBUTE_OWN_ADDRESS:
                m_attributes.m_ownAddress = message.data().ownAddress();
                break;
            case ATTRIBUTE_VERSION:
                m_attributes.m_version = message.data().version();
                break;
            case ATTRIBUTE_CONFIGURATION:
                m_attributes.m_configuration = message.data().configuration();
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
            case RESPONSE_INFORMATION:
                m_response.m_result = message.data().result();
                m_response.m_functionId = message.data().functionId();
                m_response.m_position = message.data().position();
                m_response.m_type = message.data().type();
                m_response.m_information = message.data().information();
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
