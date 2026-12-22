/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav */
/* asmtree-syms: _Znwj=0x0807e738 _ZdlPv=0x0807e414 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringD1Ev=0x08077774 _ZN18CGNavAppAttributeKC1Ev=0x080fe408 _ZN18CGNavAppAttributeKD1Ev=0x080fe54c _ZN11CGSegmentIdC1Ev=0x081b030c _ZN11CGSegmentIdC1ERKS_=0x081b034c _ZN11CGSegmentIdD1Ev=0x081b0388 _ZN14CGRouteSegmentC1Ev=0x0833b408 _ZN14CGRouteSegmentD1Ev=0x0833b30c _ZN15CGRouteTreeNodeC1ERK14CGRouteSegmenti=0x08d87884 _ZN21CGRouteTrailCollectorC1Ev=0x08d86b6c _ZN21CGRouteTrailCollectorD1Ev=0x08d6946c _ZN27CGRouteDestinationCollectorC1Ev=0x08d86bc8 _ZN27CGRouteDestinationCollectorD1Ev=0x08d6c838 _ZN23CGRouteUnexpandedFinderC1Ei=0x08d86234 _ZN23CGRouteUnexpandedFinderD1Ev=0x08d6b7e4 _ZN17CGRouteNodeFinderC1ERK11CGSegmentId=0x08d86188 _ZN17CGRouteNodeFinderD1Ev=0x08d68b90 _ZN21CGRouteDistanceFinderC1Ei=0x08d863e4 _ZN21CGRouteDistanceFinderD1Ev=0x08d6b804 _ZN30CGRouteActualDestinationFinderC1Ei=0x08d86274 _ZN30CGRouteActualDestinationFinderD1Ev=0x08d6b9d0 _ZN7CHBListIP15CGRouteTreeNodeEixEi=0x0805f3e4 _ZN7CHBListI11CGSegmentIdEixEi=0x08d36dc0 _ZN7CHBListI11CGSegmentIdE6removeEii=0x08d38cd0 _ZN24CGNavDevDetailGetCommandC1EP25CGNavDevDetailGetListener=0x08d8d7f0 _ZN24CGNavDevDetailGetCommandD1Ev=0x08d8d748 _ZN10CGRouteJobC1Ev=0x08d6934c _ZN7CHBListI24CGNavDevDetailGetCommandEixEi=0x08d69cd4 _ZN7CHBListI24CGNavDevDetailGetCommandE6appendERKS0_=0x08d6aea4 _ZN7CHBListI24CGNavDevDetailGetCommandE6removeEii=0x08d69d94 _ZN7CHBListI10CGRouteJobE6appendERKS0_=0x08d6b26c */
#include "CGNavDevRTv2SM.h"
#include "CHBTrace.h"

template <> void CHBList<CGNavDevDetailGetCommand>::remove(int first, int last);

enum { TRACE_DEBUG = 64 };

extern const CHBTraceInfo traceInfo __asm__("d_09d0f4d4");
extern const char s_updateNodeArrived[] __asm__("s_0983d42c");
extern const char s_nodeArrived[] __asm__("s_0983d44c");
extern const char s_newNodeData[] __asm__("s_0983d478");
extern const char s_getChildsArrived[] __asm__("s_0983d4cc");
extern const char s_subtreeArrived[] __asm__("s_0983d4ec");
extern const char s_addChildren[] __asm__("s_0983d524");
extern const char s_detailsArrived[] __asm__("s_0983d544");
extern const char s_getChildsError[] __asm__("s_0983d57c");
extern const char s_detailsError[] __asm__("s_0983d5a0");
extern const char s_getSpecialSegments[] __asm__("s_0983d874");
extern const char s_nextUserRequest[] __asm__("s_0983d8bc");
extern const char s_queuedRequest[] __asm__("s_0983d8e4");
extern const char s_noRequests[] __asm__("s_0983d914");
extern const char s_requestSegmentation[] __asm__("s_0983dc40");
extern const char s_requestExecuted[] __asm__("s_0983dc84");
extern const char s_requestQueued[] __asm__("s_0983dcb4");

enum { RESULT_OK, RESULT_NOT_AVAILABLE, RESULT_ERROR };
enum { PRIORITY_USER = 2 };

void CGNavDevRTv2SM::processUpdateNode(CGNavDevCommand &command)
{
    CHBTrace trace(&traceInfo);
    if (trace.isEnabled(TRACE_DEBUG))
        trace.debug(s_updateNodeArrived);
    CGRouteSegment segment;
    command.segment(segment);
    if (&command == &m_updateCommand) {
        if (trace.isEnabled(TRACE_DEBUG))
            trace.debug(s_nodeArrived, m_tree.segment().isExpandable());
        CHBString text;
        CGSegmentId id;
        static_cast<CGNavDevUpdateNodeCommand &>(command).id(id);
        CGRouteNodeFinder finder(id);
        m_tree.accept(finder);
        if (finder.m_isFound == 1) {
            if (trace.isEnabled(TRACE_DEBUG))
                trace.debug(s_newNodeData, finder.m_node->m_level, finder.m_node->id().toString(text).c_str());
            if (!segment.isExpandable()) {
                finder.m_node->clearChildren();
            } else if (!finder.m_node->segment().isExpandable()) {
                if (!m_updateCommand.m_isUrgent)
                    addJob(segment.m_id, JOB_SUBTREE, 0);
                informNewRouteCalculated(segment);
            }
            if (!finder.m_node->segment().isSameContent(segment)) {
                segment.setParentId(finder.m_node->segment().parentSegmentId());
                finder.m_node->segment() = segment;
                refreshLists(segment.nodeType(), segment.routeType());
            }
        }
    }
}

void CGNavDevRTv2SM::processGetChilds(CGNavDevDetailGetCommand &command)
{
    CHBTrace trace(&traceInfo);
    if (trace.isEnabled(TRACE_DEBUG))
        trace.debug(s_getChildsArrived);
    if (&command == &m_subtreeCommand) {
        if (trace.isEnabled(TRACE_DEBUG))
            trace.debug(s_subtreeArrived, m_subtreeCommand.m_segments.count());
        CGSegmentId id;
        command.id(id);
        CGRouteNodeFinder finder(id);
        m_tree.accept(finder);
        if (finder.m_isFound == 1) {
            if (trace.isEnabled(TRACE_DEBUG))
                trace.debug(s_addChildren);
            addChildren(m_subtreeCommand.m_segments, finder.m_node);
        }
    }
    if (&command == &m_detailCommand) {
        if (trace.isEnabled(TRACE_DEBUG))
            trace.debug(s_detailsArrived, m_detailCommand.m_segments.count());
        application()->onSegmentation(RESULT_OK, m_detailCommand.m_segments, command.kind(), command.handle());
    }
}

void CGNavDevRTv2SM::processGetChildsError(CGNavDevDetailGetCommand &command)
{
    CHBTrace trace(&traceInfo);
    if (trace.isEnabled(TRACE_DEBUG))
        trace.debug(s_getChildsError);
    if (&command == &m_detailCommand) {
        if (trace.isEnabled(TRACE_DEBUG))
            trace.debug(s_detailsError);
        application()->onSegmentation(RESULT_ERROR, m_detailCommand.m_segments, command.kind(), command.handle());
        handleNextUserRequest();
    }
}

void CGNavDevRTv2SM::getSpecialSegments()
{
    CHBTrace trace(&traceInfo);
    trace.error(s_getSpecialSegments);
    application()->onSpecialSegments(RESULT_NOT_AVAILABLE, CGNavAppAttributeK());
}

void CGNavDevRTv2SM::handleNextUserRequest()
{
    CHBTrace trace(&traceInfo);
    if (trace.isEnabled(TRACE_DEBUG))
        trace.debug(s_nextUserRequest);
    if (m_requests.count() > 0) {
        if (!m_detailCommand.m_isPending) {
            if (trace.isEnabled(TRACE_DEBUG))
                trace.debug(s_queuedRequest, m_requests[0].toString().c_str());
            m_detailCommand = m_requests[0];
            m_requests.remove(0, 0);
            application()->sendRouteCommand(m_detailCommand, PRIORITY_USER);
        }
    } else {
        if (trace.isEnabled(TRACE_DEBUG))
            trace.debug(s_noRequests);
    }
}

void CGNavDevRTv2SM::requestSegmentation(const CGRouteSegment &segment, int detail, const int &maximumSize,
                                         const int &maximumDistance, const int &kind, const int &handle)
{
    CHBTrace trace(&traceInfo);
    if (trace.isEnabled(TRACE_DEBUG))
        trace.debug(s_requestSegmentation, detail, maximumSize, maximumDistance, handle, segment.toString().c_str());
    selectAttributes(detail, segment.nodeType(), 1);
    CGNavDevDetailGetCommand command(this);
    command.setTarget(detail, segment.segmentId(), m_attributes, kind);
    command.setMaximum(maximumSize, maximumDistance);
    command.setHandle(handle);
    if (!m_detailCommand.m_isPending) {
        if (trace.isEnabled(TRACE_DEBUG))
            trace.debug(s_requestExecuted);
        m_detailCommand = command;
        application()->sendRouteCommand(m_detailCommand, PRIORITY_USER);
    } else {
        if (trace.isEnabled(TRACE_DEBUG))
            trace.debug(s_requestQueued);
        m_requests.append(command);
    }
}
