/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/most -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN9CHBStringD1Ev=0x08077774 _ZN15CNavSegmentCardC1Ev=0x0833891c _ZN15CNavSegmentCardD1Ev=0x08338b08 _ZN12CMostPayloadC1Ev=0x0807dd08 _ZN12CMostPayloadD1Ev=0x0807d524 */
#include "CGNavRTX.h"
#include "CMostProperty.h"

extern const CHBTraceInfo s_clear __asm__("d_09a6dc5c");
extern const CHBTraceInfo s_select __asm__("d_09a6dc74");
extern const char s_RTX_fRtx_EBBackward_Range_SegmentIndex_SelectedS[] __asm__("s_094001f8");
extern const char s_RTX_fRtx_EBBackward_no_more_selected_segments_av[] __asm__("s_09400248");
extern const char s_RTX_fRtx_EBForward_Range_SegmentIndex_SelectedSe[] __asm__("s_09400284");
extern const char s_fRtx_EBForward_no_more_segments_selected[] __asm__("s_094002d0");
extern const char s_RTX_requestEB_Backward_BandFix_Position_Selected[] __asm__("s_09400334");

int CGNavRTX::selectPrevious(CMostPayload &)
{
    CHBTrace trace(&s_select);
    int index = m_way.index();
    int last = m_way.seek(index).m_lastIndex;
    TRACE_DEBUG((s_RTX_fRtx_EBBackward_Range_SegmentIndex_SelectedS, m_startPosition, last, index, m_ranges.count()));
    if (last == m_startPosition) {
        if (countSelected() > 0)
            selectSegment(1, index, 0, 1);
    } else if (last < m_startPosition) {
        trace.warning(s_RTX_fRtx_EBBackward_no_more_selected_segments_av);
    } else if (last > m_startPosition) {
        selectSegment(1, index, 0, 0);
        int isMore;
        do {
            m_way.previous();
            CNavSegmentCard card = m_way.seek(m_way.index());
            isMore = card.m_type != m_type && !m_way.isAtBegin();
        } while (isMore);
    }
    return 1;
}

int CGNavRTX::selectNext(CMostPayload &)
{
    CHBTrace trace(&s_select);
    int index = m_way.index();
    int last = m_way.seek(index).m_lastIndex;
    TRACE_DEBUG((s_RTX_fRtx_EBForward_Range_SegmentIndex_SelectedSe, m_startPosition, last, index, m_ranges.count()));
    if (last == m_startPosition) {
        if (!countSelected())
            selectSegment(1, index, 1, 1);
        else
            selectSegment(2, index, 1, 1);
    } else if (last < m_startPosition) {
        trace.warning(s_fRtx_EBForward_no_more_segments_selected);
    } else if (last > m_startPosition) {
        selectSegment(2, index, 1, 1);
    }
    return 1;
}

void CGNavRTX::requestBackward()
{
    CHBTrace trace(&s_clear);
    CMostPayload stream;
    int index = m_way.index();
    if (m_type > 1) {
        writeStatus(stream, 3);
        TRACE_DEBUG((s_RTX_requestEB_Backward_BandFix_Position_Selected, m_isBandFixed, index, m_ranges.count()));
        if (m_isBandFixed == 1) {
            {
                CMostPayload reply;
                selectPrevious(reply);
            }
            sendSelection(stream);
        } else {
            selectSegment(3, index, 0, 1);
            sendSelection(stream);
        }
    } else {
        onPosition(-1);
    }
}
