/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringD1Ev=0x08077774 _ZN17CSelectedSegmentsC1Ev=0x09061b78 */
#include "MapPresCtrl.h"

class CSegment {
public:
    CHBString toString() const __asm__("FUN_0833af28");

private:
    int m_0[92];
};

struct CSegmentRange {
    CSegment m_start;
    CSegment m_end;
};

extern const CHBTraceInfo traceSelectedRange __asm__("d_09ce0864");
extern const CHBTraceInfo traceSelectNext __asm__("d_09ce0810");
extern const CHBTraceInfo traceSelectPrevious __asm__("d_09ce0804");
extern const CHBTraceInfo traceBolt __asm__("d_09ce07ec");
extern const char sMapPresCtrlRtNotifySelectedRangeStartSegmentSEndSegmentS[] __asm__("s_09562528");
extern const char sMapPresCtrlRtRequestRBSelectNextSegmentRequestEBForward[] __asm__("s_095625d8");
extern const char sMapPresCtrlRtRequestRBSelectNextSegmentRequestRBSelectNext[] __asm__("s_09562618");
extern const char sMapPresCtrlRtNotInRouteBrowserModeYetWhileTryingTo[] __asm__("s_0956265c");
extern const char sMapPresCtrlRtRequestRBSelectPreviousSegmentRequestEBBackward[] __asm__("s_095626ac");
extern const char sMapPresCtrlRtRequestRBSelectPreviousSegmentRequestRBSelectPreview[] __asm__("s_095626f4");
extern const char sMapPresCtrlRtEbBoltToIndexD[] __asm__("s_09562740");
extern const char sMapPresCtrlRtEbBoltToIndexNoValidSegmentToBolt[] __asm__("s_09562764");

void MapPresCtrl_RT::onSelectedRange(const CSegmentRange &range)
{
    CHBTrace trace(&traceSelectedRange);
    if (trace.isEnabled(64))
        trace.debug(sMapPresCtrlRtNotifySelectedRangeStartSegmentSEndSegmentS,
                    range.m_start.toString().c_str(), range.m_end.toString().c_str());
}

void MapPresCtrl_RT::requestRBSelectNextSegment()
{
    CHBTrace trace(&traceSelectNext);
    if (m_mode == 1) {
        if (m_isEdgeBrowser) {
            if (trace.isEnabled(64))
                trace.debug(sMapPresCtrlRtRequestRBSelectNextSegmentRequestEBForward);
            moveForward();
        } else {
            if (trace.isEnabled(64))
                trace.debug(sMapPresCtrlRtRequestRBSelectNextSegmentRequestRBSelectNext);
            selectNext(1, 1, 1);
        }
    } else {
        trace.warning(sMapPresCtrlRtNotInRouteBrowserModeYetWhileTryingTo);
    }
}

void MapPresCtrl_RT::requestRBSelectPreviousSegment()
{
    CHBTrace trace(&traceSelectPrevious);
    if (m_mode == 1 && m_state->current() + 1 < m_state->count()) {
        if (m_isEdgeBrowser) {
            if (trace.isEnabled(64))
                trace.debug(sMapPresCtrlRtRequestRBSelectPreviousSegmentRequestEBBackward);
            moveBackward();
        } else {
            if (trace.isEnabled(64))
                trace.debug(sMapPresCtrlRtRequestRBSelectPreviousSegmentRequestRBSelectPreview);
            selectPrevious(1, 1, 1);
        }
    }
}

void MapPresCtrl_RT::requestBolt()
{
    CHBTrace trace(&traceBolt);
    const CRouteBrowserState *state = m_state;
    int i = state->current();
    const CRouteSegmentList &segments = state->segments();
    int found = 0;
    while (i < segments.count() && found < 2) {
        if (segments[i].m_type == 70)
            found++;
        i++;
    }
    if (found == 2) {
        trace.info(sMapPresCtrlRtEbBoltToIndexD, i - 1);
        boltToIndex(i - 1, 1);
    } else {
        trace.info(sMapPresCtrlRtEbBoltToIndexNoValidSegmentToBolt);
    }
}

CSelectedSegments MapPresCtrl_RT::selectedSegments() const
{
    CSelectedSegments segments;
    if (m_state->m_lengthStatus == 2)
        segments.m_length = m_state->m_length;
    const CRouteBrowserState *state = m_state;
    const CRouteSegmentList &list = state->segments();
    if (list.m_count)
        segments.m_name = list[state->count()].m_name;
    return segments;
}
