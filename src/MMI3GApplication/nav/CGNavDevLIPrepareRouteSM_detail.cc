/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -fno-optimize-sibling-calls -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav */
/* asmtree-syms: _ZN10CNavGeoPosC1Ev=0x08340410 _ZN10CNavGeoPosD1Ev=0x0834043a _ZN12CNavLocationD1Ev=0x080ff20c _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringD1Ev=0x08077774 _ZN9CNavRouteC1Ev=0x0833eed4 _ZN9CNavRouteD1Ev=0x0833edd4 */
#include "CGNavDevCtrl.h"
#include "CGNavDevLIPrepareRouteSM.h"

extern const char s_receivedResultOfDetailGetLd[] __asm__("s_0984a638");
extern const char s_alreadyAValidPositionInLdUseThis[] __asm__("s_0984a660");
extern const char s_receivedLessInfosThanExpectedFromDetailget[] __asm__("s_0984a68c");
extern const CHBTraceInfo traceTopicLIPrepareRoute __asm__("d_09d0f818");

void CGNavDevLIPrepareRouteSM::processDetailGet(CGNavDevDetailGet *command)
{
    CHBTrace trace(&traceTopicLIPrepareRoute);
    if (trace.isEnabled(64))
        trace.debug(s_receivedResultOfDetailGetLd, command->location().toString().c_str());
    m_position.setLatitude(0);
    m_position.setLongitude(0);
    command->location().get(NAV_LD_GEO_POS, m_position);
    CHBString navId;
    navId = command->location().readText(NAV_LD_NAV_ID, navId);
    if (m_position.isValid() && !navId.isEmpty()) {
        m_location = command->location();
        m_location.removeField(NAV_LD_NAV_ID);
        m_preparedRoute.getPoint(m_index).setDetails(m_location);
        int usesPosition = 0;
        m_location.clear();
        if (!m_route.getPoint(m_index).m_details.hasDisplayText()) {
            CNavGeoPos position;
            CHBString houseNumber;
            if (m_route.getPoint(m_index).getPosition().get(NAV_LD_GEO_POS, position)) {
                const int hasHouseNumber = m_route.getPoint(m_index).getPosition().getHouseNumber(houseNumber);
                if (position.isValid() && (!hasHouseNumber || !houseNumber.isEmpty())) {
                    if (trace.isEnabled(64))
                        trace.debug(s_alreadyAValidPositionInLdUseThis);
                    m_position.assign(position);
                    usesPosition = 1;
                }
            }
        }
        if (m_route.getPoint(m_index).m_active == POINT_TYPE_WAYPOINT)
            usesPosition = 1;
        m_location.set(NAV_LD_GEO_POS, m_position);
        if (!usesPosition)
            m_location.set(NAV_LD_NAV_ID, navId);
        m_preparedRoute.getPoint(m_index).setPosition(m_location);
        m_index++;
        prepareNextPoint();
    } else {
        setState(state() & ~(1 << STATE_PREPARING_ROUTE));
        if (trace.isEnabled(64))
            trace.debug(s_receivedLessInfosThanExpectedFromDetailget);
        m_preparedRoute = CNavRoute();
        controller()->responseLI_GetPrepareRoute(0, m_preparedRoute);
    }
}
