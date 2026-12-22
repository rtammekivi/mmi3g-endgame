/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN12CMostPayloadC1ERKS_=0x0807d454 _ZN12CMostPayloadC1Ev=0x0807dd08 _ZN12CMostPayloadD1Ev=0x0807d524 _ZN14CNavByteReaderC1ERK12CMostPayload=0x08df0cd0 _ZN14CNavByteReaderD1Ev=0x08df0cec _ZN11CMostHandleC1Ev=0x08defd08 _ZN11CMostHandleD1Ev=0x08defd54 _ZN14CNavDataBufferC1Ei=0x08defe44 _ZN14CNavDataBufferD1Ev=0x08defea8 _ZN9CHBStringD1Ev=0x08077774 _ZN9CHBStringC1EPKc=0x08078040 _ZN18CNavSegmentIdValueC1Ev=0x081b030c _ZN18CNavSegmentIdValueD1Ev=0x081b0388 _ZN20CNavDeviationRequestC1Ev=0x08e3ddb4 _ZN20CNavDeviationRequestD1Ev=0x08e3ddd0 _ZN17CNavDeviationListC1Ev=0x08e3ecec _ZN17CNavDeviationListD1Ev=0x08e3ed6c hbEmptyString=0x09a31390 _ZN30CNavExDeviceWPNavigationClientC1Ev=0x08e2063c _ZTV24CNavExDeviceWPNavigation=0x09861ee0 _ZN24CNavExDeviceWPNavigationC1Ei=0x08e2068c */
#include "CNavExDeviceWPNavigation.h"

extern const CHBTraceInfo requestTrackpointDataGetTrace __asm__("d_09d1076c");
extern const char requestTrackpointDataGetAckMessage[] __asm__("s_09861f40");
extern const char requestTrackpointDataGetErrorMessage[] __asm__("s_09861f9c");
extern const CHBTraceInfo requestTrackpointNavigationDataGetTrace __asm__("d_09d10760");
extern const char requestTrackpointNavigationDataGetAckMessage[] __asm__("s_09861fdc");
extern const char requestTrackpointNavigationDataGetErrorMessage[] __asm__("s_09862040");
extern const CHBTraceInfo requestAddTrackTrace __asm__("d_09d10748");
extern const char requestAddTrackAckMessage[] __asm__("s_09862124");
extern const char requestAddTrackErrorMessage[] __asm__("s_09862178");
extern const CHBTraceInfo requestAddWaypointTrace __asm__("d_09d1073c");
extern const char requestAddWaypointAckMessage[] __asm__("s_098621ac");
extern const char requestAddWaypointErrorMessage[] __asm__("s_09862200");
extern const CHBTraceInfo responseTrackpointDataGetTrace __asm__("d_09d10730");
extern const char responseTrackpointDataGetErrorMessage[] __asm__("s_09862238");
extern const CHBTraceInfo responseTrackpointLatestTrace __asm__("d_09d10700");
extern const char responseTrackpointLatestErrorMessage[] __asm__("s_09862344");
extern const CHBTraceInfo responseWaypointInfoTrace __asm__("d_09d106f4");
extern const char responseWaypointInfoErrorMessage[] __asm__("s_09862384");
extern const CHBTraceInfo requestTrackpointDataCleanTrace __asm__("d_09d10754");
extern const char requestTrackpointDataCleanAckMessage[] __asm__("s_09862088");
extern const char requestTrackpointDataCleanErrorMessage[] __asm__("s_098620e4");
extern const CHBTraceInfo responseTrackpointNavigationDataGetTrace __asm__("d_09d10718");
extern const char responseTrackpointNavigationDataGetErrorMessage[] __asm__("s_098622b4");
extern const CHBTraceInfo responseTrackpointGuidanceDataGetTrace __asm__("d_09d1070c");
extern const char responseTrackpointGuidanceDataGetErrorMessage[] __asm__("s_098622fc");
extern const CHBTraceInfo responseNextWaypointInfoTrace __asm__("d_09d106e8");

CNavExDeviceWPNavigation::CNavExDeviceWPNavigation(int instance)
    : m_instance(instance), m_device(CNavExRemoteDevice::create(instance, &m_client, 0)), m_buffer(2048)
{
    registerClients();
}

int CNavExDeviceWPNavigation::requestWP_TrackpointDataGet(const CMostHandle &handle, int &start, int &count, int &sorting, CNavWaypointFilter &filter)
{
    int ok = 0;
    CHBTrace trace(&requestTrackpointDataGetTrace);
    CNavExWaypointListFunction &function = m_device->waypointList();
    if (handle.session() != 0xffff) {
        trace.info(requestTrackpointDataGetAckMessage);
    } else {
        start = function.start();
        count = function.count();
        sorting = function.sorting();
        CMostPayload payload(function.filter());
        ok = filter.parse(payload);
    }
    if (!ok)
        trace.info(requestTrackpointDataGetErrorMessage);
    return ok;
}

int CNavExDeviceWPNavigation::requestWP_TrackpointNavigationDataGet(const CMostHandle &handle, int &start, int &count, unsigned short &fields, int &sorting, CNavWaypointFilter &filter)
{
    int ok = 0;
    CHBTrace trace(&requestTrackpointNavigationDataGetTrace);
    CNavExWaypointNavigationFunction &function = m_device->waypointNavigation();
    if (handle.session() != 0xffff) {
        trace.info(requestTrackpointNavigationDataGetAckMessage);
    } else {
        start = function.start();
        count = function.count();
        fields = function.fields();
        sorting = function.sorting();
        CMostPayload payload(function.filter());
        ok = filter.parse(payload);
    }
    if (!ok)
        trace.info(requestTrackpointNavigationDataGetErrorMessage);
    return ok;
}

int CNavExDeviceWPNavigation::requestWP_AddTrack(const CMostHandle &handle, unsigned short &position, unsigned short &count, CNavWaypointList &track)
{
    int ok = 0;
    CHBTrace trace(&requestAddTrackTrace);
    CNavExWaypointImportFunction &function = m_device->waypointImport();
    if (handle.session() != 0xffff) {
        trace.info(requestAddTrackAckMessage);
    } else {
        position = function.position();
        count = function.count();
        CMostPayload payload(function.track());
        ok = track.read(payload);
    }
    if (!ok)
        trace.info(requestAddTrackErrorMessage);
    return ok;
}

int CNavExDeviceWPNavigation::requestWP_AddWaypoint(const CMostHandle &handle, unsigned short &position, CNavLocationCriteria &location)
{
    int ok = 0;
    CHBTrace trace(&requestAddWaypointTrace);
    CNavExWaypointExportFunction &function = m_device->waypointExport();
    if (handle.session() != 0xffff) {
        trace.info(requestAddWaypointAckMessage);
    } else {
        position = function.position();
        CMostPayload payload(function.location());
        ok = location.parse(payload);
    }
    if (!ok)
        trace.info(requestAddWaypointErrorMessage);
    return ok;
}

void CNavExDeviceWPNavigation::responseWP_TrackpointDataGet(const CMostHandle &handle, unsigned char state, const CNavWaypointList &list)
{
    CHBTrace trace(&responseTrackpointDataGetTrace);
    CNavDataBuffer &buffer = m_buffer;
    buffer.reset(0);
    CNavExWaypointListFunction &function = m_device->waypointList();
    function.setState(state);
    if (list.write(buffer) && function.setWaypoints(buffer)) {
        function.setTarget(handle.target());
        function.send();
    } else {
        trace.info(responseTrackpointDataGetErrorMessage);
    }
}

void CNavExDeviceWPNavigation::responseWP_TrackpointLatest(const CMostHandle &handle, const CNavWritable &destination)
{
    CHBTrace trace(&responseTrackpointLatestTrace);
    CNavDataBuffer &buffer = m_buffer;
    buffer.reset(0);
    CNavExWaypointDestinationFunction &function = m_device->waypointDestination();
    if (destination.write(buffer) && function.setDestination(buffer)) {
        if (handle.hasTarget())
            function.setTarget(handle.target());
        function.send();
    } else {
        trace.info(responseTrackpointLatestErrorMessage);
    }
}

void CNavExDeviceWPNavigation::responseWP_WaypointInfo(const CMostHandle &handle, const CHBString &name, const CNavWritable &description)
{
    CHBTrace trace(&responseWaypointInfoTrace);
    CNavDataBuffer &buffer = m_buffer;
    buffer.reset(0);
    CNavExWaypointInfoFunction &function = m_device->waypointInfo();
    if (description.write(buffer) && function.setName(name) && function.setDescription(buffer)) {
        if (handle.hasTarget())
            function.setTarget(handle.target());
        function.send();
    } else {
        trace.info(responseWaypointInfoErrorMessage);
    }
}

int CNavExDeviceWPNavigation::requestWP_TrackpointDataClean(const CMostHandle &handle, int &start, int &count, int &sorting, CNavWaypointFilter &filter)
{
    int ok = 0;
    CHBTrace trace(&requestTrackpointDataCleanTrace);
    CNavExWaypointSearchFunction &function = m_device->waypointSearch();
    if (handle.session() != 0xffff) {
        trace.info(requestTrackpointDataCleanAckMessage);
    } else {
        start = function.start();
        count = function.count();
        sorting = function.sorting();
        CMostPayload payload(function.filter());
        ok = filter.parse(payload);
    }
    if (!ok)
        trace.info(requestTrackpointDataCleanErrorMessage);
    return ok;
}

void CNavExDeviceWPNavigation::responseWP_TrackpointNavigationDataGet(const CMostHandle &handle, unsigned char state, const CNavWaypointList &list)
{
    CHBTrace trace(&responseTrackpointNavigationDataGetTrace);
    CNavDataBuffer &buffer = m_buffer;
    buffer.reset(0);
    CNavExWaypointNavigationFunction &function = m_device->waypointNavigation();
    function.setState(state);
    if (list.write(buffer) && function.setWaypoints(buffer)) {
        function.setTarget(handle.target());
        function.send();
    } else {
        trace.info(responseTrackpointNavigationDataGetErrorMessage);
    }
}

void CNavExDeviceWPNavigation::responseWP_TrackpointGuidanceDataGet(const CMostHandle &handle, unsigned char state, const CNavWaypointList &list)
{
    CHBTrace trace(&responseTrackpointGuidanceDataGetTrace);
    CNavDataBuffer &buffer = m_buffer;
    buffer.reset(0);
    CNavExWaypointGuidanceDataFunction &function = m_device->waypointGuidanceData();
    function.setState(state);
    if (list.write(buffer) && function.setWaypoints(buffer)) {
        function.setTarget(handle.target());
        function.send();
    } else {
        trace.info(responseTrackpointGuidanceDataGetErrorMessage);
    }
}

void CNavExDeviceWPNavigation::responseWP_NextWaypointInfo(const CMostHandle &handle, const CHBString &name, const CNavWritable &description)
{
    CHBTrace trace(&responseNextWaypointInfoTrace);
    CNavDataBuffer &buffer = m_buffer;
    buffer.reset(0);
    CNavExNextWaypointInfoFunction &function = m_device->nextWaypointInfo();
    if (description.write(buffer) && function.setName(name) && function.setDescription(buffer)) {
        if (handle.hasTarget())
            function.setTarget(handle.target());
        function.send();
    } else {
        trace.info(responseWaypointInfoErrorMessage);
    }
}
