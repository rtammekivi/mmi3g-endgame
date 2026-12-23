/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -Isrc/MMI3GApplication/hb */
/* asmtree-syms: __fpscr_values=0x09a61230 _ZN11CScreenRectC1ERK12CScreenPointRK11CScreenSize=0x080bc2a0 _ZN11CScreenRectC1Ev=0x080bbd60 _Znwj=0x0807e738 _ZN7CHBListIP22CGGRImageInstanceGroupEC1Ev=0x09307304 _ZN7CHBListIP22CGGRImageInstanceGroupED1Ev=0x0930731c _ZN7CHBListIP22CGGRImageInstanceGroupEixEi=0x093080cc _ZN7CHBListIP22CGGRImageInstanceGroupE6resizeEiRKS1_=0x09309954 _ZN7CHBListIP22CGGRImageInstanceGroupE6insertEiiPKS1_=0x0930a588 _ZN11CHBMapEntryIi7CHBListIP22CGGRImageInstanceGroupEEC1ERKiRKS3_=0x09309830 _ZN11CHBMapEntryIi7CHBListIP22CGGRImageInstanceGroupEED1Ev=0x09308100 */
#include "CG2DRenderer.h"

void CG2DRenderer::removeGroup(CGGRImageInstanceGroup *group)
{
    if (!group)
        return;
    int index = m_groups.find(group->kind());
    if (index < 0)
        hbAssertFailed(769, fileCG2DRenderer);
    CG2DGroupList &groups = m_groups[index].m_value;
    int found = findGroup(&groups, group);
    if (found >= 0) {
        int isHidden = group->isDrawn();
        isHidden ^= 1;
        CScreenRect area;
        if (isHidden) {
            CScreenPoint offset = viewOffset();
            const CScreenRect &bounds = group->bounds();
            area = CScreenRect(bounds.origin() + offset, bounds.size()) & m_updateRect;
        }
        removeGroups(&groups, found, found);
        delete group;
        if (isHidden)
            render(area);
    }
    m_groupCount--;
}
