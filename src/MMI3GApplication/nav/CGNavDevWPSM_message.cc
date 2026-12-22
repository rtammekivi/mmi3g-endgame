/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -fno-optimize-sibling-calls -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav */
/* asmtree-syms: _ZN11CGSegmentIdC1Ev=0x081b030c _ZN11CGSegmentIdD1Ev=0x081b0388 _ZN16CGNavDevWaypointC1Ev=0x08339326 _ZN17CGNavDevSegmentIdC1Ev=0x083397bc _ZN18CGNavDevTrackpointC1Ev=0x08e310a8 _ZN18CGNavDevTrackpointD1Ev=0x08e310dc _ZN22CGNavDevTrackpointModeC1Eiiii=0x08335ba0 _ZN26CGNavDevDistanceToBaselineC1Ev=0x0833922a _ZN26CGNavDevDistanceToBaselineD1Ev=0x08339242 _ZN27CGNavDevDirectionToWaypointC1Ev=0x08339182 _ZN27CGNavDevDirectionToWaypointD1Ev=0x08339198 _ZN30CGNavDevTrailMemoryUtilizationC1Ev=0x083393e4 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringD1Ev=0x08077774 */
#include "CGNavDevCtrl.h"
#include "CGNavDevWPSM.h"

extern const char s_receivedWPTrackpointMode[] __asm__("s_098486b0");
extern const char s_receivedWPTrailStore[] __asm__("s_098486d0");
extern const char s_receivedHRITrailStoreMetaInfo[] __asm__("s_098486ec");
extern const char s_receivedHRITrailVisibility[] __asm__("s_09848710");
extern const char s_receivedHRITrailDelete[] __asm__("s_09848734");
extern const char s_receivedWPTrackpointDataClean[] __asm__("s_09848754");
extern const char s_receivedWPRecordingStart[] __asm__("s_09848778");
extern const char s_receivedWPRecordingStop[] __asm__("s_0984879c");
extern const char s_receivedWPTrackpointLatest[] __asm__("s_098487bc");
extern const char s_receivedCGNavTrailMemoryUtilization[] __asm__("s_098487dc");
extern const char s_receivedCGNavWaypoint[] __asm__("s_09848808");
extern const char s_receivedCGNavDistanceToBaseline[] __asm__("s_09848824");
extern const char s_receivedCGNavDirectionToWaypoint[] __asm__("s_0984884c");
extern const char s_receivedWPTrackpointSetOperatingMode[] __asm__("s_09848874");
extern const char s_eventNotProcessedWithFuncIDCurrentState[] __asm__("s_098488a0");
extern const CHBTraceInfo traceNavigationTopicWP __asm__("d_09d0f7b8");

void CGNavDevWPSM::processMessage(const CGNavDevMessage &message)
{
    CHBTrace trace(&traceNavigationTopicWP);
    if (message.functionId() == 0xf9f) {
        unsigned mode = controller()->device().functions()->trackpointMode()->mode().get();
        if (trace.isEnabled(64))
            trace.debug(s_receivedWPTrackpointMode, mode);
        controller()->setWP_TrailOperatingMode(mode);
        CGNavDevTrackpointMode trackpointMode(controller()->device().functions()->trackpointMode()->mode().get(), controller()->device().functions()->trackpointMode()->parameter1().get(), controller()->device().functions()->trackpointMode()->parameter2().get(), controller()->device().functions()->trackpointMode()->parameter3().get());
        controller()->setWP_TrackpointMode(trackpointMode);
        return;
    }
    if (message.functionId() == 0xfab && (state() & (1 << STATE_STORING_TRAIL))) {
        CGSegmentId id;
        controller()->device().trails().stored(id);
        CGNavDevSegmentId segmentId;
        navDevSegmentId(segmentId, id);
        if (trace.isEnabled(64))
            trace.debug(s_receivedWPTrailStore, segmentId.toString().c_str());
        controller()->responseWP_Result(0, segmentId, 0);
        setState(state() & ~(1 << STATE_STORING_TRAIL));
        return;
    }
    if (message.functionId() == 0xfac && isInState(STATE_STORING_META_INFO)) {
        CGSegmentId id;
        controller()->device().trails().metaInfoStored(id);
        CGNavDevSegmentId segmentId;
        navDevSegmentId(segmentId, id);
        if (trace.isEnabled(64))
            trace.debug(s_receivedHRITrailStoreMetaInfo, segmentId.toString().c_str());
        controller()->responseWP_Result(0, segmentId, 0);
        setState(state() & ~(1 << STATE_STORING_META_INFO));
        return;
    }
    if (message.functionId() == 0xfad && isInState(STATE_SHOWING_TRAIL)) {
        CGSegmentId id;
        controller()->device().trails().visibilityChanged(id);
        CGNavDevSegmentId segmentId;
        navDevSegmentId(segmentId, id);
        if (trace.isEnabled(64))
            trace.debug(s_receivedHRITrailVisibility, segmentId.toString().c_str());
        controller()->responseWP_Result(0, segmentId, 0);
        setState(state() & ~(1 << STATE_SHOWING_TRAIL));
        return;
    }
    if (message.functionId() == 0xfae && isInState(STATE_DELETING_TRAIL)) {
        CGSegmentId id;
        controller()->device().trails().removed(id);
        CGNavDevSegmentId segmentId;
        navDevSegmentId(segmentId, id);
        if (trace.isEnabled(64))
            trace.debug(s_receivedHRITrailDelete, segmentId.toString().c_str());
        controller()->responseWP_Result(0, segmentId, 0);
        setState(state() & ~(1 << STATE_DELETING_TRAIL));
        return;
    }
    if (message.functionId() == 0xf92 && isInState(STATE_CLEANING_DATA)) {
        int count = controller()->device().functions()->trackpointClean()->count().get();
        if (trace.isEnabled(64))
            trace.debug(s_receivedWPTrackpointDataClean, count);
        controller()->device().functions()->recording()->setMode(1);
        controller()->device().functions()->recording()->prepare();
        controller()->device().functions()->recording()->send();
        setState(state() & ~(1 << STATE_CLEANING_DATA));
        return;
    }
    if (message.functionId() == 0xfaa && isInState(STATE_STARTING_RECORDING)) {
        m_startTimestamp = controller()->device().functions()->recording()->timestamp().get();
        if (trace.isEnabled(64))
            trace.debug(s_receivedWPRecordingStart, m_startTimestamp);
        controller()->responseWP_RecordingResult(0, m_startTimestamp, 0);
        setState(state() & ~(1 << STATE_STARTING_RECORDING));
        setState(state() | (1 << STATE_RECORDING));
        return;
    }
    if (message.functionId() == 0xfaa && isInState(STATE_STOPPING_RECORDING)) {
        m_stopTimestamp = controller()->device().functions()->recording()->timestamp().get();
        if (trace.isEnabled(64))
            trace.debug(s_receivedWPRecordingStop, m_stopTimestamp);
        controller()->responseWP_RecordingResult(0, m_stopTimestamp, 0);
        setState(state() & ~(1 << STATE_STOPPING_RECORDING));
        return;
    }
    if (message.functionId() == 0xf95) {
        CGNavDevTrackpoint trackpoint;
        controller()->device().trackpoints().latest(trackpoint);
        if (trace.isEnabled(64))
            trace.debug(s_receivedWPTrackpointLatest, trackpoint.m_id);
        if (m_latestTrackpoint == 0)
            m_latestTrackpoint = trackpoint.m_id;
        if (isInState(STATE_RECORDING)) {
            controller()->device().functions()->trailMemory()->setStart(m_startTimestamp);
            controller()->device().functions()->trailMemory()->prepare();
            controller()->device().functions()->trailMemory()->send();
            setState(state() | (1 << STATE_GETTING_MEMORY_UTILIZATION));
        }
        return;
    }
    if (message.functionId() == 0xfa5 && isInState(STATE_RECORDING)) {
        CGNavDevTrailMemoryUtilization utilization;
        utilization.set(controller()->device().functions()->trailMemory()->start().get(), controller()->device().functions()->trailMemory()->end().get(), controller()->device().functions()->trailMemory()->usage().get(), controller()->device().functions()->trailMemory()->trackpoints().get(), controller()->device().functions()->trailMemory()->freeTrackpoints().get(), controller()->device().functions()->trailMemory()->maximumTrackpoints().get());
        if (trace.isEnabled(64))
            trace.debug(s_receivedCGNavTrailMemoryUtilization, utilization.toString().c_str());
        controller()->setWP_TrailMemoryUtilization(utilization);
        setState(state() & ~(1 << STATE_GETTING_MEMORY_UTILIZATION));
        return;
    }
    if (message.functionId() == 0xf91 && isInState(STATE_CREATING_WAYPOINT)) {
        CGNavDevTrackpoint trackpoint;
        CGNavDevWaypoint waypoint;
        controller()->device().trackpoints().waypoint(trackpoint);
        waypoint.set(trackpoint.m_4, trackpoint.m_8, trackpoint.m_12, trackpoint.m_id, trackpoint.m_20, trackpoint.m_24, trackpoint.m_28);
        if (trace.isEnabled(64))
            trace.debug(s_receivedCGNavWaypoint, waypoint.toString().c_str());
        controller()->responseWP_Waypoint(0, waypoint, 0);
        setState(state() & ~(1 << STATE_CREATING_WAYPOINT));
        return;
    }
    if (message.functionId() == 0xf98) {
        CGNavDevDistanceToBaseline distance;
        distance.m_distance = controller()->device().functions()->baseline()->distance().get();
        distance.m_deviation = controller()->device().functions()->baseline()->deviation().get();
        distance.m_direction = controller()->device().functions()->baseline()->direction().get();
        if (trace.isEnabled(64))
            trace.debug(s_receivedCGNavDistanceToBaseline, distance.toString().c_str());
        controller()->setWP_DistanceToBaseline(distance);
        return;
    }
    if (message.functionId() == 0xf99) {
        CGNavDevDirectionToWaypoint direction;
        direction.m_direction = controller()->device().functions()->waypointDirection()->direction().get();
        direction.m_quality = controller()->device().functions()->waypointDirection()->quality().get();
        if (trace.isEnabled(64))
            trace.debug(s_receivedCGNavDirectionToWaypoint, direction.toString().c_str());
        controller()->setWP_DirectionToWaypoint(direction);
        return;
    }
    if (message.functionId() == 0xfa4 && isInState(STATE_SETTING_OPERATING_MODE)) {
        int mode = controller()->device().functions()->trackpointOperatingMode()->mode().get();
        if (trace.isEnabled(64))
            trace.debug(s_receivedWPTrackpointSetOperatingMode, navTrackpointModeName(mode));
        setState(state() & ~(1 << STATE_SETTING_OPERATING_MODE));
        return;
    }
    trace.warning(s_eventNotProcessedWithFuncIDCurrentState, mostFunctionName(message.functionId()), message.functionId(), stateText().c_str());
}
