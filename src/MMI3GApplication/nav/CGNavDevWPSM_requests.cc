/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -fno-optimize-sibling-calls -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav */
/* asmtree-syms: _ZN11CGSegmentIdC1Ev=0x081b030c _ZN11CGSegmentIdD1Ev=0x081b0388 _ZN15CHBMemoryStreamC1ERKS_=0x0807d454 _ZN15CHBMemoryStreamD1Ev=0x0807d524 _ZN17CGNavDevTrailNameC1Ev=0x08e3ecec _ZN17CGNavDevTrailNameD1Ev=0x08e3ed6c _ZN24CGNavDevTrackpointFilterC1Ev=0x08e30a80 _ZN24CGNavDevTrackpointFilterD1Ev=0x08e30ab0 _ZN30CGNavDevTrailMemoryUtilizationC1Ev=0x083393e4 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringD1Ev=0x08077774 */
#include "CGNavDevCtrl.h"
#include "CGNavDevWPSM.h"

extern const char s_startRecording[] __asm__("s_09848bb0");
extern const char s_unknownRecordingModeUsed[] __asm__("s_09848bc4");
extern const char s_stopRecording[] __asm__("s_09848be0");
extern const char s_storeTrail[] __asm__("s_09848bf0");
extern const char s_storeTrailMetaInfo[] __asm__("s_09848c00");
extern const char s_showTrail[] __asm__("s_09848c1c");
extern const char s_unknownVisibilityModeUsed[] __asm__("s_09848c30");
extern const char s_deleteTrail[] __asm__("s_09848c4c");
extern const char s_cleanData[] __asm__("s_09848c6c");
extern const char s_createWaypoint[] __asm__("s_09848c78");
extern const char s_clearRecordingMemory[] __asm__("s_09848c88");
extern const char s_setTrackpointOperatingModeModePara1Para2[] __asm__("s_09848ca0");
extern const CHBTraceInfo traceNavigationTopicWP __asm__("d_09d0f7b8");

void CGNavDevWPSM::startRecording(int mode)
{
    CHBTrace trace(&traceNavigationTopicWP);
    if (trace.isEnabled(64))
        trace.debug(s_startRecording, mode);
    switch (mode) {
    case 0:
        cleanData(0, 0, 0, CGNavDevTrackpointFilter());
        setState(state() | (1 << STATE_CLEANING_DATA));
        break;
    case 1:
        controller()->device().functions()->recording()->setMode(1);
        controller()->device().functions()->recording()->prepare();
        controller()->device().functions()->recording()->send();
        break;
    case 2:
        cleanData(0, m_latestTrackpoint, 0, CGNavDevTrackpointFilter());
        setState(state() | (1 << STATE_CLEANING_DATA));
        break;
    default:
        trace.warning(s_unknownRecordingModeUsed);
        break;
    }
    setState(state() | (1 << STATE_STARTING_RECORDING));
}

void CGNavDevWPSM::stopRecording()
{
    CHBTrace trace(&traceNavigationTopicWP);
    if (trace.isEnabled(64))
        trace.debug(s_stopRecording);
    controller()->device().functions()->recording()->setMode(2);
    controller()->device().functions()->recording()->prepare();
    controller()->device().functions()->recording()->send();
    setState(state() | (1 << STATE_STOPPING_RECORDING));
    setState(state() & ~(1 << STATE_RECORDING));
}

void CGNavDevWPSM::storeTrail(const CGNavDevSegmentId &segmentId, int minimumTime, int maximumTime, unsigned short maximumNumber)
{
    CHBTrace trace(&traceNavigationTopicWP);
    if (trace.isEnabled(64))
        trace.debug(s_storeTrail, segmentId.toString().c_str());
    CGSegmentId id;
    navSegmentId(id, segmentId);
    controller()->device().trails().store(minimumTime, maximumTime, maximumNumber, CGNavDevTrackpointFilter(), CGNavDevTrailName(), id);
    setState(state() | (1 << STATE_STORING_TRAIL));
}

void CGNavDevWPSM::setTrailMetaInfo(const CGNavDevSegmentId &segmentId, const CHBMemoryStream &metaInfo)
{
    CHBTrace trace(&traceNavigationTopicWP);
    CHBMemoryStream stream(metaInfo);
    CHBString name;
    stream >> name;
    if (trace.isEnabled(64))
        trace.debug(s_storeTrailMetaInfo, segmentId.toString().c_str(), name.c_str());
    CGSegmentId id;
    navSegmentId(id, segmentId);
    controller()->device().trails().storeMetaInfo(id, metaInfo);
    setState(state() | (1 << STATE_STORING_META_INFO));
}

void CGNavDevWPSM::setTrailVisibility(const CGNavDevSegmentId &segmentId, int visibility)
{
    CHBTrace trace(&traceNavigationTopicWP);
    if (trace.isEnabled(64))
        trace.debug(s_showTrail, segmentId.toString().c_str(), visibility);
    CGSegmentId id;
    navSegmentId(id, segmentId);
    switch (visibility) {
    case 1:
        controller()->device().trails().setVisibility(id, 1);
        break;
    case 2:
        controller()->device().trails().setVisibility(id, 2);
        break;
    default:
        trace.warning(s_unknownVisibilityModeUsed);
        break;
    }
    setState(state() | (1 << STATE_SHOWING_TRAIL));
}

void CGNavDevWPSM::removeTrail(const CGNavDevSegmentId &segmentId)
{
    CHBTrace trace(&traceNavigationTopicWP);
    if (trace.isEnabled(64))
        trace.debug(s_deleteTrail, segmentId.toString().c_str());
    CGSegmentId id;
    navSegmentId(id, segmentId);
    controller()->device().trails().remove(id);
    setState(state() | (1 << STATE_DELETING_TRAIL));
}

void CGNavDevWPSM::cleanData(int first, int last, int options, const CGNavDevTrackpointFilter &filter)
{
    CHBTrace trace(&traceNavigationTopicWP);
    if (trace.isEnabled(64))
        trace.debug(s_cleanData);
    controller()->device().trackpoints().clean(first, last, options, filter);
    CGNavDevTrailMemoryUtilization utilization;
    controller()->setWP_TrailMemoryUtilization(utilization);
}

void CGNavDevWPSM::createWaypoint()
{
    CHBTrace trace(&traceNavigationTopicWP);
    if (trace.isEnabled(64))
        trace.debug(s_createWaypoint);
    controller()->device().functions()->waypointCreation()->prepare();
    controller()->device().functions()->waypointCreation()->send();
    setState(state() | (1 << STATE_CREATING_WAYPOINT));
}

void CGNavDevWPSM::clearRecordingMemory()
{
    CHBTrace trace(&traceNavigationTopicWP);
    if (trace.isEnabled(64))
        trace.debug(s_clearRecordingMemory);
    cleanData(0, 0, 0, CGNavDevTrackpointFilter());
}

void CGNavDevWPSM::setTrackpointMode(const int &mode, const int &parameter1, const int &parameter2)
{
    CHBTrace trace(&traceNavigationTopicWP);
    if (trace.isEnabled(64))
        trace.debug(s_setTrackpointOperatingModeModePara1Para2, navTrackpointModeName(mode), parameter1, parameter2);
    controller()->device().functions()->trackpointOperatingMode()->setMode(mode);
    controller()->device().functions()->trackpointOperatingMode()->setParameter1(parameter1);
    controller()->device().functions()->trackpointOperatingMode()->setParameter2(parameter2);
    controller()->device().functions()->trackpointOperatingMode()->prepare();
    controller()->device().functions()->trackpointOperatingMode()->send();
    setState(state() | (1 << STATE_SETTING_OPERATING_MODE));
}
