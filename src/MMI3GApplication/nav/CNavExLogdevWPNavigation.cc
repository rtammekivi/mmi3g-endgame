/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN12CMostPayloadC1ERKS_=0x0807d454 _ZN12CMostPayloadC1Ev=0x0807dd08 _ZN12CMostPayloadD1Ev=0x0807d524 _ZN14CNavByteReaderC1ERK12CMostPayload=0x08df0cd0 _ZN14CNavByteReaderD1Ev=0x08df0cec _ZN11CMostHandleC1Ev=0x08defd08 _ZN11CMostHandleD1Ev=0x08defd54 _ZN14CNavDataBufferC1Ei=0x08defe44 _ZN14CNavDataBufferD1Ev=0x08defea8 _ZN9CHBStringD1Ev=0x08077774 _ZN9CHBStringC1EPKc=0x08078040 _ZN18CNavSegmentIdValueC1Ev=0x081b030c _ZN18CNavSegmentIdValueD1Ev=0x081b0388 _ZN20CNavDeviationRequestC1Ev=0x08e3ddb4 _ZN20CNavDeviationRequestD1Ev=0x08e3ddd0 _ZN17CNavDeviationListC1Ev=0x08e3ecec _ZN17CNavDeviationListD1Ev=0x08e3ed6c hbEmptyString=0x09a31390 _ZN30CNavExLogdevWPNavigationClientC1Ev=0x08e27ff0 _ZTV24CNavExLogdevWPNavigation=0x098650c8 _ZN24CNavExLogdevWPNavigationC1Ei=0x08e28040 */
#include "CNavExLogdevWPNavigation.h"

extern const CHBTraceInfo requestTrackpointDataGetTrace __asm__("d_09d10b24");
extern const char requestTrackpointDataGetErrorMessage[] __asm__("s_09865124");
extern const CHBTraceInfo requestAddTrackTrace __asm__("d_09d10b00");
extern const char requestAddTrackErrorMessage[] __asm__("s_098651ec");
extern const CHBTraceInfo responseTrackpointDataGetTrace __asm__("d_09d10ae8");
extern const char responseTrackpointDataGetErrorMessage[] __asm__("s_09865258");
extern const CHBTraceInfo responseWaypointInfoTrace __asm__("d_09d10aac");
extern const char responseWaypointInfoErrorMessage[] __asm__("s_09865404");
extern const CHBTraceInfo requestTrackpointDataCleanTrace __asm__("d_09d10b0c");
extern const char requestTrackpointDataCleanErrorMessage[] __asm__("s_098651ac");
extern const CHBTraceInfo requestTrackpointNavigationDataGetTrace __asm__("d_09d10b18");
extern const char requestTrackpointNavigationDataGetErrorMessage[] __asm__("s_09865164");
extern const CHBTraceInfo requestAddWaypointTrace __asm__("d_09d10af4");
extern const char requestAddWaypointErrorMessage[] __asm__("s_09865220");
extern const CHBTraceInfo responseTrackpointNavigationDataGetTrace __asm__("d_09d10ad0");
extern const char responseTrackpointNavigationDataGetErrorMessage[] __asm__("s_09865330");
extern const CHBTraceInfo responseTrackpointGuidanceDataGetTrace __asm__("d_09d10ac4");
extern const char responseTrackpointGuidanceDataGetErrorMessage[] __asm__("s_09865378");

extern const char emptyWaypointName[] __asm__("s_09865400");

CNavExLogdevWPNavigation::CNavExLogdevWPNavigation(int instance)
    : m_instance(instance), m_device(CNavExLogicalDevice::create(instance, &m_client, 0)), m_buffer(2048), m_session(-1)
{
}

void CNavExLogdevWPNavigation::requestWP_TrackpointDataGet(int start, int count, int fields, const CNavWritable &filter)
{
    CHBTrace trace(&requestTrackpointDataGetTrace);
    CNavExTrackpointDataLogdevFunction &function = m_device->trackpointData();
    CNavDataBuffer &buffer = m_buffer;
    buffer.reset(0);
    int ok = filter.write(buffer);
    if (ok) {
        function.setStart(start);
        function.setCount(count);
        function.setFields(fields);
        ok = function.setFilter(buffer);
    }
    if (ok && function.prepare())
        function.sendRequest();
    else
        trace.info(requestTrackpointDataGetErrorMessage);
}

void CNavExLogdevWPNavigation::requestWP_AddTrack(int position, int count, const CNavWaypointList &track)
{
    CHBTrace trace(&requestAddTrackTrace);
    CNavExAddTrackLogdevFunction &function = m_device->addTrack();
    CNavDataBuffer &buffer = m_buffer;
    buffer.reset(0);
    int ok = track.write(buffer);
    if (ok) {
        function.setPosition(position);
        function.setCount(count);
        ok = function.setTrack(buffer);
    }
    if (ok && function.prepare())
        function.sendRequest();
    else
        trace.info(requestAddTrackErrorMessage);
}

int CNavExLogdevWPNavigation::responseWP_TrackpointDataGet(int &state, CNavWaypointList &list)
{
    int ok = 0;
    CHBTrace trace(&responseTrackpointDataGetTrace);
    state = 0;
    list.clear();
    CNavExTrackpointDataLogdevFunction &function = m_device->trackpointData();
    state = function.resultState().value();
    {
        CMostPayload payload = function.resultList().payload();
        ok = list.read(payload);
    }
    if (!ok)
        trace.info(responseTrackpointDataGetErrorMessage);
    return ok;
}

int CNavExLogdevWPNavigation::responseWP_WaypointInfo(CHBString &name, CNavWaypointDescription &description)
{
    int ok = 0;
    CHBTrace trace(&responseWaypointInfoTrace);
    CHBString emptyName(emptyWaypointName);
    name = emptyName;
    description.clear();
    CNavExWaypointInfoLogdevFunction &function = m_device->waypointInfo();
    name = function.name().text();
    {
        CMostPayload payload = function.description().payload();
        ok = description.parse(payload);
    }
    if (!ok)
        trace.info(responseWaypointInfoErrorMessage);
    return ok;
}

void CNavExLogdevWPNavigation::requestWP_TrackpointDataClean(int start, int count, int fields, const CNavWritable &filter)
{
    CHBTrace trace(&requestTrackpointDataCleanTrace);
    CNavExTrackpointDataCleanLogdevFunction &function = m_device->trackpointDataClean();
    CNavDataBuffer &buffer = m_buffer;
    buffer.reset(0);
    int ok = filter.write(buffer);
    if (ok) {
        function.setStart(start);
        function.setCount(count);
        function.setFields(fields);
        ok = function.setFilter(buffer);
    }
    if (ok && function.prepare())
        function.sendRequest();
    else
        trace.info(requestTrackpointDataCleanErrorMessage);
}

void CNavExLogdevWPNavigation::requestWP_TrackpointNavigationDataGet(int start, int count, int fields, int sorting, const CNavWritable &filter)
{
    CHBTrace trace(&requestTrackpointNavigationDataGetTrace);
    CNavExTrackpointNavigationDataLogdevFunction &function = m_device->trackpointNavigationData();
    CNavDataBuffer &buffer = m_buffer;
    buffer.reset(0);
    int ok = filter.write(buffer);
    if (ok) {
        function.setStart(start);
        function.setCount(count);
        function.setFields(fields);
        function.setSorting(sorting);
        ok = function.setFilter(buffer);
    }
    if (ok && function.prepare())
        function.sendRequest();
    else
        trace.info(requestTrackpointNavigationDataGetErrorMessage);
}

void CNavExLogdevWPNavigation::requestWP_AddWaypoint(int position, const CNavWritable &waypoint)
{
    CHBTrace trace(&requestAddWaypointTrace);
    CNavExAddWaypointLogdevFunction &function = m_device->addWaypoint();
    CNavDataBuffer &buffer = m_buffer;
    buffer.reset(0);
    int ok = waypoint.write(buffer);
    if (ok) {
        function.setPosition(position);
        ok = function.setWaypoint(buffer);
    }
    if (ok && function.prepare())
        function.sendRequest();
    else
        trace.info(requestAddWaypointErrorMessage);
}

int CNavExLogdevWPNavigation::responseWP_TrackpointNavigationDataGet(int &state, CNavWaypointList &list)
{
    int ok = 0;
    CHBTrace trace(&responseTrackpointNavigationDataGetTrace);
    state = 0;
    list.clear();
    CNavExTrackpointNavigationDataLogdevFunction &function = m_device->trackpointNavigationData();
    state = function.resultState().value();
    {
        CMostPayload payload = function.resultList().payload();
        ok = list.read(payload);
    }
    if (!ok)
        trace.info(responseTrackpointNavigationDataGetErrorMessage);
    return ok;
}

int CNavExLogdevWPNavigation::responseWP_TrackpointGuidanceDataGet(int &state, CNavWaypointList &list)
{
    int ok = 0;
    CHBTrace trace(&responseTrackpointGuidanceDataGetTrace);
    state = 0;
    list.clear();
    CNavExTrackpointGuidanceDataLogdevFunction &function = m_device->trackpointGuidanceData();
    state = function.resultState().value();
    {
        CMostPayload payload = function.resultList().payload();
        ok = list.read(payload);
    }
    if (!ok)
        trace.info(responseTrackpointGuidanceDataGetErrorMessage);
    return ok;
}
