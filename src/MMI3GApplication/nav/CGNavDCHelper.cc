/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/mapviewer */
/* asmtree-syms: _ZN13CGNavDCHelperC2Ev=0x08da8ed4 _ZN17CGNavDCHelperBaseC2Ev=0x08075388 _ZN14CGNavMapClientC2Ev=0x08108aec _ZN16CGMapEventSourceC2Eih=0x0811e550 _ZTV13CGNavDCHelper=0x0984dd48 _ZN12CNavLocationC1Ev=0x08343ed8 _ZN12CNavLocationC1ERKS_=0x08343194 _ZN12CNavLocationD1Ev=0x080ff20c _ZN17CGNavManeuverInfoC1Ev=0x0833fb94 _ZN21CGNavManeuverDistanceC1Ev=0x08345548 */
#include "CGNavDCHelperObject.h"

extern const char deviceName[] __asm__("s_0984dd80");

CGNavDCHelper::CGNavDCHelper()
    : CGMapEventSource(-2, 255), m_proxy(CGNavMapDeviceProxy::getInstance(deviceName)), m_vehiclePosition(0.0, 0.0), m_mapPosition(0.0, 0.0),
      m_roadClass(0), m_guidanceState(255), m_isVicinityPending(0)
{
    registerClient();
    m_proxy->requestNotification(0xc000002b, this);
    m_proxy->requestNotification(0xc000000a, this);
    m_proxy->requestNotification(0xc0000003, this);
    m_proxy->requestNotification(0xc0000001, this);
    m_proxy->requestNotification(0xc0000039, this);
    m_proxy->requestNotification(0xc0000000, this);
}

void CGNavDCHelper::setNextWaypoint(const CNavLocation &location)
{
    CNavLocation waypoint;
    if (!location.isEmpty())
        waypoint = location;
    else
        waypoint = m_vehicleLocation;
    m_proxy->setNextWaypoint(this, waypoint);
}
