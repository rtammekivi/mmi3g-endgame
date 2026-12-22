/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN17CInterfaceVersionD1Ev=0x08084da2 */
#include "CSGPersistencyMessages.h"

extern CHBProxyRequestMap sClientRequestMap __asm__("d_09cdf680");
extern CHBProxyRequestMap sPersistencyRequestMap __asm__("d_09cdf6d0");
extern CHBProxyRequestMap sParamsRequestMap __asm__("d_09cdf71c");

void CSGDTCPParamLoaderProxy::handleMessage(const CSGDTCPParamLoaderMessage &message)
{
    unsigned type = message.m_type;
    unsigned id = message.m_id;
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
                m_state = message.m_state;
                break;
            }
        }
        break;
    }
    dispatch(id, id, type, message.m_sequence);
}

void CSGPersistencyClientProxy::handleMessage(const CSGPersistencyClientMessage &message)
{
    unsigned type = message.m_type;
    unsigned id = message.m_id;
    unsigned request = id;
    int valid = 0;
    switch (type) {
    case CHBProxyMessage::Response:
        valid = 1;
    case CHBProxyMessage::RequestError:
        setAttributeState(id, valid ? 2 : 1);
        if (valid) {
            switch (id) {
            case 0x80000000:
                m_roleName = message.m_roleName;
                break;
            case 0x80000001:
                m_roleName = message.m_roleName;
                break;
            }
        }
        break;
    case CHBProxyMessage::RequestRejected:
    case CHBProxyMessage::RequestCancelled: {
        unsigned response = sClientRequestMap.m_responseIds[id];
        if (response < 0xc0000000) {
            setAttributeState(response, 1);
            request = response;
        }
        break;
    }
    }
    dispatch(request, id, type, message.m_sequence);
}

void CSGPersistencyNotificationProxy::handleMessage(const CSGPersistencyMessage &message)
{
    unsigned type = message.m_type;
    unsigned id = message.m_id;
    unsigned request = id;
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
                m_state = message.m_state;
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
            case 0x80000000:
                m_roleName = message.m_roleName;
                m_setId = message.m_setId;
                m_success = message.success();
                break;
            case 0x80000001:
                m_roleName = message.m_roleName;
                m_setId = message.m_setId;
                m_success = message.success();
                break;
            }
        }
        break;
    case CHBProxyMessage::RequestRejected:
    case CHBProxyMessage::RequestCancelled: {
        unsigned response = sPersistencyRequestMap.m_responseIds[id];
        if (response < 0xc0000000) {
            setAttributeState(response, 1);
            request = response;
        }
        break;
    }
    }
    dispatch(request, id, type, message.m_sequence);
}

void CSGDTCPParamsProviderProxy::handleMessage(const CSGDTCPParamsProviderMessage &message)
{
    unsigned type = message.m_type;
    unsigned id = message.m_id;
    unsigned request = id;
    int valid = 0;
    switch (type) {
    case CHBProxyMessage::Response:
        valid = 1;
    case CHBProxyMessage::RequestError:
        setAttributeState(id, valid ? 2 : 1);
        if (valid) {
            switch (id) {
            case 0x80000000:
                m_result = message.m_result;
                break;
            case 0x80000001:
                m_certificate = message.m_certificate;
                m_key = message.m_key;
                m_constants = message.m_constants;
                break;
            }
        }
        break;
    case CHBProxyMessage::RequestRejected:
    case CHBProxyMessage::RequestCancelled: {
        unsigned response = sParamsRequestMap.m_responseIds[id];
        if (response < 0xc0000000) {
            setAttributeState(response, 1);
            request = response;
        }
        break;
    }
    }
    dispatch(request, id, type, message.m_sequence);
}
