/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/mapviewer */
/* asmtree-syms: _ZN17CInterfaceVersionD1Ev=0x08084da2 */
#include "CGMap2DMessage.h"

extern CHBProxyRequestMap map2DReplies __asm__("d_09d0d18c");

class CGMap2DMessageProxy : public CHBProxy {
public:
    void handleMessage(const CGMap2DNotification &message) __asm__("FUN_08d2cb60");

private:
    void acknowledge() {}

    CGMap2DAttributes m_attributes;
    int m_states[22];
    CGMap2DCameraState m_camera;
    CGMap2DSelection m_pressed;
    CGMap2DSelection m_released;
    CGMap2DPosition m_dragPosition;
    CGMap2DCameraState m_movedCamera;
    int m_requestState;
    int m_language;
    CGMap2DArea m_area;
};

void CGMap2DMessageProxy::handleMessage(const CGMap2DNotification &message)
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
                m_attributes.m_scale = message.attributes().scale();
                break;
            case 0xc0000001:
                m_attributes.m_rotation = message.attributes().rotation();
                break;
            case 0xc0000002:
                m_attributes.m_viewMode = message.attributes().viewMode();
                break;
            case 0xc0000003:
                m_attributes.m_visibility = message.attributes().visibility();
                break;
            case 0xc0000004:
                m_attributes.m_zoomState = message.attributes().zoomState();
                break;
            case 0xc0000005:
                m_attributes.m_windowZoomState = message.attributes().windowZoomState();
                break;
            case 0xc0000006:
                m_attributes.m_center = message.attributes().center();
                break;
            case 0xc0000007:
                m_attributes.m_pois = message.attributes().pois();
                break;
            case 0xc0000008:
                m_attributes.m_selection = message.attributes().selection();
                break;
            case 0xc0000009:
                m_attributes.m_selectedId = message.attributes().selectedId();
                break;
            case 0xc000000a:
                m_attributes.m_routes = message.attributes().routes();
                break;
            case 0xc000000b:
                m_attributes.m_status = message.attributes().status();
                break;
            case 0xc000000c:
                m_attributes.m_highlighted = message.attributes().highlighted();
                break;
            case 0xc000000d:
                m_attributes.m_restrictions = message.attributes().restrictions();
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
                m_camera = message.m_payload.m_camera;
                break;
            case 0x80000001:
                m_pressed = message.m_payload.m_pressed;
                break;
            case 0x80000004:
                m_released = message.m_payload.m_released;
                break;
            case 0x80000002:
                m_dragPosition = message.m_payload.m_dragPosition;
                break;
            case 0x80000003:
                m_movedCamera = message.m_payload.m_movedCamera;
                break;
            case 0x80000005:
                m_pressed = message.m_payload.m_pressed;
                break;
            case 0x80000008:
                m_requestState = message.m_payload.m_requestState;
                break;
            case 0x80000009:
                m_language = message.m_payload.m_language;
                break;
            case 0x8000000b:
                m_area = message.m_payload.m_area;
                break;
            case 0x8000000c:
                acknowledge();
                break;
            }
        }
        break;
    case CHBProxyMessage::RequestRejected:
    case CHBProxyMessage::RequestCancelled: {
        unsigned reply = map2DReplies.m_responseIds[id];
        if (reply < 0xc0000000) {
            setAttributeState(reply, 1);
            request = reply;
        }
        break;
    }
    }
    dispatch(request, id, type, message.m_sequence);
}
