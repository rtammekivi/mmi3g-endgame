/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN9CHBStreamC1Ev=0x0807dd08 _ZN25CHBSyncRoutingStubMessageC1ERK10CHBProcessij=0x08de89bc _ZN18CHBSyncRoutingDataC1ERKS_=0x08de8764 _ZN17CInterfaceVersionD1Ev=0x08084da2 */
#include "CHBSyncRoutingInterface.h"

extern const CHBInterfaceEvents events __asm__("d_09d1003c");

enum {
    RESPONSE_INIT_RESOURCE = 0x80000000,
    RESPONSE_DEINIT_RESOURCE,
    RESPONSE_ALLOCATION_TABLE,
    RESPONSE_CHANNEL_COUNT,
    FIRST_ATTRIBUTE = 0xc0000000,
    ATTRIBUTE_AVAILABLE_CHANNELS = 0xc0000000,
    ATTRIBUTE_BOUNDARY
};

enum { REQUEST_INIT_RESOURCE, REQUEST_DEINIT_RESOURCE, REQUEST_ALLOCATION_TABLE };

CHBSyncRoutingData::CHBSyncRoutingData(const CHBSyncRoutingData &other)
{
    m_attributes.m_availableChannels = other.m_attributes.m_availableChannels;
    m_attributes.m_boundary = other.m_attributes.m_boundary;
    m_handle = other.m_handle;
    m_source = other.m_source;
    m_result = other.m_result;
    m_delay = other.m_delay;
    m_channels = other.m_channels;
    m_start = other.m_start;
    m_table = other.m_table;
    m_count = other.m_count;
}

void CHBSyncRoutingStub::responseDeinitResource(const CHBString &handle, const int &result, const CHBStream &channels)
{
    int client = findClient(RESPONSE_DEINIT_RESOURCE);
    if (client >= 0) {
        CHBSyncRoutingStubMessage *message = new CHBSyncRoutingStubMessage(
            m_clients.at(client).m_process, CHBStubMessage::Response, RESPONSE_DEINIT_RESOURCE);
        message->data().m_handle = handle;
        message->data().m_result = result;
        message->data().m_channels = channels;
        sendResponse(client, message);
    }
}

void CHBSyncRoutingStub::responseInitResource(const CHBString &handle, const CHBString &source, const int &result,
                                              const CHBStream &delay, const CHBStream &channels)
{
    int client = findClient(RESPONSE_INIT_RESOURCE);
    if (client >= 0) {
        CHBSyncRoutingStubMessage *message = new CHBSyncRoutingStubMessage(
            m_clients.at(client).m_process, CHBStubMessage::Response, RESPONSE_INIT_RESOURCE);
        message->data().m_handle = handle;
        message->data().m_source = source;
        message->data().m_result = result;
        message->data().m_delay = delay;
        message->data().m_channels = channels;
        sendResponse(client, message);
    }
}

void CHBSyncRoutingStub::sendAttribute(unsigned id)
{
    int client;
    switch (id) {
    case ATTRIBUTE_AVAILABLE_CHANNELS:
        m_availableChannelsState = 2;
        client = findClient(id);
        if (client >= 0) {
            CHBSyncRoutingStubMessage *message = createMessage(m_clients.at(client));
            message->data().m_attributes.m_availableChannels = availableChannels();
            CHBStub::sendAttribute(client, message);
        }
        break;
    case ATTRIBUTE_BOUNDARY:
        m_boundaryState = 2;
        client = findClient(id);
        if (client >= 0) {
            CHBSyncRoutingStubMessage *message = createMessage(m_clients.at(client));
            message->data().m_attributes.m_boundary = boundary();
            CHBStub::sendAttribute(client, message);
        }
        break;
    }
}

int CHBSyncRoutingProxy::requestInitResource(void *listener, const CHBString &handle, const CHBStream &channels,
                                             const CHBStream &format)
{
    subscribe(RESPONSE_INIT_RESOURCE, ++m_sequence, listener);
    CHBSyncRoutingRequest *request = createRequest(REQUEST_INIT_RESOURCE);
    request->data().m_handle = handle;
    request->data().m_channels = channels;
    request->data().m_format = format;
    request->m_requestSequence = m_sequence;
    post(request);
    return m_sequence;
}

int CHBSyncRoutingProxy::requestAllocationTable(void *listener, unsigned char start, unsigned char length)
{
    CHBAllocationRange range;
    unsigned char &first = range.m_start;
    first = start;
    range.m_length = length;
    subscribe(RESPONSE_ALLOCATION_TABLE, ++m_sequence, listener);
    CHBSyncRoutingRequest *request = createRequest(REQUEST_ALLOCATION_TABLE);
    request->data().m_range.m_start = range.m_start;
    request->data().m_range.m_length = length;
    request->m_requestSequence = m_sequence;
    post(request);
    return m_sequence;
}

void CHBSyncRoutingProxy::handleMessage(const CHBSyncRoutingMessage &message)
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
            case ATTRIBUTE_AVAILABLE_CHANNELS:
                m_attributes.m_availableChannels = message.data().availableChannels();
                break;
            case ATTRIBUTE_BOUNDARY:
                m_attributes.m_boundary = message.data().boundary();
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
            case RESPONSE_INIT_RESOURCE:
                m_handle = message.data().handle();
                m_source = message.data().source();
                m_result = message.data().result();
                m_delay = message.data().delay();
                m_channels = message.data().channels();
                break;
            case RESPONSE_DEINIT_RESOURCE:
                m_handle = message.data().handle();
                m_result = message.data().result();
                m_channels = message.data().channels();
                break;
            case RESPONSE_ALLOCATION_TABLE:
                m_start = message.data().start();
                m_table = message.data().table();
                break;
            case RESPONSE_CHANNEL_COUNT:
                m_count = message.data().count();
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
