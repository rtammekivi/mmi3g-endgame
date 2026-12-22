/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -fno-optimize-sibling-calls -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav */
/* asmtree-syms: _ZN18CGNavRTFindCurrent5visitEP11CGNavRTNode=0x08d86450 _ZN18CGNavRTFindSegment5visitEP11CGNavRTNode=0x08d867c0 _ZN19CGNavRTFindDistance11visitLevel3EP11CGNavRTNode=0x08d86cb4 _ZN19CGNavRTFindDistance11visitLevelXEP11CGNavRTNode=0x08d86bec _ZN21CGNavRTFindLevelXList11visitLevelXEP11CGNavRTNode=0x08d8634c _ZN27CGNavRTFindExpandableTrails5visitEP11CGNavRTNode=0x08d86574 _ZN28CGNavRTFindExpandableCurrent5visitEP11CGNavRTNode=0x08d86694 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringD1Ev=0x08077774 */
#include "CGNavRTVisitors.h"

extern const char s_foundFirstLevelRouteRTRH[] __asm__("s_098457e8");
extern const char s_currentLExpCh[] __asm__("s_09845848");
extern const char s_foundCurrentInLevelExpRTRHS[] __asm__("s_09845868");
extern const char s_trailExpandableLExpCh[] __asm__("s_09845908");
extern const char s_foundTrailSetInLevelExpRTRHS[] __asm__("s_09845930");
extern const char s_currentExpandableLExpCh[] __asm__("s_09845968");
extern const char s_foundCurrentExpInLevelExpRTRHS[] __asm__("s_098458d0");
extern const char s_foundInH[] __asm__("s_09845994");
extern const char s_searchSidHCh[] __asm__("s_098459a4");
extern const CHBTraceInfo traceRTVisitorSearch __asm__("d_09d0f728");

int CGNavRTFindLevelXList::visitLevelX(CGNavRTNode *list)
{
    CHBTrace trace(&traceRTVisitorSearch);
    if (list->m_level == m_level) {
        m_isFound = 1;
        m_node = list;
        CHBString text;
        if (trace.isEnabled(64))
            trace.debug(s_foundFirstLevelRouteRTRH, m_level, list->routeType(), list->m_segment.m_routeHandle);
        return 0;
    }
    return 1;
}

int CGNavRTFindCurrent::visit(CGNavRTNode *node)
{
    CHBTrace trace(&traceRTVisitorSearch);
    CHBString text;
    if (trace.isEnabled(64))
        trace.debug(s_currentLExpCh, node->m_level, node->isExpandable(), node->childCount(), node->m_segment.toString().c_str());
    if (node->m_level == m_level) {
        if (node->m_segment.m_routeType == 1 || node->m_level == 0) {
            m_isFound = 1;
            m_node = node;
            CHBString id;
            if (trace.isEnabled(64))
                trace.debug(s_foundCurrentInLevelExpRTRHS, m_level, node->isExpandable(), node->m_segment.m_routeType, node->m_segment.m_routeHandle, node->segmentId().toString(id).c_str());
            return 0;
        }
        m_index++;
    }
    return 1;
}

int CGNavRTFindExpandableTrails::visit(CGNavRTNode *node)
{
    CHBTrace trace(&traceRTVisitorSearch);
    CHBString text;
    if (trace.isEnabled(64))
        trace.debug(s_trailExpandableLExpCh, node->m_level, node->isExpandable(), node->childCount(), node->m_segment.toString().c_str());
    if (node->m_level == m_level && node->m_segment.m_isExpandable == 1 && node->m_segment.m_nodeType == 6) {
        m_isFound = 1;
        m_node = node;
        CHBString id;
        if (trace.isEnabled(64))
            trace.debug(s_foundTrailSetInLevelExpRTRHS, m_level, node->isExpandable(), node->m_segment.m_routeType, node->m_segment.m_routeHandle, node->segmentId().toString(id).c_str());
        return 0;
    }
    return 1;
}

int CGNavRTFindExpandableCurrent::visit(CGNavRTNode *node)
{
    CHBTrace trace(&traceRTVisitorSearch);
    CHBString text;
    if (trace.isEnabled(64))
        trace.debug(s_currentExpandableLExpCh, node->m_level, node->isExpandable(), node->childCount(), node->m_segment.toString().c_str());
    if (node->m_level == m_level && node->m_segment.m_isExpandable == 1 && (node->m_segment.m_routeType == 1 || node->m_segment.m_nodeType == 5 || node->m_level == 0)) {
        m_isFound = 1;
        m_node = node;
        CHBString id;
        if (trace.isEnabled(64))
            trace.debug(s_foundCurrentExpInLevelExpRTRHS, m_level, node->isExpandable(), node->m_segment.m_routeType, node->m_segment.m_routeHandle, node->segmentId().toString(id).c_str());
        return 0;
    }
    return 1;
}

int CGNavRTFindSegment::visit(CGNavRTNode *node)
{
    CHBTrace trace(&traceRTVisitorSearch);
    if (node->segmentId() == m_segmentId) {
        m_isFound = 1;
        m_node = node;
        m_foundDepth = m_depth;
        if (trace.isEnabled(64))
            trace.debug(s_foundInH, m_foundDepth);
        return 0;
    }
    CHBString text;
    if (trace.isEnabled(64))
        trace.debug(s_searchSidHCh, m_segmentId.toString(text).c_str(), m_depth, node->childCount(), node->m_segment.toString().c_str());
    return 1;
}

int CGNavRTFindDistance::visitLevelX(CGNavRTNode *list)
{
    CHBTrace trace(&traceRTVisitorSearch);
    if (list->m_parent->m_segment.m_routeType == 1 && list->m_level == 4) {
        for (int i = 0; i < list->childCount(); i++) {
            if (m_distance <= list->child(i)->m_segment.m_distance && m_distance > list->child(i)->m_segment.m_remainingDistance) {
                m_isFound = 1;
                m_level4Index += i;
                m_level4Node = list->child(i);
            }
        }
    }
    if (list->m_parent->m_segment.m_routeType == 5)
        m_level4Index += list->childCount();
    return 1;
}

int CGNavRTFindDistance::visitLevel3(CGNavRTNode *list)
{
    CHBTrace trace(&traceRTVisitorSearch);
    if (list->m_parent->m_segment.m_routeType == 1) {
        for (int i = 0; i < list->childCount(); i++) {
            if (m_distance <= list->child(i)->m_segment.m_distance && m_distance > list->child(i)->m_segment.m_remainingDistance) {
                m_isFound = 1;
                m_level3Index += i;
                m_level3Node = list->child(i);
            }
        }
    }
    if (list->m_parent->m_segment.m_routeType == 5)
        m_level3Index += list->childCount();
    return 1;
}
