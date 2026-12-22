/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -fno-optimize-sibling-calls -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN17CInterfaceVersionD1Ev=0x08084da2 */
#include "CHBMOSTServiceBrokerProxy.h"

void CHBMOSTServiceBrokerProxy::registerServices(const CHBMOSTServiceTable &services, int state)
{
    CHBMOSTServiceRequest *message = newRequest(RegisterServices);
    CHBMOSTServiceRequestBody &body = message->m_body;
    body.m_services = services;
    body.m_state = state;
    send(message);
}

void CHBMOSTServiceBrokerProxy::instanceChanged(const CHBMOSTServiceAddress &address, unsigned char instance)
{
    CHBMOSTServiceRequest *message = newRequest(InstanceChanged);
    CHBMOSTServiceRequestBody &body = message->m_body;
    body.m_address = address;
    body.setInstance(instance);
    send(message);
}

void CHBMOSTServiceBrokerProxy::removeContext(const unsigned short &contextId, unsigned char scope)
{
    CHBMOSTServiceRequest *message = newRequest(RemoveContext);
    CHBMOSTServiceRequestBody &body = message->m_body;
    body.m_contextId = contextId;
    body.setScope(scope);
    send(message);
}

void CHBMOSTServiceBrokerProxy::handleMessage(const CHBMOSTServiceNotification &message)
{
    unsigned id = message.m_id;
    unsigned request = id;
    unsigned type = message.m_type;
    int valid = 0;
    switch (type) {
    case CHBProxyMessage::Attribute:
        valid = 1;
    case CHBProxyMessage::AttributeError:
        setAttributeState(id, valid ? 2 : 1);
        if (valid) {
            switch (id) {
            case 0xfffffffe:
                m_version = message.interfaceVersion();
                break;
            case 0xc0000000:
                m_attributes.m_registry = message.m_body.m_attributes.m_registry;
                break;
            case 0xc0000001:
                m_attributes.m_instanceNotice = message.m_body.m_attributes.m_instanceNotice;
                break;
            case 0xc0000002:
                m_attributes.m_changes = message.m_body.m_attributes.m_changes;
                break;
            case 0xc0000003:
                m_attributes.m_verification = message.m_body.m_attributes.m_verification;
                break;
            case 0xc0000004:
                m_attributes.m_pending = message.m_body.m_attributes.m_pending;
                break;
            case 0xc0000005:
                m_attributes.m_suspended = message.m_body.m_attributes.m_suspended;
                break;
            case 0xc0000006:
                m_attributes.m_readyNodes = message.m_body.m_attributes.m_readyNodes;
                break;
            case 0xc0000007:
                m_attributes.m_nodeStates = message.m_body.m_attributes.m_nodeStates;
                break;
            }
        }
        break;
    case CHBProxyMessage::Response:
        valid = 1;
    case CHBProxyMessage::RequestError:
        setAttributeState(id, valid ? 2 : 1);
        if (valid) {
            switch (id) {
            case 0x80000000: {
                const CHBMOSTServiceNotificationBody &body = message.m_body;
                m_replies.m_available = body.m_replies.m_available;
                m_replies.m_rejected = body.m_replies.m_rejected;
                break;
            }
            case 0x80000001: {
                const CHBMOSTServiceNotificationBody &body = message.m_body;
                m_replies.m_registered = body.m_replies.m_registered;
                m_replies.m_rejected = body.m_replies.m_rejected;
                break;
            }
            case 0x80000002: {
                const CHBMOSTServiceNotificationBody &body = message.m_body;
                break;
            }
            case 0x80000003: {
                const CHBMOSTServiceNotificationBody &body = message.m_body;
                break;
            }
            }
        }
        break;
    case CHBProxyMessage::RequestRejected:
    case CHBProxyMessage::RequestCancelled: {
        unsigned reply = mostServiceBrokerReplies.m_responseIds[id];
        if (reply < 0xc0000000) {
            setAttributeState(reply, 1);
            request = reply;
        }
        break;
    }
    }
    dispatch(request, id, type, message.m_sequence);
}

void CHBMOSTServiceBrokerProxy::replaceServices(const CHBMOSTContextList &fblockKeys, const unsigned short &contextId,
                                                const unsigned short &deviceId, int state)
{
    CHBMOSTServiceRequest *message = newRequest(ReplaceServices);
    CHBMOSTServiceRequestBody &body = message->m_body;
    body.m_fblockKeys = fblockKeys;
    body.m_contextId = contextId;
    body.m_deviceId = deviceId;
    body.m_state = state;
    send(message);
}
