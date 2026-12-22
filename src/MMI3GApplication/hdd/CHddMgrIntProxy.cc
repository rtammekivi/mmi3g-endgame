/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN17CInterfaceVersionD1Ev=0x08084da2 */
#include "CHddMgrIntProxy.h"

extern CHBProxyRequestMap sHddRequestMap __asm__("d_09cdf768");

void CHddMgrIntProxy::handleMessage(const CHddMgrIntMessage &message)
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
            case 0xc0000002:
                m_driveState = message.m_body.m_driveState;
                break;
            case 0xc0000000:
                m_driveStatus = message.m_body.m_driveStatus;
                break;
            case 0xc0000003:
                m_temperatures = message.m_body.m_temperatures;
                break;
            case 0xc0000001:
                m_request = message.m_body.m_request;
                break;
            case 0xc0000004:
                m_vibration = message.m_body.m_vibration;
                break;
            case 0xc0000005:
                m_isMounted = message.m_body.m_isMounted;
                break;
            case 0xc0000006:
                m_isLocked = message.m_body.m_isLocked;
                break;
            case 0xc0000007:
                m_settings = message.m_body.m_settings;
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
            case 0x80000002: {
                const SHddMessageBody &body = message.m_body;
                m_capacity = body.capacity();
                m_status = body.status();
                break;
            }
            case 0x80000003: {
                const SHddMessageBody &body = message.m_body;
                m_identity = body.m_identity;
                m_status = body.status();
                break;
            }
            case 0x80000004: {
                const SHddMessageBody &body = message.m_body;
                m_partitions = body.m_partitions;
                m_status = body.status();
                break;
            }
            case 0x80000005: {
                const SHddMessageBody &body = message.m_body;
                m_temperature = body.temperature();
                m_status = body.status();
                break;
            }
            case 0x80000006: {
                const SHddMessageBody &body = message.m_body;
                m_errorLog = body.m_errorLog;
                m_status = body.status();
                break;
            }
            case 0x80000000: {
                const SHddMessageBody &body = message.m_body;
                m_powerMode = body.powerMode();
                m_status = body.status();
                break;
            }
            case 0x80000001: {
                const SHddMessageBody &body = message.m_body;
                m_headState = body.headState();
                m_status = body.status();
                break;
            }
            case 0x80000007: {
                const SHddMessageBody &body = message.m_body;
                m_height = body.height();
                m_status = body.status();
                break;
            }
            case 0x80000008: {
                const SHddMessageBody &body = message.m_body;
                m_acoustic = body.acoustic();
                m_status = body.status();
                break;
            }
            case 0x80000009: {
                const SHddMessageBody &body = message.m_body;
                m_readLog = body.m_readLog;
                m_status = body.status();
                break;
            }
            case 0x8000000a: {
                const SHddMessageBody &body = message.m_body;
                m_writeLog = body.m_writeLog;
                m_status = body.status();
                break;
            }
            case 0x8000000b: {
                const SHddMessageBody &body = message.m_body;
                m_eventLog = body.m_eventLog;
                m_status = body.status();
                break;
            }
            case 0x8000000c: {
                const SHddMessageBody &body = message.m_body;
                m_testResult = body.testResult();
                m_status = body.status();
                break;
            }
            case 0x8000000d: {
                const SHddMessageBody &body = message.m_body;
                m_status = body.status();
                break;
            }
            case 0x8000000e: {
                const SHddMessageBody &body = message.m_body;
                m_status = body.status();
                break;
            }
            case 0x8000000f: {
                const SHddMessageBody &body = message.m_body;
                m_debugResult = body.debugResult();
                m_status = body.status();
                break;
            }
            case 0x80000010: {
                const SHddMessageBody &body = message.m_body;
                m_firstSector = body.firstSector();
                m_lastSector = body.lastSector();
                m_status = body.status();
                break;
            }
            case 0x80000011: {
                const SHddMessageBody &body = message.m_body;
                m_firstSector = body.firstSector();
                m_lastSector = body.lastSector();
                m_status = body.status();
                break;
            }
            case 0x80000012: {
                const SHddMessageBody &body = message.m_body;
                m_smartData = body.m_smartData;
                m_status = body.status();
                break;
            }
            }
        }
        break;
    case CHBProxyMessage::RequestRejected:
    case CHBProxyMessage::RequestCancelled: {
        unsigned response = sHddRequestMap.m_responseIds[id];
        if (response < 0xc0000000) {
            setAttributeState(response, 1);
            request = response;
        }
        break;
    }
    }
    dispatch(request, id, type, message.m_sequence);
}

int CHddMgrIntRequestProxy::requestDebug(const void *owner, const int &mode, const CHBString &text, int value)
{
    attach(0x80000010, ++m_sequence, owner);
    CHddMgrIntRequest *request = createRequest(15);
    SHddRequestBody &body = request->m_body;
    body.m_mode = mode;
    body.m_text = text;
    body.m_value = value;
    request->m_sequence = m_sequence;
    post(request);
    return m_sequence;
}
