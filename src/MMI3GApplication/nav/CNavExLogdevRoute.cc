/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN12CMostPayloadC1ERKS_=0x0807d454 _ZN12CMostPayloadC1Ev=0x0807dd08 _ZN12CMostPayloadD1Ev=0x0807d524 _ZN14CNavByteReaderC1ERK12CMostPayload=0x08df0cd0 _ZN14CNavByteReaderD1Ev=0x08df0cec _ZN11CMostHandleC1Ev=0x08defd08 _ZN11CMostHandleD1Ev=0x08defd54 _ZN14CNavDataBufferC1Ei=0x08defe44 _ZN14CNavDataBufferD1Ev=0x08defea8 _ZN9CHBStringD1Ev=0x08077774 _ZN9CHBStringC1EPKc=0x08078040 _ZN18CNavSegmentIdValueC1Ev=0x081b030c _ZN18CNavSegmentIdValueD1Ev=0x081b0388 _ZN20CNavDeviationRequestC1Ev=0x08e3ddb4 _ZN20CNavDeviationRequestD1Ev=0x08e3ddd0 _ZN17CNavDeviationListC1Ev=0x08e3ecec _ZN17CNavDeviationListD1Ev=0x08e3ed6c hbEmptyString=0x09a31390 _ZN23CNavExLogdevRouteClientC1Ev=0x08e2c780 _ZTV17CNavExLogdevRoute=0x09866ce8 _ZN17CNavExLogdevRouteC1Ei=0x08e2cb94 */
#include "CNavExLogdevRoute.h"

extern const CHBTraceInfo requestRouteNewTripTrace __asm__("d_09d10ddc");
extern const char requestRouteNewTripErrorMessage[] __asm__("s_09866d10");
extern const CHBTraceInfo requestVisibilityTrace __asm__("d_09d10d70");
extern const char requestVisibilityErrorMessage[] __asm__("s_09866d7c");
extern const CHBTraceInfo responseGetRouteSectionsTrace __asm__("d_09d10d4c");
extern const char responseGetRouteSectionsErrorMessage[] __asm__("s_09866e28");
extern const CHBTraceInfo responseRouteSectionChangedTrace __asm__("d_09d10d34");
extern const char responseRouteSectionChangedErrorMessage[] __asm__("s_09866e60");
extern const CHBTraceInfo responseNextManeuverDescriptorTrace __asm__("d_09d10d04");
extern const char responseNextManeuverDescriptorErrorMessage[] __asm__("s_09866f0c");
extern const CHBTraceInfo responseNextManeuverDescriptorExTrace __asm__("d_09d10cf8");
extern const char responseNextManeuverDescriptorExMessage0[] __asm__("s_09866f48");
extern const CHBTraceInfo fetchActiveTripDefinitionTrace __asm__("d_09d10cec");
extern const char fetchActiveTripDefinitionErrorMessage[] __asm__("s_09866f88");
extern const CHBTraceInfo requestDeviationCalculateUnblockAllTrace __asm__("d_09d10dac");
extern const char requestDeviationCalculateUnblockAllErrorMessage[] __asm__("s_098670a4");
extern const CHBTraceInfo requestDeviationCalculateJamAheadTrace __asm__("d_09d10db8");
extern const char requestDeviationCalculateJamAheadErrorMessage[] __asm__("s_098670e8");
extern const CHBTraceInfo requestDeviationCalculateWithHRInfoTrace __asm__("d_09d10d94");
extern const char requestDeviationCalculateWithHRInfoErrorMessage[] __asm__("s_09867018");
extern const CHBTraceInfo requestDeleteTrace __asm__("d_09d10d7c");
extern const char requestDeleteErrorMessage[] __asm__("s_09867128");
extern const CHBTraceInfo requestChangeRouteOptionsTrace __asm__("d_09d10dd0");
extern const char requestChangeRouteOptionsErrorMessage[] __asm__("s_09867154");
extern const CHBTraceInfo requestGetRouteSectionsTrace __asm__("d_09d10de8");
extern const char requestGetRouteSectionsErrorMessage[] __asm__("s_09867190");
extern const CHBTraceInfo responseDeviationSegmentsGetTrace __asm__("d_09d10d1c");
extern const char responseDeviationSegmentsGetErrorMessage[] __asm__("s_09866e9c");

CNavExLogdevRoute::CNavExLogdevRoute(int instance)
    : m_instance(instance), m_device(CNavExLogicalDevice::create(instance, &m_client, 0)), m_buffer(2048), m_session(-1)
{
    registerClients();
}

void CNavExLogdevRoute::requestRouteNewTrip(const CNavWritable &trip, int mode, const CNavWritable &destination)
{
    CHBTrace trace(&requestRouteNewTripTrace);
    CNavDataBuffer &buffer = m_buffer;
    buffer.reset(0);
    int ok = trip.write(buffer);
    if (ok) {
        buffer.writeSelection(mode);
        ok = destination.write(buffer);
    }
    if (ok) {
        CNavExNewTripLogdevFunction &function = m_device->newTrip();
        ok = function.setTrip(buffer);
        if (ok)
            ok = function.prepare();
        if (ok)
            function.sendRequest();
    }
    if (!ok)
        trace.info(requestRouteNewTripErrorMessage);
}

void CNavExLogdevRoute::requestGDT_Visibility(const CNavSegmentId &segment, const int &visible)
{
    CHBTrace trace(&requestVisibilityTrace);
    CNavExTripVisibilityLogdevFunction &function = m_device->tripVisibility();
    int visibility = visible;
    CNavDataBuffer &buffer = m_buffer;
    buffer.reset(0);
    if (segment.write(buffer) && function.setVisible(visibility) && function.setSegment(buffer) && function.prepare())
        function.sendRequest();
    else
        trace.info(requestVisibilityErrorMessage);
}

int CNavExLogdevRoute::responseRI_GetRouteSections(int session, int &routeHandle, int &state, CNavRouteSections &sections, int isLast)
{
    CHBTrace trace(&responseGetRouteSectionsTrace);
    unsigned id = (unsigned short)session;
    CNavExRouteSectionsLogdevFunction &function = m_device->routeSections();
    routeHandle = function.routeHandle(id);
    state = function.state(id);
    int ok = sections.parse(function.sections(id));
    if (isLast)
        function.removeSession(id);
    if (!ok)
        trace.info(responseGetRouteSectionsErrorMessage);
    return ok;
}

int CNavExLogdevRoute::responseRI_RouteSectionChanged(unsigned &routeHandle, CNavSegmentId &section, unsigned &change)
{
    int ok = 0;
    CHBTrace trace(&responseRouteSectionChangedTrace);
    CNavExRouteSectionChangedLogdevFunction &function = m_device->routeSectionChanged();
    routeHandle = (unsigned short)function.routeHandle().shortValue();
    {
        CMostPayload payload(function.section().payload());
        ok = section.parse(payload);
        change = (unsigned char)function.change().value();
    }
    if (!ok)
        trace.info(responseRouteSectionChangedErrorMessage);
    return ok;
}

int CNavExLogdevRoute::responseRG_NextManeuverDescriptor(unsigned char &state, unsigned char &count, CNavManeuverDescriptor &descriptor)
{
    int ok = 0;
    CHBTrace trace(&responseNextManeuverDescriptorTrace);
    CNavExNextManeuverDescriptorLogdevFunction &function = m_device->nextManeuverDescriptor();
    {
        CMostPayload payload(function.descriptor().payload());
        ok = descriptor.parse(payload);
    }
    state = descriptor.m_state;
    count = descriptor.m_count;
    if (!ok)
        trace.info(responseNextManeuverDescriptorErrorMessage);
    return ok;
}

int CNavExLogdevRoute::responseRG_NextManeuverDescriptorEx(unsigned char &state, unsigned char &count, CNavManeuverDescriptor &descriptor)
{
    int ok = 0;
    CHBTrace trace(&responseNextManeuverDescriptorExTrace);
    CNavExNextManeuverDescriptorExLogdevFunction &function = m_device->nextManeuverDescriptorEx();
    {
        CMostPayload payload(function.descriptor().payload());
        ok = descriptor.parse(payload);
    }
    state = descriptor.m_state;
    count = descriptor.m_count;
    if (!ok)
        trace.info(responseNextManeuverDescriptorExMessage0);
    return ok;
}

int CNavExLogdevRoute::fetchSensorReplay_ActiveTripDefinition(int &tripId, CNavTripDefinition &trip)
{
    int ok = 0;
    CHBTrace trace(&fetchActiveTripDefinitionTrace);
    CNavExActiveTripDefinitionLogdevFunction &function = m_device->activeTripDefinition();
    tripId = function.tripId().value();
    {
        CMostPayload payload = function.trip().payload();
        ok = trip.parse(payload, 0);
    }
    if (!ok)
        trace.info(fetchActiveTripDefinitionErrorMessage);
    return ok;
}

int CNavExLogdevRoute::sendDeviationCalculate(int routeHandle, const CNavDataBuffer &deviation)
{
    unsigned short route = routeHandle;
    if (routeHandle < 0)
        route = 0;
    CNavExDeviationCalculateLogdevFunction &function = m_device->deviationCalculate();
    function.setRouteHandle(route);
    int ok = function.setDeviation(deviation);
    if (ok)
        ok = function.prepare();
    if (ok)
        function.sendRequest();
    return ok;
}

int CNavExLogdevRoute::requestRP_DeviationCalculateUnblockAll(int routeHandle)
{
    CHBTrace trace(&requestDeviationCalculateUnblockAllTrace);
    if (routeHandle < 0)
        routeHandle = 0;
    CNavDataBuffer &buffer = m_buffer;
    buffer.reset(0);
    buffer.writeCount(1);
    CNavDeviationRequest request;
    request.setUnblockAll();
    int ok = request.write(buffer);
    if (ok)
        ok = sendDeviationCalculate(routeHandle, buffer);
    if (!ok)
        trace.info(requestDeviationCalculateUnblockAllErrorMessage);
    return ok;
}

int CNavExLogdevRoute::requestRP_DeviationCalculateJamAhead(int routeHandle, int length)
{
    CHBTrace trace(&requestDeviationCalculateJamAheadTrace);
    if (length < 0)
        length = 0;
    CNavDataBuffer &buffer = m_buffer;
    buffer.reset(0);
    buffer.writeCount(1);
    CNavDeviationRequest request;
    request.setJamAhead(length);
    int ok = request.write(buffer);
    if (ok)
        ok = sendDeviationCalculate(routeHandle, buffer);
    if (!ok)
        trace.info(requestDeviationCalculateJamAheadErrorMessage);
    return ok;
}

int CNavExLogdevRoute::requestRP_DeviationCalculateWithHRInfo(int routeHandle, int isAvoided, int length, const CNavSegmentId &from, const CNavSegmentId &to)
{
    int type = 4;
    CHBTrace trace(&requestDeviationCalculateWithHRInfoTrace);
    m_buffer.reset(0);
    if (to.isEqual(0))
        type = 3;
    CNavDeviationList list;
    int avoided = 0;
    if (isAvoided)
        avoided = 1;
    CNavDataBuffer &entry = list.append(32);
    entry.writeShort(type);
    entry.writeByte(avoided);
    entry.writeInt(length);
    from.write(entry);
    if (type == 4)
        to.write(entry);
    int ok = sendDeviations(routeHandle, list);
    if (!ok)
        trace.info(requestDeviationCalculateWithHRInfoErrorMessage);
    return ok;
}

int CNavExLogdevRoute::requestRP_DeviationCalculateWithHRInfo(int routeHandle, int isAvoided, int length, const CNavSegmentId &from)
{
    CNavSegmentIdValue none;
    return requestRP_DeviationCalculateWithHRInfo(routeHandle, isAvoided, length, from, none);
}

int CNavExLogdevRoute::requestGDT_Delete(const CNavIntList &trips)
{
    int ok = 0;
    CHBTrace trace(&requestDeleteTrace);
    m_buffer.reset(0);
    CNavExTripDeleteLogdevFunction &function = m_device->tripDelete();
    int count = trips.size();
    m_buffer.writeCount(count);
    for (int i = 0; i < count; i++)
        m_buffer.writeInt(trips.at(i));
    ok = function.setTrips(m_buffer);
    if (ok)
        ok = function.prepare();
    if (ok)
        ok = function.sendRequest();
    if (!ok)
        trace.info(requestDeleteErrorMessage);
    return ok;
}

int CNavExLogdevRoute::requestRoute_ChangeRouteOptions(int routeHandle, int mode, const CHBString &name, const CNavByteList &waypoints, const CNavWritable &options)
{
    CHBTrace trace(&requestChangeRouteOptionsTrace);
    m_session = -1;
    CNavExRouteOptionsLogdevFunction &function = m_device->routeOptions();
    unsigned session = function.createSession();
    m_buffer.reset(0);
    int ok = 0;
    if (session != 0xffff) {
        function.setRouteHandle(session, routeHandle);
        function.setMode(session, mode);
        function.setName(session, name);
        int count = waypoints.size();
        m_buffer.writeCount(count);
        for (int i = 0; i < count; i++)
            m_buffer.writeByte(waypoints.at(i));
        ok = options.write(m_buffer);
        if (ok)
            ok = function.setOptions(session, m_buffer);
        if (ok) {
            m_session = session;
            function.sendAck(session);
        }
    }
    if (!ok) {
        function.removeSession(session);
        trace.info(requestChangeRouteOptionsErrorMessage);
    }
    return m_session;
}

int CNavExLogdevRoute::requestRI_GetRouteSections(int routeHandle, int count, int mode, const CNavByteList &types, const CNavSegmentId &from, int includeScope, const CNavSegmentId &scope)
{
    CHBTrace trace(&requestGetRouteSectionsTrace);
    m_session = -1;
    CNavExRouteSectionsLogdevFunction &function = m_device->routeSections();
    unsigned session = function.createSession();
    m_buffer.reset(0);
    int ok = 0;
    if (session != 0xffff) {
        function.setRouteHandle(session, routeHandle);
        function.setCount(session, count);
        function.setMode(session, mode);
        int size = types.size();
        m_buffer.writeCount(size);
        for (int i = 0; i < size; i++)
            m_buffer.writeByte(types.at(i));
        ok = from.write(m_buffer);
        m_buffer.writeByte(includeScope);
        if (ok)
            ok = scope.write(m_buffer);
        if (ok)
            ok = function.setSections(session, m_buffer);
        if (ok) {
            m_session = session;
            function.sendAck(session);
        }
    }
    if (!ok) {
        function.removeSession(session);
        trace.info(requestGetRouteSectionsErrorMessage);
    }
    return m_session;
}

bool CNavExLogdevRoute::responseRP_DeviationSegmentsGet(CNavTextList &segments)
{
    bool ok = false;
    CHBTrace trace(&responseDeviationSegmentsGetTrace);
    segments.clear();
    CNavExTripDeleteLogdevFunction &function = m_device->tripDelete();
    {
        CMostPayload payload = function.result().payload();
        CNavByteReader reader(payload);
        int count = 0;
        CHBString text;
        reader.readInt(count);
        for (int i = 0; !reader.hasError() && i < count; i++) {
            reader.readText(1024, text);
            segments.append(text);
        }
        if (!reader.hasError())
            ok = true;
    }
    if (!ok) {
        segments.clear();
        trace.info(responseDeviationSegmentsGetErrorMessage);
    }
    return ok;
}
