/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav */
/* asmtree-syms: _Znwj=0x0807e738 _ZdlPv=0x0807e414 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringD1Ev=0x08077774 _ZN18CGNavAppAttributeKC1Ev=0x080fe408 _ZN18CGNavAppAttributeKD1Ev=0x080fe54c _ZN11CGSegmentIdC1Ev=0x081b030c _ZN11CGSegmentIdC1ERKS_=0x081b034c _ZN11CGSegmentIdD1Ev=0x081b0388 _ZN14CGRouteSegmentC1Ev=0x0833b408 _ZN14CGRouteSegmentD1Ev=0x0833b30c _ZN15CGRouteTreeNodeC1ERK14CGRouteSegmenti=0x08d87884 _ZN21CGRouteTrailCollectorC1Ev=0x08d86b6c _ZN21CGRouteTrailCollectorD1Ev=0x08d6946c _ZN27CGRouteDestinationCollectorC1Ev=0x08d86bc8 _ZN27CGRouteDestinationCollectorD1Ev=0x08d6c838 _ZN23CGRouteUnexpandedFinderC1Ei=0x08d86234 _ZN23CGRouteUnexpandedFinderD1Ev=0x08d6b7e4 _ZN17CGRouteNodeFinderC1ERK11CGSegmentId=0x08d86188 _ZN17CGRouteNodeFinderD1Ev=0x08d68b90 _ZN21CGRouteDistanceFinderC1Ei=0x08d863e4 _ZN21CGRouteDistanceFinderD1Ev=0x08d6b804 _ZN30CGRouteActualDestinationFinderC1Ei=0x08d86274 _ZN30CGRouteActualDestinationFinderD1Ev=0x08d6b9d0 _ZN7CHBListIP15CGRouteTreeNodeEixEi=0x0805f3e4 _ZN7CHBListIP15CGRouteTreeNodeE6removeEii=0x080772e0 _ZN7CHBListI11CGSegmentIdEixEi=0x08d36dc0 _ZN7CHBListI11CGSegmentIdE6removeEii=0x08d38cd0 _ZN13CGCoordinatesC1ERKiS1_=0x080c0750 _ZN13CGCoordinatesD1Ev=0x0834043a _ZN17CGRouteLevel3ListC1Ev=0x08d85154 _ZN16CGRouteLevelListC1Ei=0x08d85424 _ZN19CGRouteLevel3FinderC1Ev=0x08d86294 _ZN19CGRouteLevel3FinderD1Ev=0x08d6b6cc _ZN18CGRouteLevelFinderC1Ei=0x08d8632c _ZN18CGRouteLevelFinderD1Ev=0x08d6b6ac _ZN15CGRouteTreeNodeD1Ev=0x08d878cc _ZN23CGRouteSectionCollectorC1Ev=0x08d86aa4 _ZN23CGRouteSectionCollectorD1Ev=0x08d6cc78 _ZN22CGRouteStreetCollectorC1Ei=0x08d86a6c _ZN22CGRouteStreetCollectorD1Ev=0x08d6cca8 _ZN21CGRouteUnloadedFinderC1Ei=0x08d86254 _ZN21CGRouteUnloadedFinderD1Ev=0x08d6b7c4 _ZN17CGRouteTreeDumperC1Ev=0x08d85e2c _ZN17CGRouteTreeDumperD1Ev=0x08d85e84 */
#include "CGNavDevRTSM_lists.h"
#include "CHBTrace.h"

enum { TRACE_DEBUG = 64 };

extern const CHBTraceInfo traceInfo __asm__("d_09d0f4ec");
extern const char s_streetNode[] __asm__("s_0983e510");
extern const char s_removeLevel4[] __asm__("s_0983e530");
extern const char s_getLevel3[] __asm__("s_0983e54c");
extern const char s_missingNode[] __asm__("s_0983e578");
extern const char s_foundSegment[] __asm__("s_0983e5bc");
extern const char s_withBoundaries[] __asm__("s_0983e5dc");
extern const char s_withoutBoundaries[] __asm__("s_0983e608");
extern const char s_originalNode[] __asm__("s_0983e638");

void CGNavDevRTSM::sendStreetSegments()
{
    CHBTrace trace(&traceInfo);
    if (m_streetRequest != REQUEST_PENDING)
        return;
    if (state() != STATE_LEVEL3_AVAILABLE && state() != STATE_LEVEL4_AVAILABLE)
        return;
    CHBString text;
    if (trace.isEnabled(TRACE_DEBUG))
        trace.debug(s_streetNode, m_streetSegment.segmentId().toString(text).c_str());
    CGRouteTreeNode *node = findNode(m_listId);
    int isSearching = 1;
    do {
        CGRouteLevelFinder finder(4);
        if (node)
            node->traverse(finder);
        if (finder.m_isFinished) {
            if (finder.m_node->m_parent) {
                if (trace.isEnabled(TRACE_DEBUG))
                    trace.debug(s_removeLevel4);
                finder.m_node->m_parent->removeChild(finder.m_node);
            }
        } else {
            isSearching = 0;
        }
    } while (isSearching);
    if (m_listId == m_streetSegment.segmentId()) {
        if (node) {
            if (trace.isEnabled(TRACE_DEBUG))
                trace.debug(s_getLevel3);
            requestSections(3, node, 1, 0, 0, 1, 1);
            setState(STATE_GET_LEVEL4);
            m_streetRequest = REQUEST_SENT;
        } else {
            if (trace.isEnabled(TRACE_DEBUG))
                trace.debug(s_missingNode);
            CGNavAppAttributeK segments;
            application()->onStreetSegments(segments);
            m_streetRequest = REQUEST_NONE;
        }
        return;
    }
    CGRouteTreeNode *list = 0;
    CGRouteLevel3Finder finder;
    if (node)
        node->traverse(finder);
    if (finder.m_isFinished)
        list = finder.m_node;
    CGRouteTreeNode *found = 0;
    if (list) {
        for (int i = 0; !found && i < list->m_children.count(); i++) {
            if (list->m_children[i]->id() == m_streetSegment.segmentId()) {
                if (trace.isEnabled(TRACE_DEBUG))
                    trace.debug(s_foundSegment);
                found = list->m_children[i];
            }
        }
    }
    if (found) {
        if (!m_streetMaximumDistance) {
            if (trace.isEnabled(TRACE_DEBUG))
                trace.debug(s_withBoundaries);
            requestSections(4, found, 1, 0, 0, 1, 0);
        } else {
            if (trace.isEnabled(TRACE_DEBUG))
                trace.debug(s_withoutBoundaries);
            requestSections(4, found, 1, 0, 1, 0, 0);
        }
    } else {
        if (trace.isEnabled(TRACE_DEBUG))
            trace.debug(s_originalNode);
        CGRouteTreeNode street(m_streetSegment, 4);
        requestSections(4, &street, 1, 0, 0, 0, 0);
    }
    setState(STATE_GET_LEVEL4);
    m_streetRequest = REQUEST_SENT;
}
