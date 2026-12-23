/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -Isrc/MMI3GApplication/hb */
/* asmtree-syms: __fpscr_values=0x09a61230 _ZN11CScreenRectC1ERK12CScreenPointRK11CScreenSize=0x080bc2a0 _ZN11CScreenRectC1Ev=0x080bbd60 _Znwj=0x0807e738 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _ZN7CHBListIP22CGGRImageInstanceGroupEC1Ev=0x09307304 _ZN7CHBListIP22CGGRImageInstanceGroupED1Ev=0x0930731c _ZN7CHBListIP22CGGRImageInstanceGroupEixEi=0x093080cc _ZN7CHBListIP22CGGRImageInstanceGroupE6resizeEiRKS1_=0x09309954 _ZN7CHBListIP22CGGRImageInstanceGroupE6insertEiiPKS1_=0x0930a588 _ZN11CHBMapEntryIi7CHBListIP22CGGRImageInstanceGroupEEC1ERKiRKS3_=0x09309830 _ZN11CHBMapEntryIi7CHBListIP22CGGRImageInstanceGroupEED1Ev=0x09308100 */
#include "CG25DRenderer2.h"

extern const CHBTraceInfo traceEndNewImageInstanceGroup __asm__("d_09d8a204");
extern const char textNewGroup[] __asm__("s_09a0c18c");

static inline void appendGroup(CG2DGroupList &groups, CGGRImageInstanceGroup *const &group)
{
    groups.insert(groups.count(), 1, &group);
}

void CG25DRenderer2::endGroup()
{
    CHBTrace trace(&traceEndNewImageInstanceGroup);
    if (!m_group) {
        hbAssertFailed(870, fileCG25DRenderer2);
    } else {
        CScreenRect area = viewArea();
        m_group->intersect(area);
        m_group->setPriority(m_context.priority());
        trace.info(textNewGroup, m_group->position().x(), m_group->position().y());
        int kind = m_group->kind();
        int index = m_groups.find(kind);
        if (index >= 0) {
            appendGroup(m_groups[index].m_value, m_group);
        } else {
            CG2DGroupList groups;
            appendGroup(groups, m_group);
            m_groups.insertSorted(CG2DGroupEntry(kind, groups));
        }
        m_group = 0;
    }
}
