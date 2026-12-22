/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN11CMostHandleC1Eiii=0x08defd28 _ZN11CMostHandleD1Ev=0x08defd54 __movstrSI12_i4=0x0804d180 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN30CNavDeviceIntersectionZoomCtrl12processEventERK10CMostEvent=0x081c3468 _ZN30CNavDeviceIntersectionZoomCtrl8onUpdateERK14SNCUpdateEvent=0x081c3720 */
#include "CNavDeviceIntersectionZoomCtrl.h"

extern const CHBTraceInfo onCommandTrace __asm__("d_09a75fcc");
extern const CHBTraceInfo processEventTrace __asm__("d_09a75fd8");
extern const char unexpectedStart[] __asm__("s_0940cd0c");
extern const char unexpectedReasonFunction[] __asm__("s_0940cd68");
extern const char unexpectedReason[] __asm__("s_0940cdb4");
extern const char unexpectedUpdateId[] __asm__("s_0940cdf4");

void CNavDeviceIntersectionZoomCtrl::handleZoomImage()
{
    CZoomImageProperty &property = m_fblock->zoomImage();
    if (property.setSession(m_proxy->m_session) && property.setImage(m_proxy->m_image) && m_proxy->m_handle.target()) {
        property.setTarget(m_proxy->m_handle.target());
        if (!property.send()) {
        }
    }
}

void CNavDeviceIntersectionZoomCtrl::onCommand(const CMostEvent &event)
{
    CHBTrace trace(&onCommandTrace);
    const CMostEventMessage &message = event.m_message;
    CMostHandle handle(message.m_session, message.m_device, message.m_sender);
    int reason = event.m_message.m_opType;
    if (reason == 8) {
        switch (event.m_message.m_functionId) {
        case 3603:
            requestZoomStart(handle);
            break;
        case 3620:
            requestZoomStop(handle);
            break;
        case 3621:
            requestZoomImage(handle);
            break;
        default:
            trace.info(unexpectedStart, event.m_message.m_functionId);
            break;
        }
    } else {
        trace.info(unexpectedReasonFunction, reason, event.m_message.m_functionId);
    }
}

void CNavDeviceIntersectionZoomCtrl::onUpdate(const SNCUpdateEvent &event)
{
    CHBTrace trace(&processEventTrace);
    switch (event.m_update.m_id) {
    case 0xffffffff:
        trace.warning(unexpectedUpdateId);
        break;
    case 0xc0000000:
        updateZoomState();
        break;
    case 0xc0000001:
        updateZoomInfo();
        break;
    case 0x80000000:
        handleZoomStart();
        break;
    case 0x80000001:
        handleZoomStop();
        break;
    case 0x80000002:
        handleZoomImage();
        break;
    }
}

void CNavDeviceIntersectionZoomCtrl::processEvent(const CMostEvent &event)
{
    CHBTrace trace(&processEventTrace);
    int reason = event.m_message.m_opType;
    switch (reason) {
    case 12:
        onConnected();
        break;
    case 13:
        onDisconnected();
        break;
    case 8:
        onCommand(event);
        break;
    default:
        trace.error(unexpectedReason);
        break;
    case 14:
        break;
    }
}
