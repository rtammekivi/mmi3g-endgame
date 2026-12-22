/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN17CNavOrderTypeListC1Ei=0x080728b0 _ZN17CNavOrderTypeListD1Ev=0x080728e0 _ZN16CSNCNavRouteImplC1Ev=0x081e9e4c _ZTV16CSNCNavRouteImpl=0x09412798 _ZN15CNavRouteObjectC2Ev=0x08075388 _ZN16CSNCNavRouteStubC2Ev=0x08e52574 _ZN16CRouteRingReaderC2Ev=0x08e45ecc _ZN15CNavOrderVectorC1Ei=0x08e469f4 _ZN20CSNCNavRoute_NewTripC1EP16CSNCNavRouteImpl=0x081ea908 _ZN18CNavRouteDeviationC1EP16CSNCNavRouteImpl=0x081ed8bc _ZN17CNavRouteGRMQueueC1EP16CSNCNavRouteImpl=0x081eb7e0 _ZN16CNavRouteFromICBC1EP16CSNCNavRouteImpl=0x081ebcf8 _ZN16CNavRouteFromGRMC1EP16CSNCNavRouteImpl=0x081ece34 _ZN19SNavTripDestinationC1Ev=0x081d2a6c _ZN19SNavTripDestinationD1Ev=0x081d2acc _ZN12SNavTripInfoC1Ev=0x081d2bc8 _ZN12SNavTripInfoD1Ev=0x081d2c54 */
#include "CSNCNavRouteImpl.h"

extern const int routeOrders[] __asm__("d_09412ed4");
extern const int routeLitLimOrders[] __asm__("d_09412ee4");

enum {
    MAX_ORDERS = 8,
    ROUTE_ORDERS = 4,
    LITLIM_ORDERS = 2,
    ROUTE_STATUS_NONE = 64
};

CSNCNavRouteImpl::CSNCNavRouteImpl()
    : m_auftragVector(MAX_ORDERS), m_newTrip(this), m_guidance(this),
      m_channelSegments(routeRingSpeicherSegments.openRouteDisplayChannel()),
      m_channelGuidance(routeRingSpeicher.openControlChannel()), m_channelTrip(routeRingSpeicherTrip.openPositioningChannel()),
      m_fromGRM(this), m_fromICB(this), m_grmQueue(this)
{
    setNotification(0);
    {
        SNavTripDestination destination;
        setTripDestination(destination);
    }
    setRouteStatus(ROUTE_STATUS_NONE);
    {
        SNavTripInfo info;
        setTripInfo(info);
    }
}

void CSNCNavRouteImpl::setRingNotification(int isStopped)
{
    CNavOrderTypeList orders(ROUTE_ORDERS);
    orders.insert(0, ROUTE_ORDERS, routeOrders);
    if (!isStopped)
        routeRingSpeicher.setNotificationOn(orders, static_cast<CRouteRingReader *>(this));
    else
        routeRingSpeicher.setNotificationOff(orders, static_cast<CRouteRingReader *>(this));
    orders.resize(0, 0);
    orders.insert(0, LITLIM_ORDERS, routeLitLimOrders);
    if (!isStopped)
        routeRingSpeicherLitLim.setNotificationOn(orders, static_cast<CRouteRingReader *>(this));
    else
        routeRingSpeicherLitLim.setNotificationOff(orders, static_cast<CRouteRingReader *>(this));
}
