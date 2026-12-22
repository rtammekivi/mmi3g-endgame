/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN11CMostHandleC1Eiii=0x08defd28 _ZN11CMostHandleD1Ev=0x08defd54 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN26CNavDeviceWPNavigationCtrl12processEventERK10CMostEvent=0x081c73cc _ZN26CNavDeviceWPNavigationCtrl8onUpdateERK14SNCUpdateEvent=0x081c6bc0 */
#include "CNavDeviceWPNavigationCtrl.h"

extern const CHBTraceInfo onCommandTrace __asm__("d_09a76058");
extern const CHBTraceInfo processEventTrace __asm__("d_09a76064");
extern const char unexpectedUpdateId[] __asm__("s_0940d6a0");
extern const char unexpectedSet[] __asm__("s_0940d70c");
extern const char unexpectedSetGet[] __asm__("s_0940d754");
extern const char unexpectedReasonFunction[] __asm__("s_0940d7a0");
extern const char unexpectedReason[] __asm__("s_0940d7e8");

void CNavDeviceWPNavigationCtrl::onCommand(const CMostEvent &event)
{
    CHBTrace trace(&onCommandTrace);
    const CMostEventMessage &message = event.m_message;
    CMostHandle handle(message.m_session, message.m_device, message.m_sender);
    if (event.m_message.m_opType == 8) {
        switch (event.m_message.m_functionId) {
        case 3984:
            requestWaypointList(handle);
            break;
        case 3985:
            requestWaypointCount(handle);
            break;
        case 3986:
            requestWaypointSearch(handle);
            break;
        case 4004:
            requestWaypointImportCancel(handle);
            break;
        case 4005:
            requestWaypointExport(handle);
            break;
        case 4008:
            requestWaypointExportCancel(handle);
            break;
        case 3987:
            requestWaypointStore(handle);
            break;
        case 3998:
            requestWaypointGuidance(handle);
            break;
        case 4000:
            requestWaypointImport(handle);
            break;
        case 4002:
            requestDestination(handle);
            break;
        case 4003:
            requestWaypointRename(handle);
            break;
        default:
            trace.info(unexpectedSet, event.m_message.m_functionId);
            break;
        }
    }
    if (event.m_message.m_opType == 1) {
        switch (event.m_message.m_functionId) {
        case 3996:
            setWaypointTrack(handle);
            break;
        case 3997:
            setWaypointPosition(handle);
            break;
        default:
            trace.info(unexpectedSetGet, event.m_message.m_functionId);
            break;
        }
    } else {
        trace.info(unexpectedReasonFunction, event.m_message.m_opType, event.m_message.m_functionId);
    }
}

void CNavDeviceWPNavigationCtrl::onUpdate(const SNCUpdateEvent &event)
{
    CHBTrace trace(&processEventTrace);
    const SNCUpdate &update = event.m_update;
    switch (event.m_update.m_id) {
    case 0xffffffff:
        trace.warning(unexpectedUpdateId);
        break;
    case 0x80000009:
        handleWaypointExport(update);
        break;
    case 0x80000007:
        handleWaypointImport(update);
        break;
    case 0x80000008:
        handleWaypointImportCancel(update);
        break;
    case 0x8000000a:
        handleWaypointExportCancel(update);
        break;
    case 0x80000002:
        handleWaypointSearch(update);
        break;
    case 0x80000000:
        handleWaypointList(update);
        break;
    case 0x80000004:
        handleWaypointDetail(update);
        break;
    case 0x80000006:
        handleWaypointRename(update);
        break;
    case 0x80000003:
        handleWaypointStore(update);
        break;
    case 0x80000005:
        handleWaypointDelete(update);
        break;
    case 0x80000001:
        handleWaypointCount(update);
        break;
    case 0xc0000000:
        updateWaypointGuidance(update);
        break;
    case 0xc0000001:
        updateWaypointStatus(update);
        break;
    case 0xc0000002:
        updateDestination(update);
        break;
    case 0xc0000003:
        updateNextWaypoint(update);
        break;
    case 0xc0000004:
        updateWaypointCompass(update);
        break;
    case 0xc0000005:
        updateWaypointSpeed(update);
        break;
    case 0xc0000006:
        updateWaypointArrival(update);
        break;
    case 0xc0000007:
        updateWaypointAltitude(update);
        break;
    case 0xc0000008:
        updateWaypointDescription(update);
        break;
    case 0xc0000009:
        updateWaypointFlags(update);
        break;
    case 0xc000000a:
        updateWaypointTrack(update);
        break;
    case 0xc000000b:
        updateWaypointPosition(update);
        break;
    case 0x8000000b:
        handleSendMOSTError(update);
        break;
    }
}

void CNavDeviceWPNavigationCtrl::processEvent(const CMostEvent &event)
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
