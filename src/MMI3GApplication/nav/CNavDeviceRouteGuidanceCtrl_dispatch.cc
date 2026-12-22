/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN12CMostPayloadC1Ev=0x0807dd08 _ZN12CMostPayloadD1Ev=0x0807d524 _ZN11CMostHandleC1Eiii=0x08defd28 _ZN11CMostHandleD1Ev=0x08defd54 __movstrSI12_i4=0x0804d180 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN27CNavDeviceRouteGuidanceCtrl12processEventERK10CMostEvent=0x081bd08c _ZN27CNavDeviceRouteGuidanceCtrl8onUpdateERK14SNCUpdateEvent=0x081bdcc8 */
#include "CNavDeviceRouteGuidanceCtrl.h"

extern const CHBTraceInfo onCommandTrace __asm__("d_09a75f00");
extern const CHBTraceInfo processEventTrace __asm__("d_09a75f0c");
extern const char unexpectedNotification[] __asm__("s_0940b8d4");
extern const char unexpectedReasonFunction[] __asm__("s_0940b930");
extern const char unexpectedReason[] __asm__("s_0940b97c");
extern const char unexpectedUpdateId[] __asm__("s_0940b9f8");

void CNavDeviceRouteGuidanceCtrl::onNotification(const CMostEvent &event)
{
    CHBTrace trace(&onCommandTrace);
    CNavFblockProperty *property = 0;
    switch (event.m_message.m_functionId) {
    case 0x467:
        property = &m_fblock->routeInfo();
        break;
    case 0xf67:
        property = &m_fblock->routeInfoEx();
        break;
    case 0x468:
        property = &m_fblock->destinationInfo();
        break;
    case 0x469:
        property = &m_fblock->waypointInfo();
        break;
    case 0xf64:
        property = &m_fblock->guidanceVersion();
        break;
    }
    if (property) {
        const CMostEventMessage &message = event.m_message;
        switch (event.m_message.m_opType) {
        case 17:
            property->addClient(message.m_sender);
            break;
        case 18:
            property->removeClient(message.m_sender);
            break;
        }
    } else {
        trace.info(unexpectedNotification, event.m_message.m_functionId);
    }
}

void CNavDeviceRouteGuidanceCtrl::registerProperties()
{
    m_fblock->routeInfo().registerClient(this);
    m_fblock->routeInfoEx().registerClient(this);
    m_fblock->destinationInfo().registerClient(this);
    m_fblock->waypointInfo().registerClient(this);
    m_fblock->guidanceVersion().registerClient(this);
}

void CNavDeviceRouteGuidanceCtrl::getGuidanceVersion(const CMostHandle &handle)
{
    CGuidanceVersionProperty &version = m_fblock->guidanceVersion();
    int target = handle.target();
    if (version.version() == version.supportedVersion()) {
        version.setTarget(target);
        version.send();
    } else {
        CMostPayload data;
        version.setErrorCode(65);
        version.setErrorData(data);
        version.setTarget(target);
        version.send();
    }
}

int CNavDeviceRouteGuidanceCtrl::onCommand(const CMostEvent &event)
{
    CHBTrace trace(&onCommandTrace);
    const CMostEventMessage &message = event.m_message;
    CMostHandle handle(message.m_session, message.m_device, message.m_sender);
    int reason = event.m_message.m_opType;
    if (reason == 1) {
        switch (event.m_message.m_functionId) {
        case 0x467:
            getRouteInfo(handle);
            break;
        case 0xf67:
            getRouteInfoEx(handle);
            break;
        case 0x468:
            getDestinationInfo(handle);
            break;
        case 0x469:
            getWaypointInfo(handle);
            break;
        case 0xf64:
            getGuidanceVersion(handle);
            break;
        }
    } else {
        trace.info(unexpectedReasonFunction, reason, event.m_message.m_functionId);
    }
    return 0;
}

void CNavDeviceRouteGuidanceCtrl::processEvent(const CMostEvent &event)
{
    CHBTrace trace(&processEventTrace);
    switch (event.m_message.m_opType) {
    case 12:
        onConnected();
        break;
    case 0:
    case 1:
    case 2:
    case 8:
    case 16:
        onCommand(event);
        break;
    case 17:
    case 18:
        onNotification(event);
        break;
    default:
        trace.warning(unexpectedReason);
        break;
    case 13:
    case 14:
        break;
    }
}

void CNavDeviceRouteGuidanceCtrl::onUpdate(const SNCUpdateEvent &event)
{
    CHBTrace trace(&processEventTrace);
    const SNCUpdate &update = event.m_update;
    switch (event.m_update.m_id) {
    case 0xffffffff:
        trace.warning(unexpectedUpdateId);
        break;
    case 0xc0000000:
        updateGuidanceState(update);
        break;
    case 0xc0000001:
        updateCurrentRoad(update);
        break;
    case 0xc0000002:
        updateTurnToRoad(update);
        break;
    case 0xc0000003:
        updateDestination(update);
        break;
    case 0xc0000004:
        updateNextTurn(update);
        break;
    case 0xc0000005:
        updateSignpost(update);
        break;
    case 0xc0000006:
        updateExitNumber(update);
        break;
    case 0xc0000007:
        updateDistanceToTurn(update);
        break;
    case 0xc0000008:
        updateGuidanceMode(update);
        break;
    case 0xc0000009:
        updateRecommendation(update);
        break;
    case 0xc000000e:
        updateRouteState(update);
        break;
    case 0xc000000f:
        updateBargraph(update);
        break;
    case 0xc0000010:
        updateTurnList();
        break;
    case 0xc0000011:
        updateTrafficOffset();
        break;
    case 0xc0000012:
        updateLaneInfo();
        break;
    case 0xc0000013:
        updateJunctionView(update);
        break;
    case 0xc0000014:
        updateTollInfo();
        break;
    case 0x80000004:
        handleRouteInfoEx();
        break;
    case 0x80000000:
        handleRouteInfo(update);
        break;
    case 0x80000001:
        handleDestinationInfo();
        break;
    case 0x80000002:
        handleWaypointInfo();
        break;
    case 0x80000003:
        handleSendMOSTError(update);
        break;
    }
}
