/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -fno-optimize-sibling-calls -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringD1Ev=0x08077774 */
#include "CGNavDevCtrl.h"

extern const char s_responseRGGetXACIntersectionDescriptionCalledRcMidStreamsize[] __asm__("s_09842ff0");
extern const char s_setRGLaneRecommendationToEmpty[] __asm__("s_09844454");
extern const char s_setRGLaneRecommendationTo[] __asm__("s_09844478");
extern const char s_lane[] __asm__("s_09844498");
extern const char s_responseSDSPrepareListFileResultCodeFilename[] __asm__("s_0984303c");
extern const char s_responseSOGetVicinityDescriptionResultCodeCurrLDSPNextLDSPPr[] __asm__("s_098430a4");
extern const char s_responseWPRecordingResultResultCodeTimestampErrorCode[] __asm__("s_09843118");
extern const char s_responseWPResultResultCodeSegIDErrorCode[] __asm__("s_09843160");
extern const char s_responseWPWaypointResultCodeWpErrorCode[] __asm__("s_0984319c");
extern const char s_setWPTrailVector[] __asm__("s_098444d8");
extern const char s_format[] __asm__("s_098444ec");
extern const CHBTraceInfo traceInterfaceSGNavRGOut __asm__("d_09d0f5f0");
extern const CHBTraceInfo traceInterfaceSGNavSDSOut __asm__("d_09d0f5cc");
extern const CHBTraceInfo traceInterfaceSGNavSOOut __asm__("d_09d0f5c0");
extern const CHBTraceInfo traceInterfaceSGNavWPOut __asm__("d_09d0f5a8");

void CGNavDevCtrl::responseRG_GetXACIntersectionDescription(const int &result, const unsigned short &messageId, const CHBMemoryStream &description)
{
    CHBTrace trace(&traceInterfaceSGNavRGOut);
    if (trace.isEnabled(64))
        trace.debug(s_responseRGGetXACIntersectionDescriptionCalledRcMidStreamsize, result, messageId, description.size());
    CGNavDevStub::responseRG_GetXACIntersectionDescription(result, messageId, description);
}

void CGNavDevCtrl::setRG_LaneRecommendation(const CGNavDevLanes &lanes)
{
    CHBTrace trace(&traceInterfaceSGNavRGOut);
    if (lanes.count() == 0) {
        if (trace.isEnabled(64))
            trace.debug(s_setRGLaneRecommendationToEmpty);
    } else {
        if (trace.isEnabled(64))
            trace.debug(s_setRGLaneRecommendationTo);
        for (int i = 0; i < lanes.count(); i++) {
            if (trace.isEnabled(64))
                trace.debug(s_lane, i, lanes.at(i).toString().c_str());
        }
    }
    CGNavDevStub::setRG_LaneRecommendation(lanes);
}

void CGNavDevCtrl::responseSDS_PrepareListFileResult(const int &result, const CHBString &fileName)
{
    CHBTrace trace(&traceInterfaceSGNavSDSOut);
    if (trace.isEnabled(64))
        trace.debug(s_responseSDSPrepareListFileResultCodeFilename, navResultName(result), fileName.c_str());
    CGNavDevStub::responseSDS_PrepareListFileResult(result, fileName);
}

void CGNavDevCtrl::responseSO_GetVicinityDescriptionResult(const int &result, const CNavLocation &current, const CGNavDevSignpost &currentSignpost, const CNavLocation &next, const CGNavDevSignpost &nextSignpost, const CNavLocation &previous, const CGNavDevSignpost &previousSignpost, const int &requestHandle)
{
    CHBTrace trace(&traceInterfaceSGNavSOOut);
    if (trace.isEnabled(64))
        trace.debug(s_responseSOGetVicinityDescriptionResultCodeCurrLDSPNextLDSPPr, navResultName(result), current.toString().c_str(), currentSignpost.toString().c_str(), next.toString().c_str(), nextSignpost.toString().c_str(), previous.toString().c_str(), previousSignpost.toString().c_str());
    selectRequest(requestHandle);
    CGNavDevStub::responseSO_GetVicinityDescriptionResult(result, current, currentSignpost, next, nextSignpost, previous, previousSignpost);
}

void CGNavDevCtrl::responseWP_RecordingResult(const int &result, const int &timestamp, const int &error)
{
    CHBTrace trace(&traceInterfaceSGNavWPOut);
    if (trace.isEnabled(64))
        trace.debug(s_responseWPRecordingResultResultCodeTimestampErrorCode, navResultName(result), timestamp, navWaypointErrorName(error));
    CGNavDevStub::responseWP_RecordingResult(result, timestamp, error);
}

void CGNavDevCtrl::responseWP_Result(const int &result, const CGNavDevSegmentId &segmentId, const int &error)
{
    CHBTrace trace(&traceInterfaceSGNavWPOut);
    if (trace.isEnabled(64))
        trace.debug(s_responseWPResultResultCodeSegIDErrorCode, navResultName(result), segmentId.toString().c_str(), navWaypointErrorName(error));
    CGNavDevStub::responseWP_Result(result, segmentId, error);
}

void CGNavDevCtrl::responseWP_Waypoint(const int &result, const CGNavDevWaypoint &waypoint, const int &error)
{
    CHBTrace trace(&traceInterfaceSGNavWPOut);
    if (trace.isEnabled(64))
        trace.debug(s_responseWPWaypointResultCodeWpErrorCode, navResultName(result), waypoint.toString().c_str(), navWaypointErrorName(error));
    CGNavDevStub::responseWP_Waypoint(result, waypoint, error);
}

void CGNavDevCtrl::setWP_TrailVector(const CGNavDevSegments &trails)
{
    CHBTrace trace(&traceInterfaceSGNavWPOut);
    if (trace.isEnabled(64))
        trace.debug(s_setWPTrailVector);
    for (int i = 0; i < trails.count(); i++) {
        if (trace.isEnabled(64))
            trace.debug(s_format, trails.at(i).toString().c_str());
    }
    CGNavDevStub::setWP_TrailVector(trails);
}
