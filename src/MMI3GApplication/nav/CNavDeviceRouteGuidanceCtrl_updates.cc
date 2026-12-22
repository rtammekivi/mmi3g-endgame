/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN11CMostHandleC1Eiii=0x08defd28 _ZN11CMostHandleD1Ev=0x08defd54 __movstrSI12_i4=0x0804d180 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN15CHBLogdevStreamC1Ei=0x08defe44 _ZN15CHBLogdevStreamD1Ev=0x08defea8 */
#include "CNavDeviceRouteGuidanceCtrl.h"

extern const CHBTraceInfo sendErrorTrace __asm__("d_09a75ef4");
extern const char sendErrorText[] __asm__("s_0940b9bc");

void CNavDeviceRouteGuidanceCtrl::updateLaneInfo()
{
    CLaneInfoProperty &property = m_fblock->laneInfo();
    property.setState(m_proxy->lanes().m_state);
    if (property.setLanes(m_proxy->lanes().m_lanes))
        if (!property.send()) {
        }
}

short CNavDeviceRouteGuidanceCtrl::encodeDistance(int distance)
{
    if (distance < 0)
        return -1;
    distance = (distance + 50) / 100;
    if (distance <= 32767)
        return distance;
    distance = (distance + 5) / 10;
    if (distance > 32767)
        distance = 32767;
    distance = -distance;
    return distance;
}

void CNavDeviceRouteGuidanceCtrl::handleRouteInfo(const SNCUpdate &)
{
    CRouteInfoProperty &property = m_fblock->routeInfo();
    property.setRouteId(m_proxy->routeId());
    const CRouteDistance &distance = m_proxy->m_distance;
    property.setDistance(distance.m_distance);
    property.setDeviation(distance.m_deviation);
    property.setTime(distance.m_time);
    if (property.setValid(distance.m_valid)) {
        CMostHandle handle = m_proxy->m_handle;
        if (handle.target() != 32767)
            property.setTarget(handle.target());
        property.send();
    }
}

static inline short encodeTime(int time)
{
    if (time > 0)
        return (time + 30000) / 60000;
    return time;
}

void CNavDeviceRouteGuidanceCtrl::handleRouteInfoEx()
{
    int routeId = m_proxy->routeId();
    {
        CRouteInfoExProperty &property = m_fblock->routeInfoEx();
        property.setRouteId(routeId);
        const CRouteDistanceEx &distance = m_proxy->m_distanceEx;
        property.setDistance(distance.m_distance);
        property.setDeviation(distance.m_deviation);
        property.setTime(distance.m_time);
        if (property.setValid(distance.m_valid)) {
            CMostHandle handle = m_proxy->m_handle;
            if (handle.target() != 32767)
                property.setTarget(handle.target());
            property.send();
        }
    }
    {
        CRouteInfoProperty &property = m_fblock->routeInfo();
        property.setRouteId(routeId);
        const CRouteDistanceEx &distance = m_proxy->m_distanceEx;
        property.setDistance(encodeDistance(distance.m_distance));
        property.setDeviation(encodeDistance(distance.m_deviation));
        property.setTime(encodeTime(distance.m_time));
        if (property.setValid(distance.m_valid)) {
            CMostHandle handle = m_proxy->m_handle;
            if (handle.target() != 32767)
                property.setTarget(handle.target());
            property.send();
        }
    }
}

void CNavDeviceRouteGuidanceCtrl::handleDestinationInfo()
{
    CDestinationInfoProperty &property = m_fblock->destinationInfo();
    property.setRouteId(m_proxy->routeId());
    const CRouteDistance &distance = m_proxy->m_distance;
    property.setDistance(distance.m_distance);
    property.setDeviation(distance.m_deviation);
    property.setTime(distance.m_time);
    if (property.setValid(distance.m_valid)) {
        CMostHandle handle = m_proxy->m_handle;
        if (handle.target() != 32767)
            property.setTarget(handle.target());
        property.send();
    }
}

void CNavDeviceRouteGuidanceCtrl::handleWaypointInfo()
{
    CWaypointInfoProperty &property = m_fblock->waypointInfo();
    property.setRouteId(m_proxy->routeId());
    property.setWaypoint(m_proxy->waypoint());
    const CRouteDistance &distance = m_proxy->m_distance;
    property.setDistance(distance.m_distance);
    property.setDeviation(distance.m_deviation);
    property.setTime(distance.m_time);
    if (property.setValid(distance.m_valid)) {
        CMostHandle handle = m_proxy->m_handle;
        if (handle.target() != 32767)
            property.setTarget(handle.target());
        property.send();
    }
}

void CNavDeviceRouteGuidanceCtrl::handleSendMOSTError(const SNCUpdate &)
{
    CHBTrace trace(&sendErrorTrace);
    CMostHandle handle = m_proxy->m_handle;
    unsigned id = m_proxy->errorId();
    int code = m_proxy->errorCode();
    int info = m_proxy->errorInfo();
    CHBLogdevStream data(4);
    if (info)
        data.appendByte(info);
    CNavFblockProperty *property = 0;
    switch (id) {
    case 0x80000004:
        property = &m_fblock->routeInfoEx();
        break;
    case 0x80000000:
        property = &m_fblock->routeInfo();
        break;
    }
    if (property) {
        property->setErrorCode(code);
        property->setErrorData(data);
        property->setTarget(handle.target());
        property->send();
    }
    trace.info(sendErrorText, id, code, info);
}
