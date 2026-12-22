/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -fno-optimize-sibling-calls -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav */
/* asmtree-syms: _ZN16CGNavDevWaypointC1Ev=0x08339326 _ZN17CGNavDevSegmentIdC1Ev=0x083397bc _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringD1Ev=0x08077774 */
#include "CGNavDevCtrl.h"
#include "CGNavDevWPSM.h"

extern const char s_receivedErrorOnWPTrailStore0x[] __asm__("s_098488e0");
extern const char s_receivedErrorOnHRITrailStoreMetaInfo0x[] __asm__("s_09848908");
extern const char s_receivedErrorOnHRITrailVisibility0x[] __asm__("s_09848938");
extern const char s_receivedErrorOnHRITrailDelete0x[] __asm__("s_09848968");
extern const char s_receivedErrorOnWPTrackpointDataClean0x[] __asm__("s_09848994");
extern const char s_receivedErrorOnWPRecordingStart0x[] __asm__("s_098489c4");
extern const char s_receivedErrorOnWPRecordingStop0x[] __asm__("s_098489f4");
extern const char s_receivedErrorOnWPWayPointCreate0x[] __asm__("s_09848a20");
extern const char s_receivedErrorOnWPTrackpointSetOperatingMode0x[] __asm__("s_09848a4c");
extern const char s_errorNotProcessedWithFuncIDCurrentState[] __asm__("s_09848a84");
extern const CHBTraceInfo traceNavigationTopicWP __asm__("d_09d0f7b8");

void CGNavDevWPSM::processError(const CGNavDevMessage &message)
{
    CHBTrace trace(&traceNavigationTopicWP);
    if (message.functionId() == 0xfab && isInState(STATE_STORING_TRAIL)) {
        unsigned char error = controller()->device().functions()->trailStore()->errorCode();
        if (trace.isEnabled(64))
            trace.debug(s_receivedErrorOnWPTrailStore0x, error);
        controller()->responseWP_Result(2, CGNavDevSegmentId(), 1);
        setState(state() & ~(1 << STATE_STORING_TRAIL));
        return;
    }
    if (message.functionId() == 0xfac && isInState(STATE_STORING_META_INFO)) {
        unsigned char error = controller()->device().functions()->trailMetaInfo()->errorCode();
        if (trace.isEnabled(64))
            trace.debug(s_receivedErrorOnHRITrailStoreMetaInfo0x, error);
        controller()->responseWP_Result(2, CGNavDevSegmentId(), 1);
        setState(state() & ~(1 << STATE_STORING_META_INFO));
        return;
    }
    if (message.functionId() == 0xfad && isInState(STATE_SHOWING_TRAIL)) {
        unsigned char error = controller()->device().functions()->trailVisibility()->errorCode();
        if (trace.isEnabled(64))
            trace.debug(s_receivedErrorOnHRITrailVisibility0x, error);
        controller()->responseWP_Result(2, CGNavDevSegmentId(), 1);
        setState(state() & ~(1 << STATE_SHOWING_TRAIL));
        return;
    }
    if (message.functionId() == 0xfae && isInState(STATE_DELETING_TRAIL)) {
        unsigned char error = controller()->device().functions()->trailDelete()->errorCode();
        if (trace.isEnabled(64))
            trace.debug(s_receivedErrorOnHRITrailDelete0x, error);
        controller()->responseWP_Result(2, CGNavDevSegmentId(), 1);
        setState(state() & ~(1 << STATE_DELETING_TRAIL));
        return;
    }
    if (message.functionId() == 0xf92 && isInState(STATE_CLEANING_DATA)) {
        unsigned char error = controller()->device().functions()->trackpointClean()->errorCode();
        if (trace.isEnabled(64))
            trace.debug(s_receivedErrorOnWPTrackpointDataClean0x, error);
        controller()->responseWP_RecordingResult(2, 0, 1);
        setState(state() & ~(1 << STATE_CLEANING_DATA));
        setState(state() & ~(1 << STATE_STARTING_RECORDING));
        return;
    }
    if (message.functionId() == 0xfaa && isInState(STATE_STARTING_RECORDING)) {
        unsigned char error = controller()->device().functions()->recording()->errorCode();
        if (trace.isEnabled(64))
            trace.debug(s_receivedErrorOnWPRecordingStart0x, error);
        controller()->responseWP_RecordingResult(2, 0, 1);
        setState(state() & ~(1 << STATE_STARTING_RECORDING));
        return;
    }
    if (message.functionId() == 0xfaa && isInState(STATE_STOPPING_RECORDING)) {
        unsigned char error = controller()->device().functions()->recording()->errorCode();
        if (trace.isEnabled(64))
            trace.debug(s_receivedErrorOnWPRecordingStop0x, error);
        controller()->responseWP_RecordingResult(2, 0, 1);
        setState(state() & ~(1 << STATE_STOPPING_RECORDING));
        return;
    }
    if (message.functionId() == 0xf91 && isInState(STATE_CREATING_WAYPOINT)) {
        unsigned char error = controller()->device().functions()->waypointCreation()->errorCode();
        if (trace.isEnabled(64))
            trace.debug(s_receivedErrorOnWPWayPointCreate0x, error);
        controller()->responseWP_Waypoint(2, CGNavDevWaypoint(), 1);
        setState(state() & ~(1 << STATE_CREATING_WAYPOINT));
        return;
    }
    if (message.functionId() == 0xfa4 && isInState(STATE_SETTING_OPERATING_MODE)) {
        unsigned char error = controller()->device().functions()->trackpointOperatingMode()->errorCode();
        if (trace.isEnabled(64))
            trace.debug(s_receivedErrorOnWPTrackpointSetOperatingMode0x, error);
        setState(state() & ~(1 << STATE_SETTING_OPERATING_MODE));
        return;
    }
    trace.warning(s_errorNotProcessedWithFuncIDCurrentState, mostFunctionName(message.functionId()), message.functionId(), stateText().c_str());
}
