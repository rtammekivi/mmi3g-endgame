/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -fno-optimize-sibling-calls -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav */
/* asmtree-syms: _ZN11CGNavRTNodeD2Ev=0x08d87f0c _ZN17CGNavRTLevel3ListD0Ev=0x08d85234 _ZN17CGNavRTLevel3ListD1Ev=0x08d852e4 _ZN17CGNavRTLevelXListD0Ev=0x08d854e8 _ZN17CGNavRTLevelXListD1Ev=0x08d85598 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringD1Ev=0x08077774 _ZNK17CGNavRTLevel3List8toStringEv=0x08d851c4 _ZNK17CGNavRTLevelXList8toStringEv=0x08d85478 _ZTV17CGNavRTLevel3List=0x098452a8 _ZTV17CGNavRTLevelXList=0x0984534c _ZdlPv=0x0807e414 */
#include "CGNavRTNode.h"

extern const char s_deletingL3LChSId[] __asm__("s_098452ec");
extern const char s_lev3DataListChilds[] __asm__("s_098452d4");
extern const char s_deletingLXChSId[] __asm__("s_09845390");
extern const char s_lev4DataListChilds[] __asm__("s_09845378");
extern const CHBTraceInfo traceRTL3ListDelete __asm__("d_09d0f704");
extern const CHBTraceInfo traceRTLXListDelete __asm__("d_09d0f710");

CGNavRTLevel3List::~CGNavRTLevel3List()
{
    CHBTrace trace(&traceRTL3ListDelete);
    CHBString text;
    if (trace.isEnabled(64))
        trace.debug(s_deletingL3LChSId, m_level, m_childs.count(), m_segment.segmentId().toString(text).c_str());
}

CHBString CGNavRTLevel3List::toString() const
{
    CHBString text;
    text.format(s_lev3DataListChilds, m_childs.count());
    return m_segment.toString() + text;
}

CGNavRTLevelXList::~CGNavRTLevelXList()
{
    CHBTrace trace(&traceRTLXListDelete);
    CHBString text;
    if (trace.isEnabled(64))
        trace.debug(s_deletingLXChSId, m_level, m_childs.count(), m_segment.segmentId().toString(text).c_str());
}

CHBString CGNavRTLevelXList::toString() const
{
    CHBString text;
    text.format(s_lev4DataListChilds, m_childs.count());
    return m_segment.toString() + text;
}
