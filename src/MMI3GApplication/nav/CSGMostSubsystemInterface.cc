/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN17CInterfaceVersionD1Ev=0x08084da2 */
#include "CSGMostSubsystemInterface.h"

enum { ATTRIBUTE_NETWORK_STATE = 0xc0000000 };

void CSGMostSubsystemProxy::handleMessage(const CSGMostSubsystemMessage &message)
{
    unsigned id = message.m_id;
    unsigned type = message.m_type;
    int valid = 0;
    switch (type) {
    case CHBInterfaceMessage::ATTRIBUTE:
        valid = 1;
    case CHBInterfaceMessage::ATTRIBUTE_ERROR:
        setAttributeState(id, valid ? 2 : 1);
        if (valid) {
            switch (id) {
            case CHBInterfaceMessage::INTERFACE_VERSION:
                m_version = message.interfaceVersion();
                break;
            case ATTRIBUTE_NETWORK_STATE:
                m_networkState = message.data().networkState();
                break;
            }
        }
        break;
    }
    dispatch(id, id, type, message.m_sequence);
}
