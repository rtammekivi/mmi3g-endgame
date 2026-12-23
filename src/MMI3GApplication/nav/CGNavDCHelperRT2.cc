/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/mapviewer */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN15CNavGeoPositionC1Ev=0x08340410 _ZN15CNavGeoPositionD1Ev=0x0834043a _ZN15CNavGeoPositionC1ERKS_=0x08340424 _ZN16CGMapGeoPositionC1Ev=0x08d66538 _ZN16CGMapGeoPositionC1ERK12CNavPosition=0x08d66588 _ZN19CNavVehiclePositionC1ERKS_=0x0833c894 _ZN16CNavDestinationsC1Ev=0x080fe408 _ZN16CNavDestinationsD1Ev=0x080fe54c */
#include "CGNavDCHelperRT2.h"
#include "CHBTrace.h"

extern const CHBTraceInfo traceInfo __asm__("d_09d0f94c");
extern const char noStopoverWGS84[] __asm__("s_0984daf0");
extern const char noDestination[] __asm__("s_0984db40");
extern const char noStopover[] __asm__("s_0984db7c");

bool CGNavDCHelperRT2::isGuidanceActive() const
{
    int validity = m_proxy->m_guidanceStateValidity;
    int state = m_proxy->m_guidanceState;
    return validity == CNavRouteProxy::ATTRIBUTE_VALID && state != 3 && state != 0 && state != 4;
}

static inline void setPosition(CGMapPosition &position, CGMapPosition value)
{
    position = value;
}

CGMapPosition CGNavDCHelperRT2::vehiclePosition() const
{
    CGMapPosition result(0.0, 0.0);
    int validity = m_proxy->m_vehiclePositionValidity;
    CNavVehiclePosition position(m_proxy->m_vehiclePosition);
    if (validity == CNavRouteProxy::ATTRIBUTE_VALID)
        setPosition(result, CNavGeoPosition(position.coordinates()).toPosition());
    return result;
}

CGMapPosition CGNavDCHelperRT2::mapPosition() const
{
    CGMapPosition result;
    result = m_mapPosition;
    return result;
}

CNavGeoPosition CGNavDCHelperRT2::stopoverPositionWGS84(int index) const
{
    CHBTrace trace(&traceInfo);
    CNavGeoPosition position;
    if (index < m_destinations.count())
        position = m_destinations[index];
    else
        trace.error(noStopoverWGS84);
    return position;
}

CNavGeoPosition CGNavDCHelperRT2::destinationPositionWGS84() const
{
    CHBTrace trace(&traceInfo);
    CNavGeoPosition position;
    if (m_destinations.count() > 0)
        position = m_destinations[m_destinations.count() - 1];
    else
        trace.error(noDestination);
    return position;
}

CGMapPosition CGNavDCHelperRT2::stopoverPosition(int index) const
{
    CGMapPosition result(0.0, 0.0);
    CGMapGeoPosition position;
    CHBTrace trace(&traceInfo);
    if (index < m_destinations.count()) {
        position.assign(CGMapGeoPosition(m_destinations[index]));
        result = position.toPosition();
    } else {
        trace.error(noStopover);
    }
    return result;
}

CGMapPosition CGNavDCHelperRT2::destinationPosition() const
{
    CGMapPosition result(0.0, 0.0);
    CGMapGeoPosition position;
    CHBTrace trace(&traceInfo);
    if (m_destinations.count() > 0) {
        position.assign(CGMapGeoPosition(m_destinations[m_destinations.count() - 1]));
        result = position.toPosition();
    } else {
        trace.error(noDestination);
    }
    return result;
}

void CGNavDCHelperRT2::updateDestinations()
{
    CNavDestinations destinations;
    int validity = m_routeProxy->m_destinationsValidity;
    destinations = m_routeProxy->m_destinations;
    if (validity == CNavRouteProxy::ATTRIBUTE_VALID) {
        m_destinations.clear();
        for (int i = 0; i < destinations.count(); i++)
            m_destinations.append(destinations[i].m_position);
    }
}
