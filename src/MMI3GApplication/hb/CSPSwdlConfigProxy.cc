/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN17CInterfaceVersionD1Ev=0x08084da2 */
#include "CSPSwdlConfigClientBase.h"

struct CAttributeTable {
    int m_0[7];
    const unsigned *m_attributes;
};

extern const CAttributeTable swdlConfigAttributes __asm__("d_09ce30c4");

void CSPSwdlConfigClientBaseBroker::handleMessage(const CSwdlConfigNotification &message)
{
    unsigned id = message.m_id;
    unsigned key = id;
    unsigned type = message.m_type;
    int isValid = 0;
    switch (type) {
    case 0x202:
        isValid = 1;
    case 0x203:
        setAttributeState(id, isValid ? 2 : 1);
        if (isValid) {
            switch (id) {
            case 0xfffffffe:
                m_version = message.interfaceVersion();
                break;
            case 0xc0000000:
                m_current = message.m_data.m_current;
                break;
            case 0xc0000001:
                m_name = message.m_data.m_name;
                break;
            case 0xc0000002:
                m_requested = message.m_data.m_requested;
                break;
            }
        }
        break;
    case 0x200:
        isValid = 1;
    case 0x201:
        setAttributeState(id, isValid ? 2 : 1);
        if (isValid) {
            if (id == 0x80000000) {
                m_devices = message.m_data.devices();
                m_available = message.m_data.available();
                m_selected = message.m_data.selected();
                m_enabled = message.m_data.enabled();
            }
        }
        break;
    case 0x204:
    case 0x205: {
        unsigned attribute = swdlConfigAttributes.m_attributes[id];
        if (attribute < 0xc0000000) {
            setAttributeState(attribute, 1);
            key = attribute;
        }
        break;
    }
    }
    dispatch(key, id, type, message.m_sequence);
}
