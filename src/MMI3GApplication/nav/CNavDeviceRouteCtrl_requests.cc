/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN11CMostHandleC1Eiii=0x08defd28 _ZN11CMostHandleD1Ev=0x08defd54 __movstrSI12_i4=0x0804d180 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _ZN15CNavSegmentListC1Ev=0x081b030c _ZN15CNavSegmentListD1Ev=0x081b0388 _ZN12CChannelListC1Ei=0x081b5dbc _ZN12CChannelListC1Ev=0x08085636 _ZN12CChannelListD1Ev=0x0808588c _ZN12CMostPayloadC1ERKS_=0x0807d454 _ZN12CMostPayloadD1Ev=0x0807d524 _ZN13CHBByteReaderC1ERK12CMostPayload=0x08df0cd0 _ZN13CHBByteReaderD1Ev=0x08df0cec _ZN15CTripDefinitionC1Ei=0x08e31f4c _ZN15CTripDefinitionD1Ev=0x08e322b0 _ZN18CSelectionCriteriaC1Ev=0x08e3a9fc _ZN18CSelectionCriteriaD1Ev=0x08e3aab0 _ZN17CDeviationRequestC1Ev=0x08e3df6c _ZN17CDeviationRequestD1Ev=0x08e3dfdc _ZN11CTripChangeC1Ev=0x08e3ce54 _ZN11CTripChangeD1Ev=0x08e3cec4 hbEmptyString=0x09a31390 */
#include "CNavDeviceRouteCtrl.h"

extern const CHBTraceInfo newTripTrace __asm__("d_09a75f54");
extern const CHBTraceInfo deviationTrace __asm__("d_09a75f48");
extern const CHBTraceInfo routeSectionsTrace __asm__("d_09a75f3c");
extern const char newTripAddress[] __asm__("s_0940bc00");
extern const char newTripAddressLog[] __asm__("s_0940bc38");
extern const char newTripSize[] __asm__("s_0940bc70");
extern const char newTripSizeLog[] __asm__("s_0940bcb0");
extern const char newTripFailed[] __asm__("s_0940bcf4");
extern const char newTripFailedLog[] __asm__("s_0940bd34");
extern const char deviationFailed[] __asm__("s_0940bd74");
extern const char weirdSize[] __asm__("s_0940c080");

void CNavDeviceRouteCtrl::sendRoute_NewTrip(const CMostHandle &handle)
{
    CHBTrace trace(&newTripTrace);
    CTripDefinition trip(8);
    int mode = 0;
    CSelectionCriteria options;
    trace.info(newTripAddress, handle.target());
    m_log.info(2, newTripAddressLog, handle.target());
    if (m_device.requestRoute_NewTrip(handle, trip, mode, options)) {
        trace.info(newTripSize, trip.segments().size());
        m_log.info(2, newTripSizeLog, trip.segments().size());
        m_proxy->newTrip(handle, trip, mode, options);
    } else {
        trace.error(newTripFailed);
        m_log.error(2, newTripFailedLog);
    }
}

void CNavDeviceRouteCtrl::sendRP_DeviationCalculate(const CMostHandle &handle)
{
    CHBTrace trace(&deviationTrace);
    int routeHandle = 0;
    int mode = 0;
    CDeviationRequest request;
    if (m_device.requestDeviationCalculate(handle, routeHandle, mode, request))
        m_proxy->deviationCalculate(handle, routeHandle, request);
    else
        trace.error(deviationFailed);
}

void CNavDeviceRouteCtrl::requestRouteList(const CMostHandle &handle)
{
    CRouteListProperty &property = m_fblock->routeList();
    unsigned short position = property.position();
    int size = property.size();
    unsigned char criteria = property.criteria();
    unsigned char direction = property.direction();
    unsigned char mode = property.mode();
    unsigned char filter = property.filter();
    int options = property.options();
    m_proxy->routeList(handle, position, size, criteria, direction, mode, filter, options);
}

void CNavDeviceRouteCtrl::requestRouteActivation(const CMostHandle &handle)
{
    CMostHandle target = handle;
    target.setSession(0);
    unsigned short mode = m_fblock->routeActivation().mode();
    m_proxy->routeActivation(target, mode, 0);
}

void CNavDeviceRouteCtrl::requestTripList(const CMostHandle &handle)
{
    CNavSegmentList position;
    int count = 0;
    if (m_device.requestTripList(handle, position, count))
        m_proxy->tripList(handle, position, count);
}

void CNavDeviceRouteCtrl::requestTripChange(const CMostHandle &handle)
{
    unsigned short routeHandle = 0;
    unsigned char type = 0;
    CHBString name;
    CChannelList waypoints;
    CTripChange change;
    if (m_device.requestTripChange(handle, routeHandle, type, name, waypoints, change))
        m_proxy->tripChange(handle, routeHandle, type, name, waypoints, change);
}

void CNavDeviceRouteCtrl::requestRI_GetRouteSections(const CMostHandle &handle)
{
    CHBTrace trace(&routeSectionsTrace);
    CRouteSectionsProperty &property = m_fblock->routeSections();
    unsigned short routeId = property.routeId();
    CChannelList sections(32);
    {
        CMostPayload payload(property.sections());
        CHBByteReader reader(payload);
        int count = 0;
        reader.read(count);
        if ((unsigned)count > 1024)
            trace.info(weirdSize, count);
        int size = count;
        for (int i = 0; i < size; i++) {
            unsigned char section = 0;
            reader.read(section);
            sections.append(section);
        }
    }
    m_proxy->routeSections(handle, routeId, sections);
}

static inline unsigned char toByte(int value)
{
    return value;
}

static inline unsigned short toWord(int value)
{
    return value;
}

void CNavDeviceRouteCtrl::requestRouteSegments(const CMostHandle &handle)
{
    int routeHandle = 0;
    int count = 0;
    int mode = 0;
    CChannelList channels;
    CNavSegmentList from;
    int last = 0;
    CNavSegmentList to;
    if (m_device.requestRouteSegments(handle, routeHandle, count, mode, channels, from, last, to))
        m_proxy->routeSegments(handle, toWord(routeHandle), toWord(count), toByte(mode), channels, from, toByte(last), to);
}
