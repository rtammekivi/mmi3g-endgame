/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -fno-optimize-sibling-calls -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav */
/* asmtree-syms: _ZN11CGNavRTNode12removeChildsEv=0x08d87c70 _ZN11CGSegmentIdC1Ev=0x081b030c _ZN11CGSegmentIdD1Ev=0x081b0388 _ZN16CGNavDevSegmentsC1Ev=0x080fe408 _ZN16CGNavDevSegmentsD1Ev=0x080fe54c _ZN16CGNavRTContainerC1Ev=0x08d87860 _ZN16CGNavRTContainerD1Ev=0x08d878cc _ZN18CGNavRTFindSegmentC1ERK11CGSegmentId=0x08d86188 _ZN18CGNavRTFindSegmentD1Ev=0x08d68b90 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringD1Ev=0x08077774 */
#include "CGNavDevCtrl.h"
#include "CGNavDevRTSM.h"
#include "CGNavRTVisitors.h"

extern const char s_receivedChangeOnRootNode[] __asm__("s_0983e964");
extern const char s_foundChange0xOnNodeInTree[] __asm__("s_0983e984");
extern const char s_removeChilds[] __asm__("s_0983e9ac");
extern const char s_patchChangedRouteSetMetavectorInRouteAttribute[] __asm__("s_0983e9c0");
extern const char s_deleteNodeEventArrived[] __asm__("s_0983e9fc");
extern const char s_removeChild[] __asm__("s_0983ea18");
extern const char s_updateNode[] __asm__("s_0983ea28");
extern const char s_changeOnNodePushedToQue[] __asm__("s_0983ea38");
extern const char s_rTIgnoredUpdateOnSpecialNode[] __asm__("s_0983ea5c");
extern const char s_changeOnUnknownNode[] __asm__("s_0983ea80");
extern const CHBTraceInfo traceTopicRTMain __asm__("d_09d0f4ec");

void CGNavDevRTSM::processRouteInfoChange()
{
    CHBTrace trace(&traceTopicRTMain);
    CGSegmentId segmentId;
    int changes = 0;
    int routeHandle = 0;
    CHBString text;
    CGNavDevSegments segments;
    controller()->device().requests().routeChange(routeHandle, segmentId, changes);
    if (m_root.m_segment.m_id == segmentId) {
        if (trace.isEnabled(64))
            trace.debug(s_receivedChangeOnRootNode);
        setState(5);
        CGNavRTContainer container;
        requestSections(-1, &container, 0, 1, 0, 0, 0);
        m_root.removeChilds();
        return;
    }
    CGNavRTFindSegment find(segmentId);
    m_root.accept(&find);
    if (find.isFound() == 1) {
        if (trace.isEnabled(64))
            trace.debug(s_foundChange0xOnNodeInTree, changes, find.node()->segmentId().toString(text).c_str());
        if ((changes & 128) > 0 || (changes & 64) > 0 || (changes & 8) > 0) {
            if (trace.isEnabled(64))
                trace.debug(s_removeChilds);
            find.node()->removeChilds();
        }
        int nodeType = find.node()->m_segment.m_nodeType;
        if ((changes & 8) > 0 && find.node()->m_segment.m_routeType == 1) {
            if (trace.isEnabled(64))
                trace.debug(s_patchChangedRouteSetMetavectorInRouteAttribute);
            find.node()->m_segment.m_restrictions |= 128;
            refreshList(nodeType);
        }
        if ((changes & 16) > 0) {
            if (trace.isEnabled(64))
                trace.debug(s_deleteNodeEventArrived);
            if (find.node()->m_parent) {
                if (trace.isEnabled(64))
                    trace.debug(s_removeChild);
                find.node()->m_parent->removeChild(find.node());
                refreshList(nodeType);
            }
            if (m_updatedSegmentId == find.node()->segmentId())
                m_updatedSegmentId.clear();
        } else if (find.node()->m_segment.m_nodeType != 4) {
            const int isIdle = CGSegmentId() == m_updatedSegmentId && state() != 13 && state() != 15;
            if (isIdle) {
                if (trace.isEnabled(64))
                    trace.debug(s_updateNode);
                m_updatedSegmentId = segmentId;
                requestSections(find.node()->m_level, find.node(), 0, 1, 0, 0, 0);
                setState(16);
            } else {
                if (trace.isEnabled(64))
                    trace.debug(s_changeOnNodePushedToQue);
                m_changedSegments.append(segmentId);
            }
        } else {
            if (trace.isEnabled(64))
                trace.debug(s_rTIgnoredUpdateOnSpecialNode);
        }
    } else {
        if (trace.isEnabled(64))
            trace.debug(s_changeOnUnknownNode);
    }
}
