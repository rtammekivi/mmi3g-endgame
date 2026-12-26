/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav */
/* asmtree-syms: _ZN12CGNavDevRGSMC1EP12CGNavDevCtrl=0x08d74730 _ZN12CGNavDevRGSMC2ERK9CHBStringP12CGNavDevCtrl=0x08d74638 _ZN12CNavLocationC1Ev=0x08343ed8 _ZN15CGNavDevMachineC2ERK9CHBStringP12CGNavDevCtrl=0x08d847d8 _ZN17CGNavDevDetailGetC1EP23CGNavDevCommandListener=0x08d8e7ac _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _ZN9CNavRouteC1Ev=0x0833eed4 _ZN9CNavRouteD1Ev=0x0833edd4 _ZTV12CGNavDevRGSM=0x0983f320 */
#include "CGNavDevCtrl.h"

extern const char s_cGNavDevRGSM[] __asm__("s_0983ff60");

CGNavDevRGSM::CGNavDevRGSM(const CHBString &name, CGNavDevCtrl *controller)
    : CGNavDevMachine(name, controller), m_isRouteValid(0), m_routeHandle(0), m_hasStartPosition(0), m_detailGet(this), m_isBlockActive(0), m_distance(0), m_time(0), m_direction(0), m_isRoadDistanceActive(0), m_isRoadDistanceCancelled(0), m_isRestartedAfterReboot(0), m_isBlocked(0), m_isGuidanceActive(0), m_activeRouteHandle(0), m_changeRequest(0), m_isStopPending(0)
{
    m_route = CNavRoute();
    m_pendingRoute = CNavRoute();
    setGuidanceState(GUIDANCE_INACTIVE);
    m_destinationId = -1;
    m_isDestinationReached = 0;
}

CGNavDevRGSM::CGNavDevRGSM(CGNavDevCtrl *controller)
    : CGNavDevMachine(s_cGNavDevRGSM, controller), m_isRouteValid(0), m_routeHandle(0), m_hasStartPosition(0), m_detailGet(this), m_isBlockActive(0), m_distance(0), m_time(0), m_direction(0), m_isRoadDistanceActive(0), m_isRoadDistanceCancelled(0), m_isRestartedAfterReboot(0), m_isBlocked(0), m_isGuidanceActive(0), m_activeRouteHandle(0), m_changeRequest(0), m_isStopPending(0)
{
    m_route = CNavRoute();
    m_pendingRoute = CNavRoute();
    setGuidanceState(GUIDANCE_INACTIVE);
    m_destinationId = -1;
    m_isDestinationReached = 0;
}
