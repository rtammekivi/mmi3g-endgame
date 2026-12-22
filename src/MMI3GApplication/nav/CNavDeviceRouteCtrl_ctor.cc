/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZTV19CNavDeviceRouteCtrl=0x0940bb34 _ZN19CNavDeviceRouteCtrlC1Ei=0x081bfdfc _ZN9CHBObjectC2Ev=0x08075388 _ZN23CMostNotificationClientC2Ev=0x08c55ea4 _ZN16CMostEventClientC2Ev=0x08182f60 _ZN18CSNCNavRouteClientC2Ev=0x081d4410 _ZN17CNavExDeviceRouteC1Ei=0x08e23a74 _ZN9CHBLoggerC1ERK9CHBStringi=0x08df1834 _ZN11CMostHandleC1Ev=0x08defd08 _ZN11CMostHandleD1Ev=0x08defd54 _ZN5CTripC1Ev=0x08e34a44 _ZN5CTripD1Ev=0x08e34a98 _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _ZN15CNavSegmentListC1Ev=0x081b030c _ZN15CNavSegmentListD1Ev=0x081b0388 _ZN12CChannelListC1Ei=0x081b5dbc _ZN12CChannelListC1Ev=0x08085636 _ZN12CChannelListD1Ev=0x0808588c _ZN15CHBLogdevStreamC1Ei=0x08defe44 _ZN15CHBLogdevStreamD1Ev=0x08defea8 */
#include "CNavDeviceRouteCtrl.h"

extern const char proxyName[] __asm__("s_0940c068");
extern const char loggerName[] __asm__("s_0940c074");
extern const unsigned notificationUpdateIds[] __asm__("d_0940bbdc");
extern const unsigned responseUpdateIds[] __asm__("d_0940bb94");

static inline void responseRouteSegments(CNavExDeviceRoute &device, const CMostHandle &handle, unsigned short routeHandle, const CNavSegmentList &segments, unsigned char last)
{
    device.responseRouteSegments(handle, routeHandle, segments, last);
}

CNavDeviceRouteCtrl::CNavDeviceRouteCtrl(int instance)
    : m_160(0), m_fblock(getNavigationFblock(instance, this, 0)), m_proxy(getCSNCNavRouteProxy(proxyName)), m_device(instance), m_log(loggerName, 117)
{
    {
        CCalculationProgressProperty &property = m_fblock->calculationProgress();
        if (property.setProgress(0))
            property.send();
    }
    {
        CCalculationStateProperty &property = m_fblock->calculationState();
        if (property.setState(0))
            property.send();
    }
    {
        CRouteCriteriaProperty &property = m_fblock->routeCriteria();
        property.setRouteHandle(0);
        property.setCriteria(0);
        property.setDynamic(0);
        if (property.setOptions(0))
            property.send();
    }
    {
        CRouteCountProperty &property = m_fblock->routeCount();
        if (property.setCount(0))
            property.send();
    }
    {
        CRouteCapacityProperty &property = m_fblock->routeCapacity();
        if (property.setCapacity(64))
            property.send();
    }
    updateRouteStatus();
    responseRouteSegments(m_device, CMostHandle(), 0, CNavSegmentList(), 0);
    {
        CDeviationInfoProperty &property = m_fblock->deviationInfo();
        property.setLength(0);
        property.setTime(0);
        if (property.setState(0))
            property.send();
    }
    {
        CActiveTripProperty &property = m_fblock->activeTrip();
        if (property.setTripId(0)) {
            CTrip trip;
            CHBLogdevStream stream(512);
            if (trip.CTrip::serialize(stream) && property.setTrip(stream))
                property.send();
        }
    }
    for (int i = 0; i < 3; i++)
        m_proxy->registerUpdate(notificationUpdateIds[i], this);
    for (int i = 0; i < 18; i++)
        m_proxy->registerUpdate(responseUpdateIds[i], this);
}
