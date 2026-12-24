/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
/* asmtree-syms: _ZN17CInterfaceVersionD1Ev=0x08084da2 */
#include "CHBProxy.h"

class CSGNetworkMasterDiagnosticsProxyData {
public:
    const int &value100() const { return m_value100; }
    const int &value104() const { return m_value104; }
    const int &value108() const { return m_value108; }
    const int &value112() const { return m_value112; }
    const int &value116() const { return m_value116; }
    const bool &value120() const { return m_value120; }
    const int &value152() const { return m_value152; }

private:
    int m_value100;
    int m_value104;
    int m_value108;
    int m_value112;
    int m_value116;
    bool m_value120;
    int m_value152;
};

class CSGNetworkMasterDiagnosticsProxyMessage : public CHBProxyMessage {
public:
    const CSGNetworkMasterDiagnosticsProxyData &data() const { return m_data; }

private:
    CSGNetworkMasterDiagnosticsProxyData m_data;
};

class CSGNetworkMasterDiagnosticsProxy : public CHBProxy {
public:
    void handleMessage(const CSGNetworkMasterDiagnosticsProxyMessage &message) __asm__("FUN_09373f60");

private:
    int m_value100;
    int m_value104;
    int m_value108;
    int m_value112;
    int m_value116;
    bool m_value120;
    int m_states[6];
    int m_responseState;
    int m_value152;
};

extern const CHBProxyRequestMap requestMap __asm__("d_09d8ea48");

void CSGNetworkMasterDiagnosticsProxy::handleMessage(const CSGNetworkMasterDiagnosticsProxyMessage &message)
{
    unsigned id = message.m_id;
    unsigned response = id;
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
            case 0xc0000003:
                m_value100 = message.data().value100();
                break;
            case 0xc0000002:
                m_value104 = message.data().value104();
                break;
            case 0xc0000001:
                m_value108 = message.data().value108();
                break;
            case 0xc0000004:
                m_value112 = message.data().value112();
                break;
            case 0xc0000005:
                m_value116 = message.data().value116();
                break;
            case 0xc0000000:
                m_value120 = message.data().value120();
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
                m_value152 = message.data().value152();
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
