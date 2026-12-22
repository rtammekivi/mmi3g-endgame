/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN11CMostHandleC1Eiii=0x08defd28 _ZN11CMostHandleD1Ev=0x08defd54 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN19CNavDeviceRouteCtrl12processEventERK10CMostEvent=0x081c0500 _ZN19CNavDeviceRouteCtrl8onUpdateERK14SNCUpdateEvent=0x081bf7a4 __movstrSI12_i4=0x0804d180 */
#include "CNavDeviceRouteCtrl.h"

extern const CHBTraceInfo onCommandTrace __asm__("d_09a75f60");
extern const CHBTraceInfo processEventTrace __asm__("d_09a75f6c");
extern const char updateLog[] __asm__("s_0940c008");
extern const char unexpectedUpdateId[] __asm__("s_0940c034");
extern const char commandLog[] __asm__("s_0940c0c8");
extern const char unexpectedSet[] __asm__("s_0940c0f4");
extern const char unexpectedReasonFunction[] __asm__("s_0940c134");
extern const char unexpectedReason[] __asm__("s_0940c178");

void CNavDeviceRouteCtrl::onCommand(const CMostEvent &event)
{
    CHBTrace trace(&onCommandTrace);
    const CMostEventMessage &message = event.m_message;
    CMostHandle handle(message.m_session, message.m_device, message.m_sender);
    m_log.info(2, commandLog, event.m_message.m_functionId, handle.target(), handle.session());
    int reason = event.m_message.m_opType;
    if (reason == 0) {
        switch (event.m_message.m_functionId) {
        case 1143:
            setRouteCriteria();
            break;
        case 4042:
            setActiveTrip();
            break;
        default:
            trace.info(unexpectedSet, event.m_message.m_functionId);
            break;
        }
    } else {
        switch (event.m_message.m_functionId) {
        case 608:
            sendRoute_NewTrip(handle);
            break;
        case 3936:
            requestTripChange(handle);
            break;
        case 611:
            requestRouteDelete(handle);
            break;
        case 628:
            requestRouteStop(handle);
            break;
        case 629:
            requestRouteCancel(handle);
            break;
        case 1121:
            requestRouteSwitch(handle);
            break;
        case 1126:
            sendRP_DeviationCalculate(handle);
            break;
        case 3952:
            requestRouteSegments(handle);
            break;
        case 3954:
            requestDeviationInfo(handle);
            break;
        case 3953:
            requestSegmentsCancel(handle);
            break;
        case 3429:
            requestRouteList(handle);
            break;
        case 1125:
            requestRouteActivation(handle);
            break;
        case 3941:
            requestTripStore(handle);
            break;
        case 1136:
            requestRI_GetRouteSections(handle);
            break;
        case 4024:
            requestTripImport(handle);
            break;
        case 4026:
            requestTripList(handle);
            break;
        case 4025:
            requestTripExport(handle);
            break;
        default:
            trace.info(unexpectedReasonFunction, reason, event.m_message.m_functionId);
            break;
        }
    }
}

void CNavDeviceRouteCtrl::onUpdate(const SNCUpdateEvent &event)
{
    CHBTrace trace(&processEventTrace);
    const SNCUpdate &update = event.m_update;
    {
        CMostHandle handle = m_proxy->m_handle;
        m_log.info(2, updateLog, handle.target(), handle.session(), event.m_update.m_id);
    }
    switch (event.m_update.m_id) {
    case 0xffffffff:
        trace.warning(unexpectedUpdateId);
        break;
    case 0xc0000000:
        updateActiveRoute(update);
        break;
    case 0x80000000:
        handleResponseRoute_NewTrip(update);
        break;
    case 0x80000001:
        handleTripChange(update);
        break;
    case 0x80000002:
        handleRouteDelete(update);
        break;
    case 0x80000003:
        handleRouteStop(update);
        break;
    case 0xc0000001:
        updateRouteCapacity(update);
        break;
    case 0xc0000002:
        updateRouteStatus();
        break;
    case 0x80000004:
        handleRouteCancel(update);
        break;
    case 0x80000005:
        handleRouteSwitch(update);
        break;
    case 0x80000006:
        handleDeviationCalculate(update);
        break;
    case 0x80000007:
        handleRouteSegments(update);
        break;
    case 0x80000008:
        handleDeviationInfo(update);
        break;
    case 0x80000009:
        handleRouteList(update);
        break;
    case 0x8000000b:
        handleRouteActivation(update);
        break;
    case 0x8000000c:
        handleTripStore(update);
        break;
    case 0x8000000d:
        handleRouteSections(update);
        break;
    case 0x8000000e:
        handleTripImport();
        break;
    case 0x8000000f:
        handleTripExport();
        break;
    case 0x80000011:
        handleTripDelete();
        break;
    case 0x80000010:
        handleTripList();
        break;
    case 0x8000000a:
        handleSendMOSTError(update);
        break;
    }
}

void CNavDeviceRouteCtrl::processEvent(const CMostEvent &event)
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
    case 8:
    case 11:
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
