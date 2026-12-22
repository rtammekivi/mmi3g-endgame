/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -fno-optimize-sibling-calls -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav */
/* asmtree-syms: _ZN18CGNavRTCollectWays5visitEP11CGNavRTNode=0x08d87354 _ZN20CGNavRTCollectBlocks5visitEP11CGNavRTNode=0x08d871a4 _ZN20CGNavRTCollectRoutes5visitEP11CGNavRTNode=0x08d873c8 _ZN20CGNavRTCollectTrails5visitEP11CGNavRTNode=0x08d87274 _ZN22CGNavRTCollectPrevious5visitEP11CGNavRTNode=0x08d87004 _ZN24CGNavRTCollectLevel3List11visitLevel3EP11CGNavRTNode=0x08d86e24 _ZN24CGNavRTCollectLevelXList11visitLevelXEP11CGNavRTNode=0x08d86d74 _ZN25CGNavRTCollectGuidedTours5visitEP11CGNavRTNode=0x08d86f24 _ZN26CGNavRTCollectAlternatives5visitEP11CGNavRTNode=0x08d870d4 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringD1Ev=0x08077774 */
#include "CGNavRTVisitors.h"

extern const char s_checkForGuidedToursLExpCh[] __asm__("s_09845a84");
extern const char s_foundGuidedTour[] __asm__("s_09845ab4");
extern const char s_checkForPreviousLExpCh[] __asm__("s_09845ac8");
extern const char s_foundPrevious[] __asm__("s_09845af4");
extern const char s_checkForAlternativeLExpCh[] __asm__("s_09845b04");
extern const char s_foundAlternative[] __asm__("s_09845b34");
extern const char s_checkForBlocksLExpCh[] __asm__("s_09845b48");
extern const char s_foundBlock[] __asm__("s_09845b74");
extern const char s_checkForTrailsLExpCh[] __asm__("s_09845b80");
extern const char s_foundTrail[] __asm__("s_09845bac");
extern const char s_cGNavRTCollectLevel3ListCheckLevel3NodeParent[] __asm__("s_09845a20");
extern const char s_cGNavRTCollectLevel3ListAddStreets[] __asm__("s_09845a58");
extern const CHBTraceInfo traceRTVisitorCollect __asm__("d_09d0f71c");
extern const CHBTraceInfo traceRTVisitorSearch __asm__("d_09d0f728");

inline int isPlannedRoute(int routeType)
{
return routeType == 1 || routeType == 3;
}

int CGNavRTCollectGuidedTours::visit(CGNavRTNode *node)
{
    CHBTrace trace(&traceRTVisitorCollect);
    if (trace.isEnabled(64))
        trace.debug(s_checkForGuidedToursLExpCh, node->m_level, node->m_segment.m_isExpandable, node->childCount(), node->m_segment.toString().c_str());
    if (node->m_segment.m_nodeType == 10) {
        m_hasParent = 1;
        m_isExpandable = node->m_segment.m_isExpandable;
    }
    if (node->m_segment.m_nodeType == 11) {
        if (trace.isEnabled(64))
            trace.debug(s_foundGuidedTour);
        m_segments.append(node->m_segment);
        m_isFound = 1;
    }
    return 1;
}

int CGNavRTCollectPrevious::visit(CGNavRTNode *node)
{
    CHBTrace trace(&traceRTVisitorCollect);
    if (trace.isEnabled(64))
        trace.debug(s_checkForPreviousLExpCh, node->m_level, node->m_segment.m_isExpandable, node->childCount(), node->m_segment.toString().c_str());
    if (node->m_segment.m_nodeType == 5 && node->m_segment.m_routeType == 7) {
        if (trace.isEnabled(64))
            trace.debug(s_foundPrevious);
        m_segments.append(node->m_segment);
        m_isFound = 1;
    }
    return 1;
}

int CGNavRTCollectAlternatives::visit(CGNavRTNode *node)
{
    CHBTrace trace(&traceRTVisitorCollect);
    if (trace.isEnabled(64))
        trace.debug(s_checkForAlternativeLExpCh, node->m_level, node->m_segment.m_isExpandable, node->childCount(), node->m_segment.toString().c_str());
    if (node->m_segment.m_nodeType == 5 && node->m_segment.m_routeType == 4) {
        if (trace.isEnabled(64))
            trace.debug(s_foundAlternative);
        m_segments.append(node->m_segment);
        m_isFound = 1;
    }
    return 1;
}

int CGNavRTCollectBlocks::visit(CGNavRTNode *node)
{
    CHBTrace trace(&traceRTVisitorCollect);
    if (trace.isEnabled(64))
        trace.debug(s_checkForBlocksLExpCh, node->m_level, node->m_segment.m_isExpandable, node->childCount(), node->m_segment.toString().c_str());
    if (node->m_segment.m_nodeType == 5 && node->m_segment.m_routeType == 2) {
        if (trace.isEnabled(64))
            trace.debug(s_foundBlock);
        m_segments.append(node->m_segment);
        m_isFound = 1;
    }
    return 1;
}

int CGNavRTCollectTrails::visit(CGNavRTNode *node)
{
    CHBTrace trace(&traceRTVisitorCollect);
    if (trace.isEnabled(64))
        trace.debug(s_checkForTrailsLExpCh, node->m_level, node->m_segment.m_isExpandable, node->childCount(), node->m_segment.toString().c_str());
    if (node->m_segment.m_nodeType == 6) {
        m_hasParent = 1;
        m_isExpandable = node->m_segment.m_isExpandable;
    }
    if (node->m_segment.m_nodeType == 7) {
        if (trace.isEnabled(64))
            trace.debug(s_foundTrail);
        m_segments.append(node->m_segment);
        m_isFound = 1;
    }
    return 1;
}

int CGNavRTCollectWays::visit(CGNavRTNode *node)
{
    CHBTrace trace(&traceRTVisitorCollect);
    if (node->m_level == 1 && node->m_segment.m_nodeType == 5 && (isPlannedRoute(node->m_segment.m_routeType) || node->m_segment.m_routeType == 5)) {
        m_segments.append(node->m_segment);
        m_isFound = 1;
    }
    return 1;
}

int CGNavRTCollectRoutes::visit(CGNavRTNode *node)
{
    CHBTrace trace(&traceRTVisitorCollect);
    if (node->m_level == 1 && (isPlannedRoute(node->m_segment.m_routeType) || node->m_segment.m_routeType == 5 || (node->m_segment.m_routeType == 4 && node->m_segment.m_routeHandle == 1))) {
        m_segments.append(node->m_segment);
        m_isFound = 1;
    }
    return 1;
}

int CGNavRTCollectLevelXList::visitLevelX(CGNavRTNode *list)
{
    CHBTrace trace(&traceRTVisitorSearch);
    if ((isPlannedRoute(list->m_parent->m_segment.m_routeType) || list->m_parent->m_segment.m_routeType == 5 || (list->m_parent->m_segment.m_routeType == 4 && list->m_parent->m_segment.m_routeHandle == 1)) && list->m_level == m_level) {
        for (int i = 0; i < list->childCount(); i++)
            m_segments.append(list->child(i)->m_segment);
        m_isFound = 1;
    }
    return 1;
}

int CGNavRTCollectLevel3List::visitLevel3(CGNavRTNode *list)
{
    CHBTrace trace(&traceRTVisitorSearch);
    if (trace.isEnabled(64))
        trace.debug(s_cGNavRTCollectLevel3ListCheckLevel3NodeParent, list->m_segment.toString().c_str());
    if ((isPlannedRoute(list->m_parent->m_segment.m_routeType) || list->m_parent->m_segment.m_routeType == 5 || (list->m_parent->m_segment.m_routeType == 4 && list->m_parent->m_segment.m_routeHandle == 1))) {
        if (trace.isEnabled(64))
            trace.debug(s_cGNavRTCollectLevel3ListAddStreets, list->childCount());
        for (int i = 0; i < list->childCount(); i++)
            m_segments.append(list->child(i)->m_segment);
        m_isFound = 1;
    }
    return 1;
}
