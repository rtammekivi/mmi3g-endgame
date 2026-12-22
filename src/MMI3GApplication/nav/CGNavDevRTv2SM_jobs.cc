/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav */
/* asmtree-syms: _Znwj=0x0807e738 _ZdlPv=0x0807e414 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringD1Ev=0x08077774 _ZN18CGNavAppAttributeKC1Ev=0x080fe408 _ZN18CGNavAppAttributeKD1Ev=0x080fe54c _ZN11CGSegmentIdC1Ev=0x081b030c _ZN11CGSegmentIdC1ERKS_=0x081b034c _ZN11CGSegmentIdD1Ev=0x081b0388 _ZN14CGRouteSegmentC1Ev=0x0833b408 _ZN14CGRouteSegmentD1Ev=0x0833b30c _ZN15CGRouteTreeNodeC1ERK14CGRouteSegmentPS_=0x08d87884 _ZN21CGRouteTrailCollectorC1Ev=0x08d86b6c _ZN21CGRouteTrailCollectorD1Ev=0x08d6946c _ZN27CGRouteDestinationCollectorC1Ev=0x08d86bc8 _ZN27CGRouteDestinationCollectorD1Ev=0x08d6c838 _ZN23CGRouteUnexpandedFinderC1Ei=0x08d86234 _ZN23CGRouteUnexpandedFinderD1Ev=0x08d6b7e4 _ZN17CGRouteNodeFinderC1ERK11CGSegmentId=0x08d86188 _ZN17CGRouteNodeFinderD1Ev=0x08d68b90 _ZN21CGRouteDistanceFinderC1Ei=0x08d863e4 _ZN21CGRouteDistanceFinderD1Ev=0x08d6b804 _ZN30CGRouteActualDestinationFinderC1Ei=0x08d86274 _ZN30CGRouteActualDestinationFinderD1Ev=0x08d6b9d0 _ZN7CHBListIP15CGRouteTreeNodeEixEi=0x0805f3e4 _ZN7CHBListI11CGSegmentIdEixEi=0x08d36dc0 _ZN7CHBListI11CGSegmentIdE6removeEii=0x08d38cd0 _ZN24CGNavDevDetailGetCommandC1EP25CGNavDevDetailGetListener=0x08d8d7f0 _ZN24CGNavDevDetailGetCommandD1Ev=0x08d8d748 _ZN10CGRouteJobC1Ev=0x08d6934c _ZN7CHBListI24CGNavDevDetailGetCommandEixEi=0x08d69cd4 _ZN7CHBListI24CGNavDevDetailGetCommandE6appendERKS0_=0x08d6aea4 _ZN7CHBListI24CGNavDevDetailGetCommandE6removeEii=0x08d69d94 _ZN7CHBListI10CGRouteJobE6appendERKS0_=0x08d6b26c _ZN16CGRouteCollectorC1Ev=0x08d86ba4 _ZN16CGRouteCollectorD1Ev=0x08d6943c _ZN27CGRouteAlternativeCollectorC1Ev=0x08d86b24 _ZN27CGRouteAlternativeCollectorD1Ev=0x08d6949c _ZN21CGRouteBlockCollectorC1Ev=0x08d86b48 _ZN21CGRouteBlockCollectorD1Ev=0x08d694cc _ZN24CGRoutePreviousCollectorC1Ev=0x08d86b00 _ZN24CGRoutePreviousCollectorD1Ev=0x08d694fc _ZN26CGRouteGuidedTourCollectorC1Ev=0x08d86ac8 _ZN26CGRouteGuidedTourCollectorD1Ev=0x08d6952c _ZN17CGRouteTreeDumperC1Ev=0x08d85e2c _ZN17CGRouteTreeDumperD1Ev=0x08d85e84 _ZN7CHBListI10CGRouteJobEixEi=0x08d69c9c _ZN7CHBListI10CGRouteJobE6removeEii=0x08d6a4a4 */
#include "CGNavDevRTv2SM.h"
#include "CHBTrace.h"

enum { TRACE_DEBUG = 64 };

extern const CHBTraceInfo traceInfo __asm__("d_09d0f4d4");
extern const char s_refreshLists[] __asm__("s_0983d714");
extern const char s_collectRoute[] __asm__("s_0983d728");
extern const char s_collectTrail[] __asm__("s_0983d73c");
extern const char s_trailsLoading[] __asm__("s_0983d750");
extern const char s_trailsNotExpandable[] __asm__("s_0983d76c");
extern const char s_trailsNotFound[] __asm__("s_0983d798");
extern const char s_collectAlternative[] __asm__("s_0983d7b0");
extern const char s_collectBlocks[] __asm__("s_0983d7c8");
extern const char s_collectPrevious[] __asm__("s_0983d7dc");
extern const char s_guidedTours[] __asm__("s_0983d7f0");
extern const char s_guidedToursLoading[] __asm__("s_0983d800");
extern const char s_guidedToursNotExpandable[] __asm__("s_0983d828");
extern const char s_guidedToursNotFound[] __asm__("s_0983d858");
extern const char s_nextJob[] __asm__("s_0983d9d4");
extern const char s_nextJobType[] __asm__("s_0983d9f4");
extern const char s_foundChange[] __asm__("s_0983da20");
extern const char s_nodeJobErased[] __asm__("s_0983da58");
extern const char s_updateNodeInUse[] __asm__("s_0983da90");
extern const char s_foundSubtree[] __asm__("s_0983dab4");
extern const char s_subtreeRefresh[] __asm__("s_0983daf8");
extern const char s_subtreeIgnored[] __asm__("s_0983db3c");
extern const char s_subtreeJobErased[] __asm__("s_0983db84");
extern const char s_updateSubtreeInUse[] __asm__("s_0983dbc8");
extern const char s_unknownJob[] __asm__("s_0983dbf0");
extern const char s_noJobs[] __asm__("s_0983dc2c");

enum { PRIORITY_USER = 2 };
enum { OPTION_BASIC_SEGMENTS = 1 };
enum { DETAIL_SUBTREE = 17 };

void CGNavDevRTv2SM::refreshLists(int nodeType, int routeType)
{
    CHBTrace trace(&traceInfo);
    if (trace.isEnabled(TRACE_DEBUG))
        trace.debug(s_refreshLists);
    if (trace.isEnabled(TRACE_DEBUG))
        trace.debug(s_collectRoute);
    CGRouteCollector route;
    m_tree.accept(route);
    application()->onRoute(route.m_segments);
    if (trace.isEnabled(TRACE_DEBUG))
        trace.debug(s_collectTrail);
    CGRouteTrailCollector trail;
    m_tree.accept(trail);
    if (trail.m_isFound == 1) {
        if (trail.m_isExpandable == 1) {
            if (trail.m_segments.count() > 0) {
                application()->onTrails(trail.m_segments);
            } else {
                if (trace.isEnabled(TRACE_DEBUG))
                    trace.debug(s_trailsLoading);
            }
        } else {
            if (trace.isEnabled(TRACE_DEBUG))
                trace.debug(s_trailsNotExpandable);
            application()->onTrails(trail.m_segments);
        }
    } else {
        if (trace.isEnabled(TRACE_DEBUG))
            trace.debug(s_trailsNotFound);
    }
    if (trace.isEnabled(TRACE_DEBUG))
        trace.debug(s_collectAlternative);
    CGRouteAlternativeCollector alternatives;
    m_tree.accept(alternatives);
    application()->onAlternatives(alternatives.m_segments);
    if (trace.isEnabled(TRACE_DEBUG))
        trace.debug(s_collectBlocks);
    CGRouteBlockCollector blocks;
    m_tree.accept(blocks);
    application()->onBlocks(blocks.m_segments);
    if (trace.isEnabled(TRACE_DEBUG))
        trace.debug(s_collectPrevious);
    CGRoutePreviousCollector previous;
    m_tree.accept(previous);
    application()->onPreviousRoute(previous.m_segments);
    if (trace.isEnabled(TRACE_DEBUG))
        trace.debug(s_guidedTours);
    CGRouteGuidedTourCollector tours;
    m_tree.accept(tours);
    if (tours.m_isFound == 1) {
        if (tours.m_isExpandable == 1) {
            if (tours.m_segments.count() > 0) {
                application()->onGuidedTours(tours.m_segments);
            } else {
                if (trace.isEnabled(TRACE_DEBUG))
                    trace.debug(s_guidedToursLoading);
            }
        } else {
            if (trace.isEnabled(TRACE_DEBUG))
                trace.debug(s_guidedToursNotExpandable);
            application()->onGuidedTours(tours.m_segments);
        }
    } else {
        if (trace.isEnabled(TRACE_DEBUG))
            trace.debug(s_guidedToursNotFound);
    }
}

void CGNavDevRTv2SM::handleNextJob()
{
    CHBTrace trace(&traceInfo);
    if (trace.isEnabled(TRACE_DEBUG))
        trace.debug(s_nextJob);
    CHBString text;
    if (m_jobs.count() > 0) {
        if (trace.isEnabled(TRACE_DEBUG))
            trace.debug(s_nextJobType, m_jobs[0].m_kind);
        if ((m_jobs[0].m_kind & JOB_NODE) > 0) {
            if (!m_updateCommand.m_isPending) {
                CGRouteNodeFinder finder(m_jobs[0].m_id);
                m_tree.accept(finder);
                if (finder.m_isFound == 1) {
                    if (trace.isEnabled(TRACE_DEBUG))
                        trace.debug(s_foundChange, finder.m_node->m_level, finder.m_node->id().toString(text).c_str());
                    selectAttributes(finder.m_node->m_level, finder.m_node->segment().nodeType(), 0);
                    const CGSegmentId &id = m_jobs[0].m_id;
                    int isUrgent = m_jobs[0].m_isUrgent;
                    m_updateCommand.setTarget(id, m_attributes, isUrgent);
                    application()->sendRouteCommand(m_updateCommand, PRIORITY_USER);
                    m_jobs.remove(0, 0);
                } else {
                    if (trace.isEnabled(TRACE_DEBUG))
                        trace.debug(s_nodeJobErased, m_jobs[0].m_id.toString(text).c_str());
                    m_jobs.remove(0, 0);
                    handleNextJob();
                    return;
                }
            } else {
                if (trace.isEnabled(TRACE_DEBUG))
                    trace.debug(s_updateNodeInUse);
            }
        } else if ((m_jobs[0].m_kind & JOB_SUBTREE) > 0) {
            if (!m_subtreeCommand.m_isPending) {
                CGRouteNodeFinder finder(m_jobs[0].m_id);
                m_tree.accept(finder);
                if (finder.m_isFound == 1) {
                    if (finder.m_node->m_level <= 0) {
                        if (trace.isEnabled(TRACE_DEBUG))
                            trace.debug(s_foundSubtree, finder.m_node->m_level, finder.m_node->id().toString(text).c_str());
                        selectAttributes(finder.m_node->m_level + 1, finder.m_node->segment().nodeType(), 0);
                        m_subtreeCommand.setTarget(DETAIL_SUBTREE, finder.m_node->id(), m_attributes, 0);
                        application()->sendRouteCommand(m_subtreeCommand, PRIORITY_USER);
                        m_jobs.remove(0, 0);
                    } else {
                        if (finder.m_node->m_level == 1) {
                            if (trace.isEnabled(TRACE_DEBUG))
                                trace.debug(s_subtreeRefresh, finder.m_node->m_level,
                                            finder.m_node->id().toString(text).c_str());
                            refreshLists(finder.m_node->segment().nodeType(), finder.m_node->segment().routeType());
                        } else {
                            if (trace.isEnabled(TRACE_DEBUG))
                                trace.debug(s_subtreeIgnored, finder.m_node->m_level,
                                            finder.m_node->id().toString(text).c_str());
                        }
                        m_jobs.remove(0, 0);
                        handleNextJob();
                    }
                } else {
                    if (trace.isEnabled(TRACE_DEBUG))
                        trace.debug(s_subtreeJobErased, m_jobs[0].m_id.toString(text).c_str());
                    m_jobs.remove(0, 0);
                    handleNextJob();
                    return;
                }
            } else {
                if (trace.isEnabled(TRACE_DEBUG))
                    trace.debug(s_updateSubtreeInUse);
            }
        } else {
            trace.warning(s_unknownJob, m_jobs[0].m_kind);
            m_jobs.remove(0, 0);
            handleNextJob();
            return;
        }
    } else {
        if (trace.isEnabled(TRACE_DEBUG))
            trace.debug(s_noJobs);
        CGRouteTreeDumper dumper;
        m_tree.accept(dumper);
    }
}

static inline int isSegmentDetail(int detail)
{
    return (detail >= 64 && detail <= 66) || detail == 70;
}

static inline int isLaneDetail(int detail)
{
    return detail == 66 || detail == 70;
}

static inline int isRequestedTourDetail(int detail, int isRequested)
{
    return detail == 71 && isRequested == 1;
}

void CGNavDevRTv2SM::selectAttributes(int detail, int nodeType, int isRequested)
{
    m_attributes.clear();
    m_attributes.append(25);
    m_attributes.append(10);
    if (detail > 0 || detail == 0) {
        m_attributes.append(33);
        m_attributes.append(13);
        m_attributes.append(128);
    }
    if (detail > 0) {
        m_attributes.append(140);
        m_attributes.append(15);
        m_attributes.append(1);
        m_attributes.append(2);
        m_attributes.append(32);
        m_attributes.append(20);
        m_attributes.append(21);
        m_attributes.append(9);
        m_attributes.append(45);
    }
    if (detail == 1) {
        m_attributes.append(37);
        m_attributes.append(38);
        m_attributes.append(42);
        m_attributes.append(14);
        if (nodeType == 10) {
            m_attributes.append(146);
            if (isRequested == 1) {
                m_attributes.append(145);
                m_attributes.append(147);
                m_attributes.append(148);
                m_attributes.append(149);
            }
        }
    }
    if (isSegmentDetail(detail)) {
        m_attributes.append(35);
        m_attributes.append(132);
        m_attributes.append(133);
        if (!(m_options & OPTION_BASIC_SEGMENTS))
            m_attributes.append(3);
        if ((m_options & OPTION_BASIC_SEGMENTS) > 0)
            m_attributes.append(36);
    }
    if (isLaneDetail(detail))
        m_attributes.append(11);
    if (detail == 69)
        m_attributes.append(44);
    if (isRequestedTourDetail(detail, isRequested)) {
        m_attributes.append(6);
        m_attributes.append(142);
        m_attributes.append(150);
        m_attributes.append(151);
        m_attributes.append(152);
        m_attributes.append(153);
    }
    if (detail == 67) {
        m_attributes.append(132);
        m_attributes.append(133);
        if (!(m_options & OPTION_BASIC_SEGMENTS))
            m_attributes.append(4);
        if ((m_options & OPTION_BASIC_SEGMENTS) > 0)
            m_attributes.append(36);
        m_attributes.append(19);
    }
}
