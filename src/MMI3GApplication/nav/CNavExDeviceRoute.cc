/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN12CMostPayloadC1ERKS_=0x0807d454 _ZN12CMostPayloadC1Ev=0x0807dd08 _ZN12CMostPayloadD1Ev=0x0807d524 _ZN14CNavByteReaderC1ERK12CMostPayload=0x08df0cd0 _ZN14CNavByteReaderD1Ev=0x08df0cec _ZN11CMostHandleC1Ev=0x08defd08 _ZN11CMostHandleD1Ev=0x08defd54 _ZN14CNavDataBufferC1Ei=0x08defe44 _ZN14CNavDataBufferD1Ev=0x08defea8 _ZN9CHBStringD1Ev=0x08077774 _ZN9CHBStringC1EPKc=0x08078040 _ZN18CNavSegmentIdValueC1Ev=0x081b030c _ZN18CNavSegmentIdValueD1Ev=0x081b0388 _ZN20CNavDeviationRequestC1Ev=0x08e3ddb4 _ZN20CNavDeviationRequestD1Ev=0x08e3ddd0 _ZN17CNavDeviationListC1Ev=0x08e3ecec _ZN17CNavDeviationListD1Ev=0x08e3ed6c hbEmptyString=0x09a31390 _ZN23CNavExDeviceRouteClientC1Ev=0x08e23a24 _ZTV17CNavExDeviceRoute=0x098639ac _ZN17CNavExDeviceRouteC1Ei=0x08e23a74 */
#include "CNavExDeviceRoute.h"

extern const CHBTraceInfo requestGetRouteSectionsTrace __asm__("d_09d1094c");
extern const char requestGetRouteSectionsMessage0[] __asm__("s_09863c9c");
extern const char requestGetRouteSectionsMessage1[] __asm__("s_09863ce4");
extern const char requestGetRouteSectionsMessage2[] __asm__("s_09863d14");
extern const CHBTraceInfo requestChangeRouteOptionsTrace __asm__("d_09d10934");
extern const char requestChangeRouteOptionsErrorMessage[] __asm__("s_09863c60");
extern const CHBTraceInfo requestDeviationSegmentsGetTrace __asm__("d_09d10928");
extern const char requestDeviationSegmentsGetErrorMessage[] __asm__("s_09863a4c");
extern const CHBTraceInfo requestDeviationCalculateTrace __asm__("d_09d1091c");
extern const char requestDeviationCalculateErrorMessage[] __asm__("s_09863a88");
extern const CHBTraceInfo requestVisibilityTrace __asm__("d_09d10910");
extern const char requestVisibilityAckMessage[] __asm__("s_09863ac0");
extern const char requestVisibilityErrorMessage[] __asm__("s_09863b10");
extern const CHBTraceInfo responseGetTripDefinitionTrace __asm__("d_09d10904");
extern const char responseGetTripDefinitionErrorMessage[] __asm__("s_09863b40");
extern const CHBTraceInfo responseGetRouteSectionsTrace __asm__("d_09d108f8");
extern const char responseGetRouteSectionsErrorMessage[] __asm__("s_09863b7c");
extern const CHBTraceInfo responseRouteSectionChangedTrace __asm__("d_09d108ec");
extern const char responseRouteSectionChangedErrorMessage[] __asm__("s_09863bb4");
extern const CHBTraceInfo responseDeviationSegmentsGetTrace __asm__("d_09d108e0");
extern const char responseDeviationSegmentsGetErrorMessage[] __asm__("s_09863bf0");

CNavExDeviceRoute::CNavExDeviceRoute(int instance)
    : m_instance(instance), m_device(CNavExRemoteDevice::create(instance, &m_client, 0)), m_buffer(2048)
{
    m_device->routeSections().setBuffered(1);
    m_device->routeCapabilities().setBuffered(1);
    m_device->routeSectionChanged().setBuffered(1);
    registerClients();
}

int CNavExDeviceRoute::requestRI_GetRouteSections(const CMostHandle &handle, int &routeHandle, int &count, int &mode, CNavByteList &types, CNavSegmentId &from, int &includeScope, CNavSegmentId &scope)
{
    int ok = 0;
    CHBTrace trace(&requestGetRouteSectionsTrace);
    CNavExRouteSectionsFunction &function = m_device->routeSections();
    if (handle.session() != 0xffff) {
        long long key = handle.key();
        routeHandle = function.routeHandle(key);
        count = function.count(key);
        mode = function.mode(key);
        types.resize(0, 0);
        from.assign(0);
        includeScope = 0;
        CMostPayload payload(function.sections(key));
        CNavByteReader reader(payload);
        unsigned size = 0;
        reader.readUnsigned(size);
        if (size > 1024)
            trace.info(requestGetRouteSectionsMessage0, size);
        int length = size;
        for (int i = 0; i < length; i++) {
            unsigned char type = 0;
            reader.readByte(type);
            types.append(type);
        }
        ok = from.parse(payload);
        if (ok) {
            unsigned char scoped = 0;
            reader.readByte(scoped);
            includeScope = scoped;
            ok = scope.parse(payload);
            if (!ok)
                trace.info(requestGetRouteSectionsMessage1);
        }
    }
    if (!ok)
        trace.info(requestGetRouteSectionsMessage2);
    return ok;
}

int CNavExDeviceRoute::requestRoute_ChangeRouteOptions(const CMostHandle &handle, unsigned short &routeHandle, unsigned char &mode, CHBString &name, CNavByteList &waypoints, CNavRouteOptions &options)
{
    CHBTrace trace(&requestChangeRouteOptionsTrace);
    int ok;
    CNavExRouteOptionsFunction &function = m_device->routeOptions();
    if (handle.isAcknowledged()) {
        long long key = handle.key();
        routeHandle = function.routeHandle(key);
        mode = function.mode(key);
        name = function.name(key);
        ok = readRouteOptions(CMostPayload(function.options(key)), waypoints, options);
    } else {
        routeHandle = function.routeHandle();
        mode = function.mode();
        name = function.name();
        ok = readRouteOptions(CMostPayload(function.options()), waypoints, options);
    }
    if (!ok) {
        trace.info(requestChangeRouteOptionsErrorMessage);
        routeHandle = 0;
        mode = 0;
        name = CHBString();
        waypoints.resize(0, 0);
        options.clear();
    }
    return ok;
}

int CNavExDeviceRoute::readRouteOptions(const CMostPayload &payload, CNavByteList &waypoints, CNavRouteOptions &options)
{
    CNavByteReader reader(payload);
    int count = 0;
    reader.readInt(count);
    if (count < 255) {
        for (int i = 0; i < count; i++) {
            unsigned char waypoint = 0;
            reader.readByte(waypoint);
            waypoints.append(waypoint);
        }
    }
    return options.parse(payload);
}

int CNavExDeviceRoute::requestRP_DeviationSegmentsGet(int &routeHandle, int &start, int &count, int &mode, CNavLocationCriteria &location)
{
    CHBTrace trace(&requestDeviationSegmentsGetTrace);
    int ok = 0;
    m_buffer.reset(0);
    CNavExDeviationSegmentsFunction &function = m_device->deviationSegments();
    routeHandle = function.routeHandle();
    {
        CMostPayload payload(function.segments());
        CNavByteReader reader(payload);
        reader.readLong(start);
        reader.readLong(count);
        unsigned short value = 0;
        reader.readShort(value);
        mode = value;
        ok = location.parse(payload);
    }
    if (!ok)
        trace.info(requestDeviationSegmentsGetErrorMessage);
    return ok;
}

int CNavExDeviceRoute::requestRP_DeviationCalculate(const CMostHandle &handle, int &routeHandle, int &count, CNavDeviation &deviation)
{
    CHBTrace trace(&requestDeviationCalculateTrace);
    int ok = 0;
    deviation.clear();
    m_buffer.reset(0);
    CNavExDeviationCalculateFunction &function = m_device->deviationCalculate();
    int route = function.routeHandle();
    if (route) {
        CMostPayload payload(function.deviation());
        ok = deviation.parse(payload);
    }
    count = deviation.count();
    if (!ok) {
        int code = 8;
        if (!m_buffer.isOk() || count <= 0)
            code = 9;
        route = 0;
        function.setErrorCode(code);
        function.setErrorPosition(0);
        function.setTarget(handle.target());
        function.send();
        deviation.clear();
        trace.info(requestDeviationCalculateErrorMessage);
    }
    count = deviation.count();
    routeHandle = route;
    return ok;
}

int CNavExDeviceRoute::requestGDT_Visibility(const CMostHandle &handle, CNavSegmentId &segment, int &visible)
{
    int ok = 0;
    CHBTrace trace(&requestVisibilityTrace);
    CNavExTripVisibilityFunction &function = m_device->tripVisibility();
    if (handle.session() != 0xffff) {
        trace.info(requestVisibilityAckMessage);
    } else {
        visible = function.visible();
        CMostPayload payload(function.segment());
        ok = segment.parse(payload);
    }
    if (!ok)
        trace.info(requestVisibilityErrorMessage);
    return ok;
}

void CNavExDeviceRoute::responseRoute_GetTripDefinition(const CMostHandle &handle, int routeHandle, const CNavWritable &trip, int mode, const CNavWritable &destination)
{
    CHBTrace trace(&responseGetTripDefinitionTrace);
    CNavDataBuffer &buffer = m_buffer;
    buffer.reset(0);
    CNavExTripDefinitionFunction &function = m_device->tripDefinition();
    buffer.writeShort(routeHandle);
    int ok = trip.write(buffer);
    if (ok) {
        buffer.writeMode(mode);
        ok = destination.write(buffer);
    }
    if (ok && function.setTrip(buffer)) {
        function.setTarget(handle.target());
        function.send();
    } else {
        trace.info(responseGetTripDefinitionErrorMessage);
    }
}

void CNavExDeviceRoute::responseRI_GetRouteSections(const CMostHandle &handle, int routeHandle, int state, const CNavWritable &sections)
{
    CHBTrace trace(&responseGetRouteSectionsTrace);
    CNavDataBuffer &buffer = m_buffer;
    buffer.reset(0);
    CNavExRouteSectionsFunction &function = m_device->routeSections();
    int ok = sections.write(buffer);
    if (ok) {
        if (handle.isAcknowledged()) {
            long long key = handle.key();
            function.setRouteHandle(key, routeHandle);
            function.setState(key, state);
            ok = function.setSections(key, buffer);
            if (ok)
                function.endSession(key);
        } else {
            function.setRouteHandle(routeHandle);
            function.setState(state);
            ok = function.setSections(buffer);
            if (ok) {
                function.setTarget(handle.target());
                function.send();
            }
        }
    }
    if (!ok)
        trace.info(responseGetRouteSectionsErrorMessage);
}

void CNavExDeviceRoute::responseRI_RouteSectionChanged(const CMostHandle &handle, int routeHandle, const CNavSegmentId &section, int change)
{
    CHBTrace trace(&responseRouteSectionChangedTrace);
    CNavDataBuffer &buffer = m_buffer;
    buffer.reset(0);
    CNavExRouteSectionChangedFunction &function = m_device->routeSectionChanged();
    int ok = section.write(buffer);
    if (ok) {
        function.setRouteHandle(routeHandle);
        function.setSection(buffer);
        ok = function.setChange(change);
    }
    if (ok) {
        if (handle.hasTarget())
            function.setTarget(handle.target());
        function.send();
    } else {
        trace.info(responseRouteSectionChangedErrorMessage);
    }
}

void CNavExDeviceRoute::responseRP_DeviationSegmentsGet(const CMostHandle &handle, int routeHandle, int start, const CNavDeviationSegments &segments)
{
    CHBTrace trace(&responseDeviationSegmentsGetTrace);
    CNavDataBuffer &buffer = m_buffer;
    buffer.reset(0);
    CNavExDeviationSegmentsFunction &function = m_device->deviationSegments();
    int ok = 0;
    if (segments.length() < 4096) {
        function.setRouteHandle(routeHandle);
        buffer.writeInt(start);
        ok = segments.write(buffer);
        if (ok) {
            ok = function.setSegments(buffer);
            if (ok) {
                function.setTarget(handle.target());
                function.send();
            }
        }
    }
    if (!ok)
        trace.info(responseDeviationSegmentsGetErrorMessage);
}
