/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN17CInterfaceVersionD1Ev=0x08084da2 */
#include "CHBProxy.h"

struct CSNCPowerOnOffValues {
    int m_0;
    int m_4;
};

class CSNCPowerOnOffEvent : public CHBProxyMessage {
public:
    const CSNCPowerOnOffValues &values() const { return m_values; }

private:
    CSNCPowerOnOffValues m_values;
};

class CSNCPowerOnOffProxy : public CHBProxy {
public:
    void onMessage(const CSNCPowerOnOffEvent &message) __asm__("FUN_08e4d8b4");

private:
    int m_100;
    int m_104;
};

void CSNCPowerOnOffProxy::onMessage(const CSNCPowerOnOffEvent &message)
{
    unsigned id = message.m_id;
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
                m_100 = message.values().m_0;
                break;
            case 0xc0000001:
                m_104 = message.values().m_4;
                break;
            }
        }
        break;
    case CHBProxyMessage::Response:
        valid = 1;
    case CHBProxyMessage::RequestError:
        setAttributeState(id, valid ? 2 : 1);
        break;
    }
    dispatch(id, id, type, message.m_sequence);
}
