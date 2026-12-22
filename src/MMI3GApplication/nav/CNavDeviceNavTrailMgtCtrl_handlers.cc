/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN11CMostHandleC1Eiii=0x08defd28 _ZN11CMostHandleD1Ev=0x08defd54 __movstrSI12_i4=0x0804d180 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN15CHBLogdevStreamC1Ei=0x08defe44 _ZN15CHBLogdevStreamD1Ev=0x08defea8 _ZN15CNavSegmentListC1Ev=0x081b030c _ZN15CNavSegmentListD1Ev=0x081b0388 _ZN15CWaypointFilterC1Ev=0x08e30a80 _ZN15CWaypointFilterD1Ev=0x08e30ab0 _ZN10CTrailNameC1Ev=0x08e3ecec _ZN10CTrailNameD1Ev=0x08e3ed6c _ZN25CNavDeviceNavTrailMgtCtrl12processEventERK10CMostEvent=0x081c5754 _ZN25CNavDeviceNavTrailMgtCtrl8onUpdateERK14SNCUpdateEvent=0x081c5270 */
#include "CNavDeviceNavTrailMgtCtrl.h"

extern const CHBTraceInfo handleErrorTrace __asm__("d_09a76000");
extern const CHBTraceInfo paramErrorTrace __asm__("d_09a7600c");
extern const CHBTraceInfo recordingTrace __asm__("d_09a76018");
extern const CHBTraceInfo onCommandTrace __asm__("d_09a76024");
extern const CHBTraceInfo processEventTrace __asm__("d_09a76030");
extern const char recordingFailed[] __asm__("s_0940d1f0");
extern const char handleErrorText[] __asm__("s_0940d228");
extern const char unexpectedUpdateId[] __asm__("s_0940d258");
extern const char paramErrorText[] __asm__("s_0940d294");
extern const char unexpectedStart[] __asm__("s_0940d2c0");
extern const char unexpectedReasonFunction[] __asm__("s_0940d314");
extern const char unexpectedReason[] __asm__("s_0940d35c");

void CNavDeviceNavTrailMgtCtrl::handleWP_Recording(const SNCUpdate &)
{
    CHBTrace trace(&recordingTrace);
    const CMostHandle &handle = m_proxy->m_handle;
    CTrailRecordingProperty &property = m_fblock->trailRecording();
    if (!property.setState(m_proxy->recording()) || !sendResponse(property, handle))
        trace.info(recordingFailed);
}

void CNavDeviceNavTrailMgtCtrl::sendMOSTError(const CMostHandle &handle, unsigned id, int code, int info)
{
    CHBLogdevStream data(4);
    if (info)
        data.appendByte(info);
    CNavFblockProperty *property = 0;
    switch (id) {
    case 0x80000000:
        property = &m_fblock->trailRecording();
        break;
    case 0x80000001:
        property = &m_fblock->trailList();
        break;
    case 0x80000002:
        property = &m_fblock->trailDelete();
        break;
    case 0x80000003:
        property = &m_fblock->trailRename();
        break;
    case 0x80000004:
        property = &m_fblock->trailExport();
        break;
    }
    if (property)
        property->sendError(handle, code, data);
}

void CNavDeviceNavTrailMgtCtrl::handleSendMOSTError(const SNCUpdate &)
{
    CHBTrace trace(&handleErrorTrace);
    CMostHandle handle = m_proxy->m_handle;
    unsigned id = m_proxy->errorId();
    int code = m_proxy->errorCode();
    int info = m_proxy->errorInfo();
    sendMOSTError(handle, id, code, info);
    trace.info(handleErrorText, id, code, info);
}

void CNavDeviceNavTrailMgtCtrl::sendMOSTParamError(const CMostHandle &handle, unsigned id)
{
    CHBTrace trace(&paramErrorTrace);
    sendMOSTError(handle, id, 6, 1);
    trace.info(paramErrorText, id, 6, 1);
}

void CNavDeviceNavTrailMgtCtrl::requestTrailRename(const CMostHandle &handle)
{
    CNavSegmentList trail;
    int mode = 0;
    if (m_device.requestTrailRename(handle, trail, mode))
        m_proxy->trailRename(handle, trail, mode);
    else
        sendMOSTParamError(handle, 0x80000003);
}

void CNavDeviceNavTrailMgtCtrl::requestTrailDelete(const CMostHandle &handle)
{
    CNavSegmentList trail;
    CTrailName name;
    if (m_device.requestTrailDelete(handle, trail, name))
        m_proxy->trailDelete(handle, trail, name);
    else
        sendMOSTParamError(handle, 0x80000002);
}

void CNavDeviceNavTrailMgtCtrl::requestTrailList(const CMostHandle &handle)
{
    int position = 0;
    int count = 0;
    unsigned short fields = 0;
    CWaypointFilter filter;
    CTrailName name;
    CNavSegmentList trail;
    if (m_device.requestTrailList(handle, position, count, fields, filter, name, trail))
        m_proxy->trailList(handle, position, count, fields, filter, name, trail);
    else
        sendMOSTParamError(handle, 0x80000001);
}

void CNavDeviceNavTrailMgtCtrl::onCommand(const CMostEvent &event)
{
    CHBTrace trace(&onCommandTrace);
    const CMostEventMessage &message = event.m_message;
    CMostHandle handle(message.m_session, message.m_device, message.m_sender);
    int reason = event.m_message.m_opType;
    if (reason == 8) {
        switch (event.m_message.m_functionId) {
        case 4010:
            requestWP_Recording(handle);
            break;
        case 4011:
            requestTrailList(handle);
            break;
        case 4012:
            requestTrailDelete(handle);
            break;
        case 4013:
            requestTrailRename(handle);
            break;
        case 4014:
            requestTrailExport(handle);
            break;
        default:
            trace.info(unexpectedStart, event.m_message.m_functionId);
            break;
        }
    } else {
        trace.info(unexpectedReasonFunction, reason, event.m_message.m_functionId);
    }
}

void CNavDeviceNavTrailMgtCtrl::onUpdate(const SNCUpdateEvent &event)
{
    CHBTrace trace(&processEventTrace);
    const SNCUpdate &update = event.m_update;
    switch (event.m_update.m_id) {
    case 0xffffffff:
        trace.warning(unexpectedUpdateId);
        break;
    case 0x80000000:
        handleWP_Recording(update);
        break;
    case 0x80000001:
        handleTrailList(update);
        break;
    case 0x80000002:
        handleTrailDelete(update);
        break;
    case 0x80000003:
        handleTrailRename(update);
        break;
    case 0x80000004:
        handleTrailExport(update);
        break;
    case 0x80000005:
        handleSendMOSTError(update);
        break;
    }
}

void CNavDeviceNavTrailMgtCtrl::processEvent(const CMostEvent &event)
{
    CHBTrace trace(&processEventTrace);
    int reason = event.m_message.m_opType;
    switch (reason) {
    case 12:
        onConnected();
        break;
    case 6:
    case 8:
    case 16:
        onCommand(event);
        break;
    default:
        trace.error(unexpectedReason);
        break;
    case 13:
    case 14:
        break;
    }
}
