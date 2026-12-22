/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZTV26CNavDeviceWPNavigationCtrl=0x0940d5b0 _ZN26CNavDeviceWPNavigationCtrlC1Ei=0x081c760c _ZN9CHBObjectC2Ev=0x08075388 _ZN23CMostNotificationClientC2Ev=0x08c55ea4 _ZN16CMostEventClientC2Ev=0x08182f60 _ZN25CSNCNavWPNavigationClientC2Ev=0x081e005c _ZN24CNavExDeviceWPNavigationC1Ei=0x08e2068c _ZN11CMostHandleC1Ev=0x08defd08 _ZN11CMostHandleD1Ev=0x08defd54 _ZN20CWaypointDescriptionC1Ev=0x08e310a8 _ZN20CWaypointDescriptionD1Ev=0x08e310dc hbEmptyString=0x09a31390 _ZN18CSelectionCriteriaC1Ev=0x08e3a9fc _ZN18CSelectionCriteriaD1Ev=0x08e3aab0 _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 */
#include "CNavDeviceWPNavigationCtrl.h"

extern const char proxyName[] __asm__("s_0940d844");
extern const unsigned notificationUpdateIds[] __asm__("d_0940d640");
extern const unsigned responseUpdateIds[] __asm__("d_0940d610");

CNavDeviceWPNavigationCtrl::CNavDeviceWPNavigationCtrl(int instance)
    : m_160(0), m_fblock(getNavigationFblock(instance, this, 0)), m_proxy(getCSNCNavWPNavigationProxy(proxyName)), m_device(instance)
{
    {
        CWaypointGuidanceProperty &property = m_fblock->waypointGuidance();
        property.setActive(0);
        property.setMode(0);
        if (property.setRouteId(0))
            property.send();
    }
    {
        CWaypointStatusProperty &property = m_fblock->waypointStatus();
        property.setState(0);
        if (property.setCount(0))
            property.send();
    }
    m_device.updateDestination(CMostHandle(), CSelectionCriteria());
    {
        CNextWaypointProperty &property = m_fblock->nextWaypoint();
        property.setIndex(0);
        property.setDistance(0);
        property.setDirection(0);
        if (property.setTime(0))
            property.send();
    }
    {
        CWaypointCompassProperty &property = m_fblock->waypointCompass();
        property.setHeading(0);
        property.setBearing(0);
        property.setDistance(0);
        if (property.setState(0))
            property.send();
    }
    {
        CWaypointArrivalProperty &property = m_fblock->waypointArrival();
        property.setDistance(0);
        property.setTime(0);
        if (property.setState(0))
            property.send();
    }
    {
        CWaypointSpeedProperty &property = m_fblock->waypointSpeed();
        property.setSpeed(0);
        property.setAverage(0);
        if (property.setState(0))
            property.send();
    }
    {
        CWaypointAltitudeProperty &property = m_fblock->waypointAltitude();
        property.setAltitude(0);
        if (property.setState(0))
            property.send();
    }
    {
        CMostHandle handle;
        CHBString name;
        CWaypointDescription description;
        m_device.updateDescription(handle, name, description);
    }
    {
        CWaypointPositionProperty &property = m_fblock->waypointPosition();
        property.setLongitude(0);
        property.setLatitude(0);
        property.setAltitude(0);
        property.setHeading(0);
        if (property.setState(0))
            property.send();
    }
    {
        CWaypointTrackProperty &property = m_fblock->waypointTrack();
        property.setIndex(0);
        property.setCount(0);
        property.setLength(0);
        property.setTime(0);
        if (property.setState(0))
            property.send();
    }
    for (int i = 0; i < 12; i++)
        m_proxy->registerUpdate(notificationUpdateIds[i], this);
    for (int i = 0; i < 12; i++)
        m_proxy->registerUpdate(responseUpdateIds[i], this);
}
