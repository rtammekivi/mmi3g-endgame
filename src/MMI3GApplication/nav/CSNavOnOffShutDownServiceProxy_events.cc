/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN17CInterfaceVersionD1Ev=0x08084da2 */
#include "CHBProxy.h"

struct CSNavOnOffShutDownServiceValues {
    int m_0;
};

class CSNavOnOffShutDownServiceEvent : public CHBProxyMessage {
public:
    const CSNavOnOffShutDownServiceValues &values() const { return m_values; }

private:
    CSNavOnOffShutDownServiceValues m_values;
};

class CSNavOnOffShutDownServiceProxy : public CHBProxy {
public:
    void onMessage(const CSNavOnOffShutDownServiceEvent &message) __asm__("FUN_08e4542c");

private:
    int m_100;
};

void CSNavOnOffShutDownServiceProxy::onMessage(const CSNavOnOffShutDownServiceEvent &message)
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
            }
        }
        break;
    }
    dispatch(id, id, type, message.m_sequence);
}
