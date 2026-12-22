/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav */
/* asmtree-syms: _Znwj=0x0807e738 _ZdlPv=0x0807e414 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringD1Ev=0x08077774 _ZN18CGNavAppAttributeKC1Ev=0x080fe408 _ZN18CGNavAppAttributeKD1Ev=0x080fe54c _ZN11CGSegmentIdC1Ev=0x081b030c _ZN11CGSegmentIdC1ERKS_=0x081b034c _ZN11CGSegmentIdD1Ev=0x081b0388 _ZN14CGRouteSegmentC1Ev=0x0833b408 _ZN14CGRouteSegmentD1Ev=0x0833b30c _ZN15CGRouteTreeNodeC1ERK14CGRouteSegmenti=0x08d87884 _ZN21CGRouteTrailCollectorC1Ev=0x08d86b6c _ZN21CGRouteTrailCollectorD1Ev=0x08d6946c _ZN27CGRouteDestinationCollectorC1Ev=0x08d86bc8 _ZN27CGRouteDestinationCollectorD1Ev=0x08d6c838 _ZN23CGRouteUnexpandedFinderC1Ei=0x08d86234 _ZN23CGRouteUnexpandedFinderD1Ev=0x08d6b7e4 _ZN17CGRouteNodeFinderC1ERK11CGSegmentId=0x08d86188 _ZN17CGRouteNodeFinderD1Ev=0x08d68b90 _ZN21CGRouteDistanceFinderC1Ei=0x08d863e4 _ZN21CGRouteDistanceFinderD1Ev=0x08d6b804 _ZN30CGRouteActualDestinationFinderC1Ei=0x08d86274 _ZN30CGRouteActualDestinationFinderD1Ev=0x08d6b9d0 _ZN7CHBListIP15CGRouteTreeNodeEixEi=0x0805f3e4 _ZN7CHBListI11CGSegmentIdEixEi=0x08d36dc0 _ZN7CHBListI11CGSegmentIdE6removeEii=0x08d38cd0 _ZN24CGNavDevDetailGetCommandC1EP25CGNavDevDetailGetListener=0x08d8d7f0 _ZN24CGNavDevDetailGetCommandD1Ev=0x08d8d748 _ZN10CGRouteJobC1Ev=0x08d6934c _ZN7CHBListI24CGNavDevDetailGetCommandEixEi=0x08d69cd4 _ZN7CHBListI24CGNavDevDetailGetCommandE6appendERKS0_=0x08d6aea4 _ZN7CHBListI24CGNavDevDetailGetCommandE6removeEii=0x08d69d94 _ZN7CHBListI10CGRouteJobE6appendERKS0_=0x08d6b26c _ZN16CGRouteCollectorC1Ev=0x08d86ba4 _ZN16CGRouteCollectorD1Ev=0x08d6943c _ZN27CGRouteAlternativeCollectorC1Ev=0x08d86b24 _ZN27CGRouteAlternativeCollectorD1Ev=0x08d6949c _ZN21CGRouteBlockCollectorC1Ev=0x08d86b48 _ZN21CGRouteBlockCollectorD1Ev=0x08d694cc _ZN24CGRoutePreviousCollectorC1Ev=0x08d86b00 _ZN24CGRoutePreviousCollectorD1Ev=0x08d694fc _ZN26CGRouteGuidedTourCollectorC1Ev=0x08d86ac8 _ZN26CGRouteGuidedTourCollectorD1Ev=0x08d6952c _ZN17CGRouteTreeDumperC1Ev=0x08d85e2c _ZN17CGRouteTreeDumperD1Ev=0x08d85e84 _ZN7CHBListI10CGRouteJobEixEi=0x08d69c9c _ZN7CHBListI10CGRouteJobE6removeEii=0x08d6a4a4 _ZN7CHBListIP15CGRouteTreeNodeE6removeEii=0x080772e0 _ZN7CHBListIP15CGRouteTreeNodeE6insertEiiPKS1_=0x0805f480 */
#include "CGNavDevRTv2SM.h"
#include "CHBTrace.h"

enum { TRACE_DEBUG = 64 };

extern const CHBTraceInfo traceInfo __asm__("d_09d0f4d4");
extern const char s_addChildsToNode[] __asm__("s_0983d938");
extern const char s_removeOldNode[] __asm__("s_0983d96c");
extern const char s_addChildAt[] __asm__("s_0983d998");
extern const char s_addChildAtEnd[] __asm__("s_0983d9b4");

void CGNavDevRTv2SM::addChildren(CGNavAppAttributeK &segments, CGRouteTreeNode *node)
{
    CHBTrace trace(&traceInfo);
    if (trace.isEnabled(TRACE_DEBUG))
        trace.debug(s_addChildsToNode, segments.count(), node->m_segment.toString().c_str());
    int isChanged = 0;
    for (int i = 0; i < node->m_children.count();) {
        int isFound = 0;
        for (int j = 0; j < segments.count() && !isFound; j++) {
            if (node->child(i)->id() == segments[j].m_id)
                isFound = 1;
        }
        if (!isFound) {
            if (trace.isEnabled(TRACE_DEBUG))
                trace.debug(s_removeOldNode, node->child(i)->toString().c_str());
            delete node->child(i);
            node->m_children.remove(i, i);
            isChanged = 1;
        } else {
            i++;
        }
    }
    int child = 0;
    for (int i = 0; i < segments.count(); i++) {
        if (child < node->m_children.count()) {
            if (node->child(child)->id() == segments[i].m_id) {
                if (!node->child(child)->m_segment.isSameContent(segments[i])) {
                    if (segments[i].m_isExpandable == 1 && !node->child(child)->m_segment.m_isExpandable) {
                        if (node->m_level <= 0)
                            addJob(segments[i].m_id, JOB_SUBTREE, 0);
                        informNewRouteCalculated(segments[i]);
                    } else if (!segments[i].m_isExpandable && node->child(child)->m_segment.m_isExpandable == 1) {
                        node->child(child)->clearChildren();
                    }
                    segments[i].m_parentId = node->m_segment.m_id;
                    node->child(child)->m_segment = segments[i];
                    node->child(child)->m_parent = node;
                    isChanged = 1;
                }
            } else {
                segments[i].m_parentId = node->m_segment.m_id;
                if (trace.isEnabled(TRACE_DEBUG))
                    trace.debug(s_addChildAt, child, i, segments[i].toString().c_str());
                CGRouteTreeNode *newNode = new CGRouteTreeNode(segments[i], node->m_level + 1);
                node->m_children.insert(child, 1, &newNode);
                node->child(child)->m_parent = node;
                isChanged = 1;
                if (node->child(child)->m_segment.m_isExpandable == 1) {
                    if (node->child(child)->m_level <= 0)
                        addJob(node->child(child)->m_segment.m_id, JOB_SUBTREE, 0);
                    informNewRouteCalculated(node->child(child)->m_segment);
                }
            }
            child++;
        } else {
            segments[i].m_parentId = node->m_segment.m_id;
            if (trace.isEnabled(TRACE_DEBUG))
                trace.debug(s_addChildAtEnd, i, segments[i].toString().c_str());
            node->addChild(new CGRouteTreeNode(segments[i], node->m_level + 1));
            node->child(child)->m_parent = node;
            isChanged = 1;
            if (node->child(child)->m_segment.m_isExpandable == 1) {
                if (node->child(child)->m_level <= 0)
                    addJob(node->child(child)->m_segment.m_id, JOB_SUBTREE, 0);
                informNewRouteCalculated(node->child(child)->m_segment);
            }
            child++;
        }
    }
    if (isChanged == 1)
        refreshLists(0, 0);
}
