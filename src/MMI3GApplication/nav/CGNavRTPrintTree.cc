/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -fno-optimize-sibling-calls -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav */
/* asmtree-syms: _ZN16CGNavRTPrintTree11enterLevel3EP11CGNavRTNode=0x08d86050 _ZN16CGNavRTPrintTree11leaveLevel3EP11CGNavRTNode=0x08d85fc4 _ZN16CGNavRTPrintTree11visitLevel3EP11CGNavRTNode=0x08d868c0 _ZN16CGNavRTPrintTree5enterEP11CGNavRTNode=0x08d85f18 _ZN16CGNavRTPrintTree5leaveEP11CGNavRTNode=0x08d860fc _ZN16CGNavRTPrintTree5visitEP11CGNavRTNode=0x08d86984 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 */
#include "CGNavRTVisitors.h"

extern const char s_format[] __asm__("s_098457c0");
extern const char s_hLNumberOfChLevel3list[] __asm__("s_098459c4");
extern const char s_hLCh[] __asm__("s_098459f0");
extern const CHBTraceInfo traceRTVisitorPrinting __asm__("d_09d0f734");

void CGNavRTPrintTree::enter(CGNavRTNode *node)
{
    CHBTrace trace(&traceRTVisitorPrinting);
    CHBString indent;
    for (int i = 0; i < m_depth; i++)
        indent = indent + s_format;
    m_depth++;
}

void CGNavRTPrintTree::leave(CGNavRTNode *node)
{
    CHBTrace trace(&traceRTVisitorPrinting);
    m_depth--;
    CHBString indent;
    for (int i = 0; i < m_depth; i++)
        indent.append(CHBString(s_format));
}

void CGNavRTPrintTree::enterLevel3(CGNavRTNode *list)
{
    CHBTrace trace(&traceRTVisitorPrinting);
    CHBString indent;
    for (int i = 0; i < m_depth; i++)
        indent = indent + s_format;
    m_depth++;
}

void CGNavRTPrintTree::leaveLevel3(CGNavRTNode *list)
{
    CHBTrace trace(&traceRTVisitorPrinting);
    m_depth--;
    CHBString indent;
    for (int i = 0; i < m_depth; i++)
        indent.append(CHBString(s_format));
}

int CGNavRTPrintTree::visitLevel3(CGNavRTNode *list)
{
    CHBTrace trace(&traceRTVisitorPrinting);
    CHBString indent;
    for (int i = 0; i < m_depth; i++)
        indent.append(CHBString(s_format));
    if (trace.isEnabled(64))
        trace.debug(s_hLNumberOfChLevel3list, indent.c_str(), m_depth, list->m_level, list->childCount());
    return 1;
}

int CGNavRTPrintTree::visit(CGNavRTNode *node)
{
    CHBTrace trace(&traceRTVisitorPrinting);
    CHBString indent;
    for (int i = 0; i < m_depth; i++)
        indent.append(CHBString(s_format));
    if (trace.isEnabled(64))
        trace.debug(s_hLCh, indent.c_str(), m_depth, node->m_level, node->childCount(), node->m_segment.toString().c_str());
    return 1;
}
