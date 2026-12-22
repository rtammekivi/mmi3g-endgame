/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms: _ZN17CInterfaceVersionD1Ev=0x08084da2 */
#pragma interface

#include "CHBString.h"
#include "CHBProxy.h"

extern const CHBProxyRequestMap telephonyDeviceSWUpdateRequests __asm__("d_09d7cc84");

class CSGTelephonyDeviceSWUpdateMessage : public CHBProxyMessage {
public:
    struct {
        const bool &value56() const { return m_value56; }
        const int &value60() const { return m_value60; }
        const int &value64() const { return m_value64; }
        bool m_value56;
        char m_57[3];
        int m_value60;
        int m_value64;
    } m_data;
};

class CSGTelephonyDeviceSWUpdateProxy : public CHBProxy {
public:
    void handleMessage(const CSGTelephonyDeviceSWUpdateMessage &message) __asm__("FUN_08fe3208");

private:
    bool m_value100;
    char m_101[15];
    int m_value116;
    int m_value120;
};

void CSGTelephonyDeviceSWUpdateProxy::handleMessage(const CSGTelephonyDeviceSWUpdateMessage &message)
{
    unsigned id = message.m_id;
    unsigned key = id;
    unsigned type = message.m_type;
    int isValid = 0;
    switch (type) {
    case CHBProxyMessage::Attribute:
        isValid = 1;
    case CHBProxyMessage::AttributeError:
        setAttributeState(id, isValid ? 2 : 1);
        if (isValid) {
            switch (id) {
            case 0xfffffffe:
                m_version = message.interfaceVersion();
                break;
            case 0xc0000000:
                m_value100 = message.m_data.value56();
                break;
            }
        }
        break;
    case CHBProxyMessage::Response:
        isValid = 1;
    case CHBProxyMessage::RequestError:
        setAttributeState(id, isValid ? 2 : 1);
        if (isValid) {
            switch (id) {
            case 0x80000000:
                m_value116 = message.m_data.value60();
                m_value120 = message.m_data.value64();
                break;
            case 0x80000001:
                m_value120 = message.m_data.value64();
                break;
            case 0x80000002:
                m_value120 = message.m_data.value64();
                break;
            case 0x80000003:
                m_value120 = message.m_data.value64();
                break;
            }
        }
        break;
    case CHBProxyMessage::RequestRejected:
    case CHBProxyMessage::RequestCancelled: {
        unsigned responseId = telephonyDeviceSWUpdateRequests.m_responseIds[id];
        if (responseId < 0xc0000000) {
            setAttributeState(responseId, 1);
            key = responseId;
        }
        break;
    }
    }
    dispatch(key, id, type, message.m_sequence);
}
