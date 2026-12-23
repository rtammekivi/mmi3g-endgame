/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav */
/* asmtree-syms: _ZN12CGNavDevRTSM8onStatusERK13CGNavDevEvent=0x08d6e654 _Znwj=0x0807e738 _ZdlPv=0x0807e414 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringD1Ev=0x08077774 _ZN18CGNavAppAttributeKC1Ev=0x080fe408 _ZN18CGNavAppAttributeKD1Ev=0x080fe54c _ZN11CGSegmentIdC1Ev=0x081b030c _ZN11CGSegmentIdC1ERKS_=0x081b034c _ZN11CGSegmentIdD1Ev=0x081b0388 _ZN14CGRouteSegmentC1Ev=0x0833b408 _ZN14CGRouteSegmentD1Ev=0x0833b30c _ZN15CGRouteTreeNodeC1ERK14CGRouteSegmenti=0x08d87884 _ZN21CGRouteTrailCollectorC1Ev=0x08d86b6c _ZN21CGRouteTrailCollectorD1Ev=0x08d6946c _ZN27CGRouteDestinationCollectorC1Ev=0x08d86bc8 _ZN27CGRouteDestinationCollectorD1Ev=0x08d6c838 _ZN23CGRouteUnexpandedFinderC1Ei=0x08d86234 _ZN23CGRouteUnexpandedFinderD1Ev=0x08d6b7e4 _ZN17CGRouteNodeFinderC1ERK11CGSegmentId=0x08d86188 _ZN17CGRouteNodeFinderD1Ev=0x08d68b90 _ZN21CGRouteDistanceFinderC1Ei=0x08d863e4 _ZN21CGRouteDistanceFinderD1Ev=0x08d6b804 _ZN30CGRouteActualDestinationFinderC1Ei=0x08d86274 _ZN30CGRouteActualDestinationFinderD1Ev=0x08d6b9d0 _ZN7CHBListIP15CGRouteTreeNodeEixEi=0x0805f3e4 _ZN7CHBListIP15CGRouteTreeNodeE6removeEii=0x080772e0 _ZN7CHBListI11CGSegmentIdEixEi=0x08d36dc0 _ZN7CHBListI11CGSegmentIdE6removeEii=0x08d38cd0 _ZN13CGCoordinatesC1ERKiS1_=0x080c0750 _ZN13CGCoordinatesD1Ev=0x0834043a _ZN17CGRouteLevel3ListC1Ev=0x08d85154 _ZN16CGRouteLevelListC1Ei=0x08d85424 _ZN19CGRouteLevel3FinderC1Ev=0x08d86294 _ZN19CGRouteLevel3FinderD1Ev=0x08d6b6cc _ZN18CGRouteLevelFinderC1Ei=0x08d8632c _ZN18CGRouteLevelFinderD1Ev=0x08d6b6ac _ZN15CGRouteTreeNodeD1Ev=0x08d878cc _ZN23CGRouteSectionCollectorC1Ev=0x08d86aa4 _ZN23CGRouteSectionCollectorD1Ev=0x08d6cc78 _ZN22CGRouteStreetCollectorC1Ei=0x08d86a6c _ZN22CGRouteStreetCollectorD1Ev=0x08d6cca8 _ZN21CGRouteUnloadedFinderC1Ei=0x08d86254 _ZN21CGRouteUnloadedFinderD1Ev=0x08d6b7c4 _ZN17CGRouteTreeDumperC1Ev=0x08d85e2c _ZN17CGRouteTreeDumperD1Ev=0x08d85e84 */
#include "CGNavDevRTSM_lists.h"
#include "CHBTrace.h"

enum { TRACE_DEBUG = 64 };

extern const CHBTraceInfo traceInfo __asm__("d_09d0f4ec");
extern const char s_navigationReady[] __asm__("s_0983e668");
extern const char s_getRootNode[] __asm__("s_0983e68c");
extern const char s_rootNode[] __asm__("s_0983e6b4");
extern const char s_updateRootNode[] __asm__("s_0983e6e0");
extern const char s_level0[] __asm__("s_0983e710");
extern const char s_level3[] __asm__("s_0983e73c");
extern const char s_moreLevel3[] __asm__("s_0983e768");
extern const char s_level4[] __asm__("s_0983e790");
extern const char s_moreLevel4[] __asm__("s_0983e7bc");
extern const char s_specialList[] __asm__("s_0983e7e4");
extern const char s_moreSpecialList[] __asm__("s_0983e814");
extern const char s_updateNode[] __asm__("s_0983e83c");
extern const char s_unexpectedLevel[] __asm__("s_0983e868");
extern const char s_getUpdatedNode[] __asm__("s_0983e890");
extern const char s_newRouteSection[] __asm__("s_0983e8bc");
extern const char s_missingRoot[] __asm__("s_0983df68");
extern const char s_unexpectedEvent[] __asm__("s_0983e8dc");

enum {
    FUNCTION_OPERATION_STATE = 0x23c,
    FUNCTION_DISTANCE_TO_DESTINATION = 0xf67,
    FUNCTION_ROUTE_SECTIONS = 0xf70,
    FUNCTION_ROUTE_SECTION_CHANGED = 0xf71,
    FUNCTION_NEW_ROUTE_SECTION = 0xf72
};
enum { OPERATION_STATE_RUNNING = 2 };

void CGNavDevRTSM::onStatus(const CGNavDevEvent &event)
{
    CHBTrace trace(&traceInfo);
    const CGNavDevEventMessage &message = event.m_message;
    const unsigned short &function = message.m_function;
    if (function == FUNCTION_OPERATION_STATE) {
        if ((short)application()->most().m_navigation->operationState()->state().value() == OPERATION_STATE_RUNNING) {
            if (trace.isEnabled(TRACE_DEBUG))
                trace.debug(s_navigationReady);
            registerFunction(FUNCTION_DISTANCE_TO_DESTINATION, 0);
            m_isOperable = 1;
            unregisterFunction(FUNCTION_OPERATION_STATE);
            if (trace.isEnabled(TRACE_DEBUG))
                trace.debug(s_getRootNode);
            setState(STATE_GET_ROOT_NODE);
            requestSections(-1, &m_root, 0, 0, 0, 0, 0);
        }
        return;
    }
    if (!m_isOperable)
        return;
    if (function == FUNCTION_DISTANCE_TO_DESTINATION) {
        onDistanceToDestination();
        return;
    }
    if (function == FUNCTION_ROUTE_SECTIONS && state() == STATE_GET_ROOT_NODE) {
        if (trace.isEnabled(TRACE_DEBUG))
            trace.debug(s_rootNode);
        if (isExpectedSession(message.m_value & 0xffff)) {
            receiveRootNode();
            setState(STATE_ROOT_NODE_AVAILABLE);
            if (m_root.isExpandable() == 1) {
                requestSections(0, &m_root, 1, 0, 0, 0, 0);
                setState(STATE_GET_LEVEL0);
            }
        }
        return;
    }
    if (function == FUNCTION_ROUTE_SECTIONS && state() == STATE_UPDATE_ROOT_NODE) {
        if (trace.isEnabled(TRACE_DEBUG))
            trace.debug(s_updateRootNode);
        if (isExpectedSession(message.m_value & 0xffff)) {
            receiveRootNode();
            setState(STATE_ROOT_NODE_AVAILABLE);
            if (m_root.isExpandable() == 1) {
                requestSections(0, &m_root, 1, 0, 0, 0, 0);
                setState(STATE_GET_LEVEL0);
            }
        }
        return;
    }
    if (function == FUNCTION_ROUTE_SECTIONS && state() == STATE_GET_LEVEL0) {
        if (trace.isEnabled(TRACE_DEBUG))
            trace.debug(s_level0);
        if (isExpectedSession(message.m_value & 0xffff)) {
            receiveLevel0();
            setState(STATE_LEVEL0_AVAILABLE);
            CGRouteUnloadedFinder trails(0);
            m_root.accept(trails);
            if (trails.m_isFound == 1) {
                requestSections(1, trails.m_node, 1, 0, 0, 0, 0);
                m_trailsId = trails.m_node->id();
                setState(STATE_GET_TRAILS);
            } else {
                CGNavAppAttributeK segments;
                application()->onTrails(segments);
                CGRouteUnexpandedFinder finder(0);
                m_root.accept(finder);
                if (finder.m_isFound == 1) {
                    finder.m_node->clearChildren();
                    requestSections(1, finder.m_node, 1, 0, 0, 0, 0);
                    m_trailId = finder.m_node->id();
                    setState(STATE_GET_LEVEL1);
                }
            }
        }
        return;
    }
    if (function == FUNCTION_ROUTE_SECTIONS && state() == STATE_GET_LEVEL1) {
        if (isExpectedSession(message.m_value & 0xffff))
            onRouteSections();
        return;
    }
    if (function == FUNCTION_ROUTE_SECTIONS && state() == STATE_GET_TRAILS) {
        if (isExpectedSession(message.m_value & 0xffff))
            onTrailSections();
        return;
    }
    if (function == FUNCTION_ROUTE_SECTIONS && state() == STATE_GET_LEVEL3) {
        if (trace.isEnabled(TRACE_DEBUG))
            trace.debug(s_level3);
        if (isExpectedSession(message.m_value & 0xffff)) {
            if (receiveLevel3()) {
                CGRouteTreeNode *node = findNode(m_listId);
                CGRouteLevel3Finder finder;
                if (node)
                    node->traverse(finder);
                if (finder.m_isFinished) {
                    if (trace.isEnabled(TRACE_DEBUG))
                        trace.debug(s_moreLevel3);
                    CGRouteTreeNode *last = finder.m_node->at(finder.m_node->m_children.count() - 1);
                    requestSections(3, last, 0, 0, 0, 0, 0);
                }
            } else {
                setState(STATE_LEVEL3_AVAILABLE);
                CGRouteSectionCollector collector;
                m_root.accept(collector);
                application()->onSections(collector.m_segments);
                if (!updateNextNode()) {
                    sendStreetSegments();
                    sendSpecialSegments();
                }
            }
        }
        return;
    }
    if (function == FUNCTION_ROUTE_SECTIONS && state() == STATE_GET_LEVEL4) {
        if (trace.isEnabled(TRACE_DEBUG))
            trace.debug(s_level4);
        if (isExpectedSession(message.m_value & 0xffff)) {
            if (receiveLevel4()) {
                CGRouteTreeNode *node = findNode(m_listId);
                CGRouteLevelFinder finder(4);
                if (node)
                    node->traverse(finder);
                if (finder.m_isFinished) {
                    if (trace.isEnabled(TRACE_DEBUG))
                        trace.debug(s_moreLevel4);
                    if (!m_streetMaximumDistance) {
                        CGRouteTreeNode *last = finder.m_node->at(finder.m_node->m_children.count() - 1);
                        requestSections(4, last, 0, 0, 0, 1, 0);
                    } else {
                        CGRouteTreeNode *last = finder.m_node->at(finder.m_node->m_children.count() - 1);
                        requestSections(4, last, 0, 0, 0, 0, 0);
                    }
                }
            } else {
                setState(STATE_LEVEL4_AVAILABLE);
                m_streetRequest = REQUEST_NONE;
                CGRouteStreetCollector collector(4);
                m_root.accept(collector);
                application()->onStreetSegments(collector.m_segments);
                if (!updateNextNode()) {
                    sendSpecialSegments();
                }
            }
        }
        return;
    }
    if (function == FUNCTION_ROUTE_SECTIONS && state() == STATE_GET_SPECIAL_LIST) {
        if (trace.isEnabled(TRACE_DEBUG))
            trace.debug(s_specialList);
        if (isExpectedSession(message.m_value & 0xffff)) {
            if (receiveSpecialList()) {
                if (trace.isEnabled(TRACE_DEBUG))
                    trace.debug(s_moreSpecialList);
                if (!m_specialMaximumDistance) {
                    if (m_specialNode.m_children.count() > 0)
                        requestSections(m_specialLevel, m_specialNode.at(m_specialNode.m_children.count() - 1), 0, 0, 0, 0, 0);
                } else {
                    if (m_specialNode.m_children.count() > 0)
                        requestSections(m_specialLevel, m_specialNode.at(m_specialNode.m_children.count() - 1), 0, 0, 0, 0, 0);
                }
            } else {
                setState(m_specialReturnState);
                m_specialRequest = REQUEST_NONE;
                CGNavAppAttributeK segments;
                for (int i = 0; i < m_specialNode.m_children.count(); i++)
                    segments.append(m_specialNode.m_children[i]->segment());
                application()->onSpecialSegments(0, segments);
                if (!updateNextNode()) {
                    sendStreetSegments();
                    sendSpecialSegments();
                }
            }
        }
        return;
    }
    if (function == FUNCTION_ROUTE_SECTIONS && state() == STATE_UPDATE_NODE) {
        if (trace.isEnabled(TRACE_DEBUG))
            trace.debug(s_updateNode);
        if (isExpectedSession(message.m_value & 0xffff)) {
            CGRouteTreeDumper dumper;
            m_root.accept(dumper);
            int isLevel3Kept = 0;
            if (receiveUpdateNode()) {
                int isRequested = 1;
                CGRouteTreeNode *node = findNode(m_updateId);
                if (node) {
                    switch (node->childLevel()) {
                    case 0:
                        setState(STATE_GET_LEVEL0);
                        break;
                    case 1:
                        if (node->m_segment.m_nodeType == 6) {
                            m_trailsId = m_updateId;
                            setState(STATE_GET_TRAILS);
                        } else {
                            setState(STATE_GET_LEVEL1);
                        }
                        break;
                    case 3:
                        if (!m_areStreetsRequested) {
                            setState(STATE_GET_LEVEL3);
                        } else {
                            isLevel3Kept = 1;
                            isRequested = 0;
                        }
                        sendNewRouteArrived();
                        break;
                    default:
                        trace.warning(s_unexpectedLevel, node->childLevel());
                        setState(STATE_IDLE);
                        isRequested = 0;
                        break;
                    }
                    if (isRequested == 1) {
                        if (trace.isEnabled(TRACE_DEBUG))
                            trace.debug(s_getUpdatedNode, node->m_level);
                        node->clearChildren();
                        requestSections(node->childLevel(), node, 1, 0, 0, 0, 0);
                    }
                }
            } else {
                setState(STATE_LEVEL3_AVAILABLE);
                if (!updateNextNode()) {
                    sendStreetSegments();
                    sendSpecialSegments();
                }
            }
            if (isLevel3Kept == 1) {
                setState(STATE_LEVEL3_AVAILABLE);
                if (!updateNextNode()) {
                    sendStreetSegments();
                    sendSpecialSegments();
                }
            }
            m_root.accept(dumper);
        }
        return;
    }
    if (function == FUNCTION_ROUTE_SECTION_CHANGED) {
        onNewRouteSection();
        return;
    }
    if (function == FUNCTION_NEW_ROUTE_SECTION) {
        if (trace.isEnabled(TRACE_DEBUG))
            trace.debug(s_newRouteSection);
        if (state() <= STATE_GET_ROOT_NODE) {
            if (trace.isEnabled(TRACE_DEBUG))
                trace.debug(s_missingRoot);
            return;
        }
        onRouteSectionChanged();
        return;
    }
    const char *name = mostFunctionName(function);
    int functionId = function;
    trace.warning(s_unexpectedEvent, name, functionId, stateText().c_str());
}
