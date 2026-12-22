/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN17CInterfaceVersionD1Ev=0x08084da2 */

#include "CHBProxy.h"

class CDTCPSetupData {
public:
    CDTCPSetupData &operator=(const CDTCPSetupData &other) __asm__("FUN_0807d6b4");

private:
    int m_0[6];
};

class CSGDTCPSetupProxyData {
public:
    const CDTCPSetupData &data108() const { return m_data108; }
    const CDTCPSetupData &data132() const { return m_data132; }

private:
    CDTCPSetupData m_data108;
    CDTCPSetupData m_data132;
};

class CSGDTCPSetupProxyMessage : public CHBProxyMessage {
public:
    const CSGDTCPSetupProxyData &data() const { return m_data; }

private:
    CSGDTCPSetupProxyData m_data;
};

class CSGDTCPSetupProxy : public CHBProxy {
public:
    void handleMessage(const CSGDTCPSetupProxyMessage &message) __asm__("FUN_0848cd74");

private:
    char m_pad100[8];
    CDTCPSetupData m_data108;
    CDTCPSetupData m_data132;
};

extern const CHBProxyRequestMap requestMap __asm__("d_09cdcffc");

void CSGDTCPSetupProxy::handleMessage(const CSGDTCPSetupProxyMessage &message)
{
    unsigned id = message.m_id;
    unsigned response = id;
    unsigned type = message.m_type;
    int valid = 0;
    switch (type) {
    case CHBProxyMessage::Response:
        valid = 1;
    case CHBProxyMessage::RequestError:
        setAttributeState(id, valid ? 2 : 1);
        if (valid) {
            switch (id) {
            case 0x80000000:
                m_data108 = message.data().data108();
                break;
            case 0x80000001:
                m_data132 = message.data().data132();
                break;
            case 0x80000002:
                message.data();
                break;
            case 0x80000003:
                message.data();
                break;
            case 0x80000004:
                message.data();
                break;
            case 0x80000005:
                message.data();
                break;
            }
        }
        break;
    case CHBProxyMessage::RequestRejected:
    case CHBProxyMessage::RequestCancelled: {
        unsigned mapped = requestMap.m_responseIds[id];
        if (mapped < 0xc0000000) {
            setAttributeState(mapped, 1);
            response = mapped;
        }
        break;
    }
    }
    dispatch(response, id, type, message.m_sequence);
}
