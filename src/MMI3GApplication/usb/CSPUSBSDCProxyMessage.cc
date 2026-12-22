/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN17CInterfaceVersionD1Ev=0x08084da2 */
#include "CSPUSBSDCProxy.h"

extern const CHBProxyRequestMap requestMap __asm__("d_09d08ad8");

void CSPUSBSDCProxy::handleMessage(const CSPUSBSDCNotification &message)
{
    unsigned id = message.m_id;
    unsigned attribute = id;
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
                m_devices = message.data().devices();
                break;
            case 0xc0000001:
                m_state = message.data().state();
                break;
            case 0xc0000002:
                m_powerStates = message.data().powerStates();
                break;
            case 0xc0000003:
                m_mode = message.data().mode();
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
                m_unplugResult = message.data().unplugResult();
                break;
            case 0x80000001:
                m_deviceId = message.data().deviceId();
                m_deviceType = message.data().deviceType();
                m_deviceState = message.data().deviceState();
                m_deviceName = message.data().deviceName();
                m_vendor = message.data().vendor();
                m_product = message.data().product();
                m_mounted = message.data().mounted();
                m_powered = message.data().powered();
                m_busy = message.data().busy();
                m_deviceResult = message.data().deviceResult();
                break;
            case 0x80000002:
                m_switchResult = message.data().switchResult();
                break;
            case 0x80000003:
                m_powerResult = message.data().powerResult();
                break;
            }
        }
        break;
    case CHBProxyMessage::RequestRejected:
    case CHBProxyMessage::RequestCancelled: {
        unsigned mapped = requestMap.m_responseIds[id];
        if (mapped < 0xc0000000) {
            setAttributeState(mapped, 1);
            attribute = mapped;
        }
        break;
    }
    }
    dispatch(attribute, id, type, message.m_sequence);
}
