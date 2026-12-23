/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav */
/* asmtree-syms: _Znwj=0x0807e738 _ZdlPv=0x0807e414 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringD1Ev=0x08077774 _ZN18CGNavAppAttributeKC1Ev=0x080fe408 _ZN18CGNavAppAttributeKD1Ev=0x080fe54c _ZN11CGSegmentIdC1Ev=0x081b030c _ZN11CGSegmentIdC1ERKS_=0x081b034c _ZN11CGSegmentIdD1Ev=0x081b0388 _ZN14CGRouteSegmentC1Ev=0x0833b408 _ZN14CGRouteSegmentD1Ev=0x0833b30c _ZN15CGRouteTreeNodeC1ERK14CGRouteSegmenti=0x08d87884 _ZN21CGRouteTrailCollectorC1Ev=0x08d86b6c _ZN21CGRouteTrailCollectorD1Ev=0x08d6946c _ZN27CGRouteDestinationCollectorC1Ev=0x08d86bc8 _ZN27CGRouteDestinationCollectorD1Ev=0x08d6c838 _ZN23CGRouteUnexpandedFinderC1Ei=0x08d86234 _ZN23CGRouteUnexpandedFinderD1Ev=0x08d6b7e4 _ZN17CGRouteNodeFinderC1ERK11CGSegmentId=0x08d86188 _ZN17CGRouteNodeFinderD1Ev=0x08d68b90 _ZN21CGRouteDistanceFinderC1Ei=0x08d863e4 _ZN21CGRouteDistanceFinderD1Ev=0x08d6b804 _ZN30CGRouteActualDestinationFinderC1Ei=0x08d86274 _ZN30CGRouteActualDestinationFinderD1Ev=0x08d6b9d0 _ZN7CHBListIP15CGRouteTreeNodeEixEi=0x0805f3e4 _ZN7CHBListI11CGSegmentIdEixEi=0x08d36dc0 _ZN7CHBListI11CGSegmentIdE6removeEii=0x08d38cd0 _ZN24CGNavDevDetailGetCommandC1EP25CGNavDevDetailGetListener=0x08d8d7f0 _ZN24CGNavDevDetailGetCommandD1Ev=0x08d8d748 _ZN10CGRouteJobC1Ev=0x08d6934c _ZN7CHBListI24CGNavDevDetailGetCommandEixEi=0x08d69cd4 _ZN7CHBListI24CGNavDevDetailGetCommandE6appendERKS0_=0x08d6aea4 _ZN7CHBListI24CGNavDevDetailGetCommandE6removeEii=0x08d69d94 _ZN7CHBListI10CGRouteJobE6appendERKS0_=0x08d6b26c */
#include "CGNavDevRTv2SM.h"
#include "CHBTrace.h"

enum { TRACE_DEBUG = 64 };

extern const CHBTraceInfo traceInfo __asm__("d_09d0f4d4");
extern const char s_initVariables[] __asm__("s_0983d328");
extern const char s_fullyOperable[] __asm__("s_0983d378");
extern const char s_receivedFullyOperable[] __asm__("s_0983d3a0");
extern const char s_routeSectionChanged[] __asm__("s_0983d3c8");
extern const char s_notProcessed[] __asm__("s_0983d3ec");
extern const char s_processChanged[] __asm__("s_0983d5d8");
extern const char s_updateNode[] __asm__("s_0983d600");
extern const char s_updateSubtree[] __asm__("s_0983d630");
extern const char s_deleteNode[] __asm__("s_0983d660");
extern const char s_removeChild[] __asm__("s_0983d69c");
extern const char s_newRouteCalculated[] __asm__("s_0983d6bc");
extern const char s_sendNewRoute[] __asm__("s_0983d6e0");
extern const char s_addJob[] __asm__("s_0983dce4");

enum { FUNCTION_OPERATION_STATE = 572, FUNCTION_ROUTE_SECTION_CHANGED = 3954 };
enum { OPERATION_STATE_FULLY_OPERABLE = 2 };

void CGNavDevRTv2SM::initVariables()
{
    CHBTrace trace(&traceInfo);
    if (trace.isEnabled(TRACE_DEBUG))
        trace.debug(s_initVariables);
    m_tree.clear();
    m_isOperable = 0;
    registerFunction(FUNCTION_ROUTE_SECTION_CHANGED, 0);
    registerFunction(FUNCTION_OPERATION_STATE, 0);
}

void CGNavDevRTv2SM::onStatus(const CGNavDevEvent &event)
{
    CHBTrace trace(&traceInfo);
    unsigned short function = event.m_message.m_function;
    if (function == FUNCTION_OPERATION_STATE) {
        short state = application()->m_most.m_navigation->operationState()->state().value();
        if (state == OPERATION_STATE_FULLY_OPERABLE) {
            if (trace.isEnabled(TRACE_DEBUG))
                trace.debug(s_fullyOperable);
            m_isOperable = 1;
            unregisterFunction(function);
            if (trace.isEnabled(TRACE_DEBUG))
                trace.debug(s_receivedFullyOperable);
            addJob(m_tree.m_segment.m_id, JOB_NODE, 0);
        }
        return;
    }
    if (!m_isOperable)
        return;
    if (function == FUNCTION_ROUTE_SECTION_CHANGED) {
        if (trace.isEnabled(TRACE_DEBUG))
            trace.debug(s_routeSectionChanged);
        onRouteSectionChanged();
        return;
    }
    const char *name = mostFunctionName(function);
    int functionId = event.m_message.m_function;
    trace.warning(s_notProcessed, name, functionId, stateText().c_str());
}

void CGNavDevRTv2SM::onRouteSectionChanged()
{
    CHBTrace trace(&traceInfo);
    if (trace.isEnabled(TRACE_DEBUG))
        trace.debug(s_processChanged);
    CGSegmentId id;
    int flags = 0;
    int index = 0;
    CHBString text;
    application()->most().m_routeSections.changedSection(index, id, flags);
    if ((flags & JOB_NODE) > 0) {
        if (trace.isEnabled(TRACE_DEBUG))
            trace.debug(s_updateNode);
        if ((flags & JOB_SUBTREE) > 0)
            addJob(id, JOB_NODE, 1);
        else
            addJob(id, JOB_NODE, 0);
    }
    if ((flags & JOB_SUBTREE) > 0) {
        if (trace.isEnabled(TRACE_DEBUG))
            trace.debug(s_updateSubtree);
        addJob(id, JOB_SUBTREE, 0);
    }
    if ((flags & JOB_DELETE) > 0) {
        CGRouteNodeFinder finder(id);
        m_tree.accept(finder);
        if (finder.m_isFound == 1) {
            if (trace.isEnabled(TRACE_DEBUG))
                trace.debug(s_deleteNode, finder.m_node->m_level, finder.m_node->id().toString(text).c_str());
            if (finder.m_node->m_parent) {
                if (trace.isEnabled(TRACE_DEBUG))
                    trace.debug(s_removeChild);
                finder.m_node->m_parent->removeChild(finder.m_node);
                refreshLists(0, 0);
            }
        }
    }
}

void CGNavDevRTv2SM::informNewRouteCalculated(const CGRouteSegment &segment)
{
    CHBTrace trace(&traceInfo);
    if (trace.isEnabled(TRACE_DEBUG))
        trace.debug(s_newRouteCalculated, segment.toString().c_str());
    if (segment.nodeType() == 5 && (segment.isCalculatedRoute() || segment.routeType() == 5 || segment.routeType() == 4)) {
        if (trace.isEnabled(TRACE_DEBUG))
            trace.debug(s_sendNewRoute);
        sendNewRouteArrived();
    }
}

void CGNavDevRTv2SM::addJob(CGSegmentId id, int kind, int isUrgent)
{
    CHBTrace trace(&traceInfo);
    CHBString text;
    if (trace.isEnabled(TRACE_DEBUG))
        trace.debug(s_addJob, id.toString(text).c_str());
    CGRouteJob job;
    job.m_id = id;
    job.m_kind = kind;
    job.m_isUrgent = isUrgent;
    m_jobs.append(job);
    handleNextJob();
}
