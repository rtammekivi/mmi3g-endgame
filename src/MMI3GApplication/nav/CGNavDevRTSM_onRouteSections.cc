/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav */
/* asmtree-syms: _Znwj=0x0807e738 _ZdlPv=0x0807e414 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringD1Ev=0x08077774 _ZN18CGNavAppAttributeKC1Ev=0x080fe408 _ZN18CGNavAppAttributeKD1Ev=0x080fe54c _ZN11CGSegmentIdC1Ev=0x081b030c _ZN11CGSegmentIdC1ERKS_=0x081b034c _ZN11CGSegmentIdD1Ev=0x081b0388 _ZN14CGRouteSegmentC1Ev=0x0833b408 _ZN14CGRouteSegmentD1Ev=0x0833b30c _ZN15CGRouteTreeNodeC1ERK14CGRouteSegmenti=0x08d87884 _ZN21CGRouteTrailCollectorC1Ev=0x08d86b6c _ZN21CGRouteTrailCollectorD1Ev=0x08d6946c _ZN27CGRouteDestinationCollectorC1Ev=0x08d86bc8 _ZN27CGRouteDestinationCollectorD1Ev=0x08d6c838 _ZN23CGRouteUnexpandedFinderC1Ei=0x08d86234 _ZN23CGRouteUnexpandedFinderD1Ev=0x08d6b7e4 _ZN17CGRouteNodeFinderC1ERK11CGSegmentId=0x08d86188 _ZN17CGRouteNodeFinderD1Ev=0x08d68b90 _ZN21CGRouteDistanceFinderC1Ei=0x08d863e4 _ZN21CGRouteDistanceFinderD1Ev=0x08d6b804 _ZN30CGRouteActualDestinationFinderC1Ei=0x08d86274 _ZN30CGRouteActualDestinationFinderD1Ev=0x08d6b9d0 _ZN7CHBListIP15CGRouteTreeNodeEixEi=0x0805f3e4 _ZN7CHBListIP15CGRouteTreeNodeE6removeEii=0x080772e0 _ZN7CHBListI11CGSegmentIdEixEi=0x08d36dc0 _ZN7CHBListI11CGSegmentIdE6removeEii=0x08d38cd0 _ZN13CGCoordinatesC1ERKiS1_=0x080c0750 _ZN13CGCoordinatesD1Ev=0x0834043a _ZN17CGRouteLevel3ListC1Ev=0x08d85154 _ZN16CGRouteLevelListC1Ei=0x08d85424 _ZN19CGRouteLevel3FinderC1Ev=0x08d86294 _ZN19CGRouteLevel3FinderD1Ev=0x08d6b6cc _ZN18CGRouteLevelFinderC1Ei=0x08d8632c _ZN18CGRouteLevelFinderD1Ev=0x08d6b6ac _ZN15CGRouteTreeNodeD1Ev=0x08d878cc _ZN23CGRouteSectionCollectorC1Ev=0x08d86aa4 _ZN23CGRouteSectionCollectorD1Ev=0x08d6cc78 _ZN22CGRouteStreetCollectorC1Ei=0x08d86a6c _ZN22CGRouteStreetCollectorD1Ev=0x08d6cca8 _ZN21CGRouteUnloadedFinderC1Ei=0x08d86254 _ZN21CGRouteUnloadedFinderD1Ev=0x08d6b7c4 _ZN17CGRouteTreeDumperC1Ev=0x08d85e2c _ZN17CGRouteTreeDumperD1Ev=0x08d85e84 */
#include "CGNavDevRTSM_lists.h"
#include "CHBTrace.h"

enum { TRACE_DEBUG = 64 };

extern const CHBTraceInfo traceInfo __asm__("d_09d0f4ec");
extern const char s_routeSections[] __asm__("s_0983e214");

void CGNavDevRTSM::onRouteSections()
{
    CHBTrace trace(&traceInfo);
    if (trace.isEnabled(TRACE_DEBUG))
        trace.debug(s_routeSections);
    if (receiveLevel1()) {
        requestSections(1, findNode(m_trailId), 0, 0, 0, 0, 0);
    } else {
        setState(STATE_LEVEL1_AVAILABLE);
        CGRouteDestinationCollector collector;
        m_root.accept(collector);
        application()->onDestinations(collector.m_segments);
        CGRouteActualDestinationFinder destination(1);
        m_root.accept(destination);
        int index = 0;
        if (destination.m_isFound == 1)
            index = destination.m_index;
        application()->onActualDestination(index);
        CGRouteUnexpandedFinder finder(1);
        m_root.accept(finder);
        if (finder.m_isFound == 1) {
            if (!m_areStreetsRequested) {
                finder.m_node->clearChildren();
                m_listId = finder.m_node->id();
                requestSections(3, finder.m_node, 1, 0, 0, 0, 0);
                setState(STATE_GET_LEVEL3);
            } else {
                setState(STATE_LEVEL3_AVAILABLE);
                if (!updateNextNode()) {
                    sendStreetSegments();
                    sendSpecialSegments();
                }
            }
            sendNewRouteArrived();
        } else {
            CGNavAppAttributeK segments;
            application()->onSections(segments);
            application()->onActualDestinationIndex(0);
            application()->onStreetSegments(segments);
            application()->onActualSectionIndex(0);
            if (!updateNextNode()) {
                sendStreetSegments();
                sendSpecialSegments();
            }
        }
    }
}
