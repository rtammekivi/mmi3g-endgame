/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN11CMostHandleC1Eiii=0x08defd28 _ZN11CMostHandleD1Ev=0x08defd54 __movstrSI12_i4=0x0804d180 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN25CNavDevicePositioningCtrl12processEventERK10CMostEvent=0x081c0a88 _ZN25CNavDevicePositioningCtrl8onUpdateERK14SNCUpdateEvent=0x081c10b8 _ZN12CNavPositionC1Ev=0x08e388b8 _ZN12CNavPositionD1Ev=0x08e38900 _ZN12CWgsPositionC1Ev=0x081d5bcc _ZN12CWgsPositionD1Ev=0x081d5c24 */
#include "CNavDevicePositioningCtrl.h"

extern const CHBTraceInfo onCommandTrace __asm__("d_09a75f84");
extern const CHBTraceInfo processEventTrace __asm__("d_09a75f90");
extern const char unexpectedSet[] __asm__("s_0940c438");
extern const char unexpectedReasonFunction[] __asm__("s_0940c480");
extern const char unexpectedReason[] __asm__("s_0940c4c8");
extern const char unexpectedUpdateId[] __asm__("s_0940c534");

void CNavDevicePositioningCtrl::setPosition(const CMostHandle &)
{
    CNavPosition request;
    if (m_device.requestPosition(request)) {
        CWgsPosition position;
        position.m_heading = request.m_heading;
        position.m_longitude = request.m_longitude;
        position.m_latitude = request.m_latitude;
        position.m_state = request.m_state;
        position.m_quality = request.m_quality;
        m_proxy->setPosition(position);
    }
}

int CNavDevicePositioningCtrl::onCommand(const CMostEvent &event)
{
    CHBTrace trace(&onCommandTrace);
    const CMostEventMessage &message = event.m_message;
    CMostHandle handle(message.m_session, message.m_device, message.m_sender);
    int reason = event.m_message.m_opType;
    if (reason == 0) {
        switch (event.m_message.m_functionId) {
        case 0x243:
            setPosition(handle);
            break;
        case 0xf47:
            setSimulation(handle);
            break;
        default:
            trace.info(unexpectedSet, event.m_message.m_functionId);
            break;
        }
    } else {
        switch (event.m_message.m_functionId) {
        case 0x444:
            searchPosition(handle);
            break;
        case 0xf45:
            convertPosition(handle);
            break;
        default:
            trace.info(unexpectedReasonFunction, reason, event.m_message.m_functionId);
            break;
        }
    }
    return 0;
}

void CNavDevicePositioningCtrl::processEvent(const CMostEvent &event)
{
    CHBTrace trace(&processEventTrace);
    int reason = event.m_message.m_opType;
    switch (reason) {
    case 12:
        onConnected();
        break;
    case 0:
    case 1:
    case 2:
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

void CNavDevicePositioningCtrl::onUpdate(const SNCUpdateEvent &event)
{
    CHBTrace trace(&processEventTrace);
    const SNCUpdate &update = event.m_update;
    switch (event.m_update.m_id) {
    case 0xffffffff:
        trace.warning(unexpectedUpdateId);
        break;
    case 0xc0000000:
        updatePositionInfo(update);
        break;
    case 0xc0000002:
        updateMapMatching(update);
        break;
    case 0xc0000003:
        updateTime(update);
        break;
    case 0xc0000004:
        updatePosition(update);
        break;
    case 0xc0000005:
        updateSensorState(update);
        break;
    case 0xc0000006:
        updateGpsInfo(update);
        break;
    case 0xc0000008:
        updatePositionDescription(update);
        break;
    case 0xc0000007:
        updateOdometer(update);
        break;
    case 0x80000000:
        handlePositionSet(update);
        break;
    case 0x80000001:
        handlePositionSearch(update);
        break;
    case 0x80000003:
        handlePositionConversion(update);
        break;
    case 0x80000002:
        handleSendMOSTError(update);
        break;
    }
}
