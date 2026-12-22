/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -fno-optimize-sibling-calls -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav */
/* asmtree-syms: _ZN15CHBMemoryStreamC1ERKS_=0x0807d454 _ZN15CHBMemoryStreamD1Ev=0x0807d524 _ZN16CGNavDevWaypointC1Ev=0x08339326 _ZN17CGNavDevSegmentIdC1Ev=0x083397bc _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringD1Ev=0x08077774 */
#include "CGNavDevCtrl.h"

extern const char s_requestWPStartRecordingRecMode[] __asm__("s_09843488");
extern const char s_requestWPStopRecording[] __asm__("s_09843470");
extern const char s_requestWPStoreTrailIdMinTimeMaxTimeMaxNumber[] __asm__("s_0984342c");
extern const char s_requestWPSetTrailMetaInfoIdMetaInfo[] __asm__("s_098433fc");
extern const char s_requestWPRemoveTrailId[] __asm__("s_098433dc");
extern const char s_requestWPRemoveAllTrails[] __asm__("s_098433c0");
extern const char s_requestWPTrailVisibilitySegIDVisMode[] __asm__("s_09843390");
extern const char s_requestWPCreateWaypoint[] __asm__("s_09843374");
extern const char s_requestWPTrackpointSetOperatingModeModePara1Para2[] __asm__("s_098432a8");
extern const char s_warningIgnoredRequestWPTrackpointSetOperatingMode[] __asm__("s_098432ec");
extern const CHBTraceInfo traceInterfaceSGNavWPIn __asm__("d_09d0f644");

void CGNavDevCtrl::requestWP_StartRecording(const int &mode)
{
    CHBTrace trace(&traceInterfaceSGNavWPIn);
    if (trace.isEnabled(64))
        trace.debug(s_requestWPStartRecordingRecMode, navRecordingModeName(mode));
    if (isReady() && m_waypoints)
        m_waypoints->startRecording(mode);
    else
        responseWP_RecordingResult(1, 0, 0);
}

void CGNavDevCtrl::requestWP_StopRecording()
{
    CHBTrace trace(&traceInterfaceSGNavWPIn);
    if (trace.isEnabled(64))
        trace.debug(s_requestWPStopRecording);
    if (isReady() && m_waypoints)
        m_waypoints->stopRecording();
    else
        responseWP_RecordingResult(1, 0, 0);
}

void CGNavDevCtrl::requestWP_StoreTrail(const CGNavDevSegmentId &segmentId, const int &minimumTime, const int &maximumTime, const unsigned short &maximumNumber)
{
    CHBTrace trace(&traceInterfaceSGNavWPIn);
    if (trace.isEnabled(64))
        trace.debug(s_requestWPStoreTrailIdMinTimeMaxTimeMaxNumber, segmentId.toString().c_str(), minimumTime, maximumTime, maximumNumber);
    if (isReady() && m_waypoints)
        m_waypoints->storeTrail(segmentId, minimumTime, maximumTime, maximumNumber);
    else
        responseWP_Result(1, segmentId, 0);
}

void CGNavDevCtrl::requestWP_SetTrailMetaInfo(const CGNavDevSegmentId &segmentId, const CHBMemoryStream &metaInfo)
{
    CHBTrace trace(&traceInterfaceSGNavWPIn);
    CHBMemoryStream stream(metaInfo);
    CHBString text;
    stream >> text;
    if (trace.isEnabled(64))
        trace.debug(s_requestWPSetTrailMetaInfoIdMetaInfo, segmentId.toString().c_str(), text.c_str());
    if (isReady() && m_waypoints)
        m_waypoints->setTrailMetaInfo(segmentId, metaInfo);
    else
        responseWP_Result(1, segmentId, 0);
}

void CGNavDevCtrl::requestWP_RemoveTrail(const CGNavDevSegmentId &segmentId)
{
    CHBTrace trace(&traceInterfaceSGNavWPIn);
    if (trace.isEnabled(64))
        trace.debug(s_requestWPRemoveTrailId, segmentId.toString().c_str());
    if (isReady() && m_waypoints)
        m_waypoints->removeTrail(segmentId);
    else
        responseWP_Result(1, segmentId, 0);
}

void CGNavDevCtrl::requestWP_RemoveAllTrails()
{
    CHBTrace trace(&traceInterfaceSGNavWPIn);
    if (trace.isEnabled(64))
        trace.debug(s_requestWPRemoveAllTrails);
    if (isReady() && m_waypoints)
        m_waypoints->removeAllTrails();
    else
        responseWP_Result(1, CGNavDevSegmentId(), 0);
}

void CGNavDevCtrl::requestWP_TrailVisibility(const CGNavDevSegmentId &segmentId, const int &visibility)
{
    CHBTrace trace(&traceInterfaceSGNavWPIn);
    if (trace.isEnabled(64))
        trace.debug(s_requestWPTrailVisibilitySegIDVisMode, segmentId.toString().c_str(), navTrailVisibilityName(visibility));
    if (isReady() && m_waypoints)
        m_waypoints->setTrailVisibility(segmentId, visibility);
    else
        responseWP_Result(1, CGNavDevSegmentId(), 0);
}

void CGNavDevCtrl::requestWP_CreateWaypoint()
{
    CHBTrace trace(&traceInterfaceSGNavWPIn);
    if (trace.isEnabled(64))
        trace.debug(s_requestWPCreateWaypoint);
    if (isReady() && m_waypoints)
        m_waypoints->createWaypoint();
    else
        responseWP_Waypoint(1, CGNavDevWaypoint(), 0);
}

void CGNavDevCtrl::requestWP_TrackpointSetOperatingMode(const int &mode, const int &parameter1, const int &parameter2)
{
    CHBTrace trace(&traceInterfaceSGNavWPIn);
    if (trace.isEnabled(64))
        trace.debug(s_requestWPTrackpointSetOperatingModeModePara1Para2, navTrackpointModeName(mode), parameter1, parameter2);
    if (isReady() && m_waypoints)
        m_waypoints->setTrackpointMode(mode, parameter1, parameter2);
    else
        trace.warning(s_warningIgnoredRequestWPTrackpointSetOperatingMode);
}
