/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN17CGRouteNodeFinderC1ERK11CGSegmentId=0x08d86188 _ZN17CGRouteNodeFinderD1Ev=0x08d68b90 _ZN7CHBListI11CGSegmentIdEixEi=0x08d36dc0 _ZN7CHBListI11CGSegmentIdE6removeEii=0x08d38cd0 */
#include "CGNavDevRTSM_lists.h"
#include "CHBTrace.h"

enum { TRACE_DEBUG = 64 };

extern const CHBTraceInfo traceInfo __asm__("d_09d0f4ec");
extern const char s_queueNotEmpty[] __asm__("s_0983e3e0");
extern const char s_nodeFound[] __asm__("s_0983e3f8");
extern const char s_checkNext[] __asm__("s_0983e414");
extern const char s_queueEmpty[] __asm__("s_0983e434");

int CGNavDevRTSM::updateNextNode()
{
    int isRequested = 0;
    CHBTrace trace(&traceInfo);
    if (m_updateQueue.count() > 0) {
        if (trace.isEnabled(TRACE_DEBUG))
            trace.debug(s_queueNotEmpty);
        CGRouteNodeFinder finder(m_updateQueue[0]);
        m_updateQueue.remove(0, 0);
        m_root.accept(finder);
        if (finder.m_isFound == 1) {
            if (trace.isEnabled(TRACE_DEBUG))
                trace.debug(s_nodeFound);
            m_updateId = finder.m_node->id();
            requestSections(finder.m_node->m_level, finder.m_node, 0, 1, 0, 0, 0);
            setState(STATE_UPDATE_NODE);
            isRequested = 1;
        } else {
            if (trace.isEnabled(TRACE_DEBUG))
                trace.debug(s_checkNext);
            isRequested = updateNextNode();
        }
    }
    if (!isRequested) {
        if (trace.isEnabled(TRACE_DEBUG))
            trace.debug(s_queueEmpty);
        m_updateId.clear();
    }
    return isRequested;
}
