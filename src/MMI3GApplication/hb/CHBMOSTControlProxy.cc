/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN17CInterfaceVersionD1Ev=0x08084da2 */
#include "CHBMOSTControlProxy.h"

void CHBMOSTControlProxy::handleMessage(const CHBMOSTControlNotification &message)
{
    unsigned id = message.m_id;
    unsigned type = message.m_type;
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
            case 0xc0000000:
                m_available = message.m_available;
                break;
            case 0xc0000001:
                m_networkState = message.m_body.m_networkState;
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
                m_result = message.result();
                break;
            case 0x80000001:
                m_result = message.result();
                break;
            case 0x80000002:
                m_result = message.result();
                break;
            }
        }
        break;
    case CHBProxyMessage::RequestRejected:
    case CHBProxyMessage::RequestCancelled: {
        unsigned reply = mostControlReplies.m_responseIds[id];
        if (reply < 0xc0000000) {
            setAttributeState(reply, 1);
            request = reply;
        }
        break;
    }
    }
    dispatch(request, id, type, message.m_sequence);
}
