/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN17CInterfaceVersionD1Ev=0x08084da2 */
#include "CHBProxy.h"
#include "CSGAudioManagementPayload.h"

extern CHBProxyRequestMap requestMap __asm__("d_09cd96f0");

class CSGAudioManagementProxyMessage : public CHBProxyMessage {
public:
    const CSGAudioManagementPayload &payload() const { return m_payload; }

private:
    CSGAudioManagementPayload m_payload;
};

class CSGAudioManagementProxy : public CHBProxy {
public:
    void handleMessage(const CSGAudioManagementProxyMessage &msg) __asm__("FUN_0839152c");

private:
    int m_attribute5;
    CAudioManagementAttribute7 m_attribute7;
    CAudioManagementAttribute0 m_attribute0;
    CAudioManagementAttribute1 m_attribute1;
    CAudioManagementAttribute2 m_attribute2;
    CAudioManagementAttribute3 m_attribute3;
    CAudioManagementAttribute4 m_attribute4;
    CAudioManagementAttribute6 m_attribute6;
    CAudioManagementAttribute8 m_attribute8;
    char m_pad[64];
    int m_connection;
    bool m_connected;
    bool m_active;
    bool m_muted;
    int m_result;
    bool m_available;
    int m_volume;
};

void CSGAudioManagementProxy::handleMessage(const CSGAudioManagementProxyMessage &msg)
{
    unsigned type = msg.m_type;
    unsigned id = msg.m_id;
    unsigned responseId = id;
    int valid = 0;
    switch (type) {
    case CHBProxyMessage::Attribute:
        valid = 1;
    case CHBProxyMessage::AttributeError:
        setAttributeState(id, valid ? 2 : 1);
        if (valid) {
            switch (id) {
            case 0xfffffffe:
                m_version = msg.interfaceVersion();
                break;
            case 0xc0000005:
                m_attribute5 = msg.payload().attribute5();
                break;
            case 0xc0000007:
                m_attribute7 = msg.payload().attribute7();
                break;
            case 0xc0000000:
                m_attribute0 = msg.payload().attribute0();
                break;
            case 0xc0000001:
                m_attribute1 = msg.payload().attribute1();
                break;
            case 0xc0000002:
                m_attribute2 = msg.payload().attribute2();
                break;
            case 0xc0000003:
                m_attribute3 = msg.payload().attribute3();
                break;
            case 0xc0000004:
                m_attribute4 = msg.payload().attribute4();
                break;
            case 0xc0000006:
                m_attribute6 = msg.payload().attribute6();
                break;
            case 0xc0000008:
                m_attribute8 = msg.payload().attribute8();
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
            case 0x80000005:
                m_connection = msg.payload().connection();
                m_connected = msg.payload().connected();
                m_active = msg.payload().active();
                m_muted = msg.payload().muted();
                break;
            case 0x80000006:
                m_result = msg.payload().result();
                m_connected = msg.payload().connected();
                m_active = msg.payload().active();
                m_available = msg.payload().available();
                break;
            case 0x80000001:
                m_connection = msg.payload().connection();
                m_result = msg.payload().result();
                break;
            case 0x80000000:
                m_connection = msg.payload().connection();
                m_result = msg.payload().result();
                break;
            case 0x80000002:
                m_connection = msg.payload().connection();
                m_result = msg.payload().result();
                break;
            case 0x80000003:
                m_connection = msg.payload().connection();
                m_result = msg.payload().result();
                break;
            case 0x80000004:
                m_connection = msg.payload().connection();
                m_result = msg.payload().result();
                m_volume = msg.payload().volume();
                break;
            }
        }
        break;
    case CHBProxyMessage::RequestRejected:
    case CHBProxyMessage::RequestCancelled: {
        unsigned request = requestMap.m_responseIds[id];
        if (request < 0xc0000000) {
            setAttributeState(request, 1);
            responseId = request;
        }
        break;
    }
    }
    dispatch(responseId, id, type, msg.m_sequence);
}
