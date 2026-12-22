/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms: _ZN17CInterfaceVersionD1Ev=0x08084da2 */
#pragma interface

#include "CHBString.h"
#include "CHBProxy.h"

extern const CHBProxyRequestMap telephonyDeviceDialUpRequests __asm__("d_09d7cc00");

struct CValue1 {
    CValue1 &operator=(const CValue1 &value) __asm__("FUN_08f7bb24");
    char m_0[8];
};

struct CValue2 {
    CValue2 &operator=(const CValue2 &value) __asm__("FUN_084cb3a4");
    char m_0[16];
};

class CSGTelephonyDeviceDialUpMessage : public CHBProxyMessage {
public:
    struct {
        const CValue1 &value56() const { return m_value56; }
        const int &value64() const { return m_value64; }
        const CValue2 &value68() const { return m_value68; }
        CValue1 m_value56;
        int m_value64;
        CValue2 m_value68;
    } m_data;
};

class CSGTelephonyDeviceDialUpProxy : public CHBProxy {
public:
    void handleMessage(const CSGTelephonyDeviceDialUpMessage &message) __asm__("FUN_08fdd534");

private:
    CValue1 m_value100;
    char m_108[12];
    int m_value120;
    CValue2 m_value124;
};

void CSGTelephonyDeviceDialUpProxy::handleMessage(const CSGTelephonyDeviceDialUpMessage &message)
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
                m_value120 = message.m_data.value64();
                break;
            case 0x80000003:
                m_value120 = message.m_data.value64();
                break;
            case 0x80000001:
                m_value120 = message.m_data.value64();
                break;
            case 0x80000004:
                m_value120 = message.m_data.value64();
                m_value124 = message.m_data.value68();
                break;
            }
        }
        break;
    case CHBProxyMessage::RequestRejected:
    case CHBProxyMessage::RequestCancelled: {
        unsigned responseId = telephonyDeviceDialUpRequests.m_responseIds[id];
        if (responseId < 0xc0000000) {
            setAttributeState(responseId, 1);
            key = responseId;
        }
        break;
    }
    }
    dispatch(key, id, type, message.m_sequence);
}
