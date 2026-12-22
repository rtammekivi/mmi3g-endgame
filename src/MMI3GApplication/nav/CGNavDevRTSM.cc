/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav */
/* asmtree-syms: _Znwj=0x0807e738 _ZdlPv=0x0807e414 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringD1Ev=0x08077774 _ZN18CGNavAppAttributeKC1Ev=0x080fe408 _ZN18CGNavAppAttributeKD1Ev=0x080fe54c _ZN11CGSegmentIdC1Ev=0x081b030c _ZN11CGSegmentIdC1ERKS_=0x081b034c _ZN11CGSegmentIdD1Ev=0x081b0388 _ZN14CGRouteSegmentC1Ev=0x0833b408 _ZN14CGRouteSegmentD1Ev=0x0833b30c _ZN15CGRouteTreeNodeC1ERK14CGRouteSegmenti=0x08d87884 _ZN21CGRouteTrailCollectorC1Ev=0x08d86b6c _ZN21CGRouteTrailCollectorD1Ev=0x08d6946c _ZN27CGRouteDestinationCollectorC1Ev=0x08d86bc8 _ZN27CGRouteDestinationCollectorD1Ev=0x08d6c838 _ZN23CGRouteUnexpandedFinderC1Ei=0x08d86234 _ZN23CGRouteUnexpandedFinderD1Ev=0x08d6b7e4 _ZN17CGRouteNodeFinderC1ERK11CGSegmentId=0x08d86188 _ZN17CGRouteNodeFinderD1Ev=0x08d68b90 _ZN21CGRouteDistanceFinderC1Ei=0x08d863e4 _ZN21CGRouteDistanceFinderD1Ev=0x08d6b804 _ZN30CGRouteActualDestinationFinderC1Ei=0x08d86274 _ZN30CGRouteActualDestinationFinderD1Ev=0x08d6b9d0 _ZN7CHBListIP15CGRouteTreeNodeEixEi=0x0805f3e4 _ZN7CHBListI11CGSegmentIdEixEi=0x08d36dc0 _ZN7CHBListI11CGSegmentIdE6removeEii=0x08d38cd0 */
#include "CGNavDevRTSM_lists.h"
#include "CHBTrace.h"

enum { TRACE_DEBUG = 64 };

extern const CHBTraceInfo traceInfo __asm__("d_09d0f4ec");
extern const char s_streetSegments[] __asm__("s_0983de40");
extern const char s_specialSegments[] __asm__("s_0983de70");
extern const char s_noState[] __asm__("s_0983e03c");
extern const char s_sDisconnected[] __asm__("s_0983e040");
extern const char s_sInit[] __asm__("s_0983e050");
extern const char s_sIdle[] __asm__("s_0983e058");
extern const char s_sGetRootNode[] __asm__("s_0983e060");
extern const char s_sRootNodeAvail[] __asm__("s_0983e070");
extern const char s_sUpdateRootNode[] __asm__("s_0983e080");
extern const char s_sGetLevel0[] __asm__("s_0983e090");
extern const char s_sLevel0DataAvail[] __asm__("s_0983e09c");
extern const char s_sGetTrails[] __asm__("s_0983e0b0");
extern const char s_sGetLevel1[] __asm__("s_0983e0bc");
extern const char s_sLevel1DataAvail[] __asm__("s_0983e0c8");
extern const char s_sGetLevel3[] __asm__("s_0983e0dc");
extern const char s_sLevel3DataAvail[] __asm__("s_0983e0e8");
extern const char s_sGetLevel4[] __asm__("s_0983e0fc");
extern const char s_sLevel4DataAvail[] __asm__("s_0983e108");
extern const char s_sGetSpecialList[] __asm__("s_0983e128");
extern const char s_sUpdateNode[] __asm__("s_0983e11c");
extern const char s_getLevel[] __asm__("s_0983e008");
extern const char s_unexpectedSession[] __asm__("s_0983e164");
extern const char s_refreshList[] __asm__("s_0983e1a4");
extern const char s_foundDestinations[] __asm__("s_0983e1d0");
extern const char s_foundTrails[] __asm__("s_0983e1f4");
extern const char s_segmentationResult[] __asm__("s_0983e31c");
extern const char s_specialNode[] __asm__("s_0983e44c");
extern const char s_foundSegment[] __asm__("s_0983e464");
extern const char s_withBoundaries[] __asm__("s_0983e480");
extern const char s_withoutBoundaries[] __asm__("s_0983e4ac");
extern const char s_originalNode[] __asm__("s_0983e4dc");

void CGNavDevRTSM::requestStreetSegments(const CGRouteSegment &segment, const int &maximumSize,
                                         const int &maximumDistance)
{
    CHBTrace trace(&traceInfo);
    m_streetSegment = segment;
    m_streetMaximumSize = maximumSize;
    m_streetMaximumDistance = maximumDistance;
    if (m_streetMaximumDistance > 0)
        m_streetDistance = m_distanceToDestination;
    else
        m_streetDistance = 0;
    m_streetRequest = REQUEST_PENDING;
    if (trace.isEnabled(TRACE_DEBUG))
        trace.debug(s_streetSegments, maximumSize, maximumDistance, segment.toString().c_str());
    sendStreetSegments();
}

void CGNavDevRTSM::requestSpecialSegments(const CGRouteSegment &segment, const int &maximumSize,
                                          const int &maximumDistance)
{
    CHBTrace trace(&traceInfo);
    m_specialSegment = segment;
    m_specialMaximumSize = maximumSize;
    m_specialMaximumDistance = maximumDistance;
    m_specialLevel = 16;
    if (m_specialMaximumDistance > 0)
        m_specialDistance = m_distanceToDestination;
    else
        m_specialDistance = 0;
    m_specialRequest = REQUEST_PENDING;
    if (trace.isEnabled(TRACE_DEBUG))
        trace.debug(s_specialSegments, maximumSize, maximumDistance, segment.toString().c_str());
    sendSpecialSegments();
}

void CGNavDevRTSM::requestSections(int level, CGRouteTreeNode *node, int maximumCount, int isSingle, int withParent,
                                   int withLists, int isDirect)
{
    CHBTrace trace(&traceInfo);
    if (node) {
        int depth = levelDistance(node->m_level, level, maximumCount, isSingle);
        if (isDirect == 1)
            depth = level - node->m_level;
        int count = -1;
        int flags = 0;
        if (withParent == 1)
            flags = 32;
        if (!depth) {
            if (!withLists)
                flags |= 128;
        }
        if (isSingle == 1)
            count = 1;
        clearLevels(level);
        CHBString text;
        if (trace.isEnabled(TRACE_DEBUG))
            trace.debug(s_getLevel, level, count, depth, node->id().toString(text).c_str());
        application()->most().m_routeSections.request(0, count, depth, m_attributes, node->id(), flags, CGSegmentId());
    }
    int session;
    m_session = application()->most().m_routeSections.session(session);
}

int CGNavDevRTSM::levelDistance(int from, int to, int maximumCount, int isSingle) const
{
    int distance = 0;
    if ((maximumCount == 1) & (isSingle == 0)) {
        distance = 1;
        if (to > 3)
            distance = to - from;
    }
    return distance;
}

const char *CGNavDevRTSM::stateName() const
{
    switch (state()) {
    case STATE_DISCONNECTED:
        return s_sDisconnected;
    case STATE_INIT:
        return s_sInit;
    case STATE_IDLE:
        return s_sIdle;
    case STATE_GET_ROOT_NODE:
        return s_sGetRootNode;
    case STATE_ROOT_NODE_AVAILABLE:
        return s_sRootNodeAvail;
    case STATE_UPDATE_ROOT_NODE:
        return s_sUpdateRootNode;
    case STATE_GET_LEVEL0:
        return s_sGetLevel0;
    case STATE_LEVEL0_AVAILABLE:
        return s_sLevel0DataAvail;
    case STATE_GET_TRAILS:
        return s_sGetTrails;
    case STATE_GET_LEVEL1:
        return s_sGetLevel1;
    case STATE_LEVEL1_AVAILABLE:
        return s_sLevel1DataAvail;
    case STATE_GET_LEVEL3:
        return s_sGetLevel3;
    case STATE_LEVEL3_AVAILABLE:
        return s_sLevel3DataAvail;
    case STATE_GET_LEVEL4:
        return s_sGetLevel4;
    case STATE_LEVEL4_AVAILABLE:
        return s_sLevel4DataAvail;
    case STATE_UPDATE_NODE:
        return s_sUpdateNode;
    case STATE_GET_SPECIAL_LIST:
        return s_sGetSpecialList;
    }
    return s_noState;
}

CGRouteTreeNode *CGNavDevRTSM::findNode(CGSegmentId id)
{
    if (id == CGSegmentId())
        return 0;
    CGRouteNodeFinder finder(id);
    m_root.accept(finder);
    if (finder.m_isFound)
        return finder.m_node;
    return 0;
}

int CGNavDevRTSM::isExpectedSession(int session)
{
    int isExpected = 1;
    CHBTrace trace(&traceInfo);
    if (session != m_session) {
        if (trace.isEnabled(TRACE_DEBUG))
            trace.debug(s_unexpectedSession, session, m_session);
        isExpected = 0;
        int total = 0;
        int index = 0;
        application()->most().m_routeSections.receive(session, total, index, &m_sections, 1);
    }
    return isExpected;
}

void CGNavDevRTSM::refreshList(int nodeType)
{
    CHBTrace trace(&traceInfo);
    if (trace.isEnabled(TRACE_DEBUG))
        trace.debug(s_refreshList, nodeType);
    switch (nodeType) {
    case 2:
    case 3:
    case 5: {
        CGRouteDestinationCollector collector;
        m_root.accept(collector);
        application()->onDestinations(collector.m_segments);
        CGRouteActualDestinationFinder finder(1);
        m_root.accept(finder);
        int index = 0;
        if (finder.m_isFound == 1)
            index = finder.m_index;
        application()->onActualDestination(index);
        if (trace.isEnabled(TRACE_DEBUG))
            trace.debug(s_foundDestinations, collector.m_segments.count());
        break;
    }
    case 6:
    case 7: {
        CGRouteTrailCollector collector;
        m_root.accept(collector);
        if (trace.isEnabled(TRACE_DEBUG))
            trace.debug(s_foundTrails, collector.m_segments.count());
        application()->onTrails(collector.m_segments);
        break;
    }
    }
}

void CGNavDevRTSM::getSegmentationResult(const CGRouteSegment &segment, int detail, const int &maximumSize,
                                         const int &maximumDistance, const int &kind,
                                         const int &handle)
{
    CHBTrace trace(&traceInfo);
    trace.warning(s_segmentationResult);
    application()->onSegmentation(1, CGNavAppAttributeK(), 0, handle);
}

void CGNavDevRTSM::sendSpecialSegments()
{
    CHBTrace trace(&traceInfo);
    if (m_specialRequest != REQUEST_PENDING)
        return;
    if (state() != STATE_LEVEL3_AVAILABLE && state() != STATE_LEVEL4_AVAILABLE)
        return;
    m_specialReturnState = state();
    CHBString text;
    if (trace.isEnabled(TRACE_DEBUG))
        trace.debug(s_specialNode, m_specialSegment.segmentId().toString(text).c_str());
    int found = -1;
    if (m_specialNode.m_children.count()) {
        for (int i = 0; found == -1 && i < m_specialNode.m_children.count(); i++) {
            if (m_specialNode.m_children[i]->id() == m_specialSegment.segmentId()) {
                if (trace.isEnabled(TRACE_DEBUG))
                    trace.debug(s_foundSegment);
                found = i;
            }
        }
    }
    if (found != -1) {
        if (!m_specialMaximumDistance) {
            if (trace.isEnabled(TRACE_DEBUG))
                trace.debug(s_withBoundaries);
            CGRouteTreeNode *node = m_specialNode.m_children[found];
            requestSections(m_specialLevel, node, 1, 0, 0, 1, 0);
        } else {
            if (trace.isEnabled(TRACE_DEBUG))
                trace.debug(s_withoutBoundaries);
            CGRouteTreeNode *node = m_specialNode.m_children[found];
            requestSections(m_specialLevel, node, 1, 0, 1, 0, 0);
        }
    } else {
        if (trace.isEnabled(TRACE_DEBUG))
            trace.debug(s_originalNode);
        m_specialNode.clear();
        m_specialNode.m_segment = m_specialSegment;
        requestSections(m_specialLevel, &m_specialNode, 1, 0, 0, 1, 0);
    }
    setState(STATE_GET_SPECIAL_LIST);
    m_specialRequest = REQUEST_SENT;
}
