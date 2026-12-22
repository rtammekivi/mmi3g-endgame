/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -fno-optimize-sibling-calls -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav */
/* asmtree-syms: _ZN11CGNavRTNode11removeChildEPS_=0x08d87ba0 _ZN11CGNavRTNode12removeChildsEv=0x08d87c70 _ZN11CGNavRTNode8addChildEPS_=0x08d87fe0 _ZN11CGNavRTNodeD0Ev=0x08d87d58 _ZN11CGNavRTNodeD1Ev=0x08d87e38 _ZN11CGNavRTNodeD2Ev=0x08d87f0c _ZN14CGRouteSegmentD1Ev=0x0833b30c _ZN15CGNavRTNodeListD1Ev=0x0805f374 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringD1Ev=0x08077774 _ZNK11CGNavRTNode10childLevelEv=0x08d879b0 _ZNK11CGNavRTNode8toStringEv=0x08d879e8 _ZTV11CGNavRTNode=0x09845ca0 _ZdlPv=0x0807e414 */
#include "CGNavRTVisitors.h"

extern const char s_deletingLChSId[] __asm__("s_09845d10");
extern const char s_deletingChildSId[] __asm__("s_09845cf4");
extern const char s_addedChildSIdToSId[] __asm__("s_09845d34");
extern const char s_format[] __asm__("s_09845d30");
extern const char s_childs[] __asm__("s_09845ce8");
extern const CHBTraceInfo traceRTContainerBaseNorm __asm__("d_09d0f740");

extern int s_nodeCount __asm__("d_09a5b034");

CGNavRTNode::~CGNavRTNode()
{
    CHBTrace trace(&traceRTContainerBaseNorm);
    CHBString text;
    if (trace.isEnabled(64))
        trace.debug(s_deletingLChSId, m_level, m_childs.count(), m_segment.segmentId().toString(text).c_str());
    CGNavRTNode::removeChilds();
    m_parent = 0;
    s_nodeCount--;
}

void CGNavRTNode::removeChilds()
{
    CHBTrace trace(&traceRTContainerBaseNorm);
    if (isContainer() == 1) {
        for (int i = 0; i < m_childs.count(); i++) {
            CHBString text;
            if (trace.isEnabled(64))
                trace.debug(s_deletingChildSId, m_segment.segmentId().toString(text).c_str());
            delete m_childs.at(i);
        }
        m_childs.resize(0, 0);
        m_childs.squeeze();
    }
}

void CGNavRTNode::removeChild(CGNavRTNode *node)
{
    CHBTrace trace(&traceRTContainerBaseNorm);
    const int index = m_childs.indexOf(static_cast<CGNavRTNode *>(node));
    if (index >= 0) {
        CHBString text;
        if (trace.isEnabled(64))
            trace.debug(s_deletingChildSId, m_childs.at(index)->m_segment.segmentId().toString(text).c_str());
        delete m_childs.at(index);
        m_childs.remove(index, index);
    }
}

void CGNavRTNode::addChild(CGNavRTNode *node)
{
    CHBTrace trace(&traceRTContainerBaseNorm);
    CHBString nodeText;
    CHBString text;
    if (node)
        node->m_parent = this;
    m_childs.append(static_cast<CGNavRTNode *>(node));
    if (trace.isEnabled(64))
        trace.debug(s_addedChildSIdToSId, node ? node->m_segment.segmentId().toString(nodeText).c_str() : s_format, m_segment.segmentId().toString(text).c_str());
}

CHBString CGNavRTNode::toString() const
{
    CHBString text;
    text.format(s_childs, m_childs.count());
    return m_segment.toString() + text;
}

int CGNavRTNode::childLevel() const
{
    switch (m_level) {
    case LEVEL_NONE:
        return LEVEL_ROOT;
    case LEVEL_ROOT:
        return LEVEL_ROUTE;
    case LEVEL_ROUTE:
        return LEVEL_STREET;
    case LEVEL_STREET:
        return LEVEL_SEGMENT;
    default:
        return LEVEL_ROOT;
    }
}

int CGNavRTContainer::accept(CGNavRTVisitor *visitor)
{
    if (!visitor)
        return 0;
    int isContinued = visitor->visit(this);
    if (isContinued) {
        if (isContainer() != 1)
            return isContinued;
        visitor->enter(this);
        for (int i = 0; i < childCount() && isContinued; i++)
            isContinued = m_childs.at(i)->accept(visitor);
        visitor->leave(this);
    }
    return isContinued;
}
