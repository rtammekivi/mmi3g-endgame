/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZdlPv=0x0807e414 _ZN11CG2DOverlayD1Ev=0x09321a44 _ZN7CHBListIP11CG2DOverlayEixEi=0x09308258 _ZN7CHBListIP11CG2DOverlayE6resizeEiRKS1_=0x0930b934 SyncMutexLock_r=0x0804aeb8 SyncMutexUnlock_r=0x0804a8d0 __tls=0x0804a908 _ZN7CHBListIP22CGGRImageInstanceGroupEC1Ev=0x09307304 _ZN7CHBListIP22CGGRImageInstanceGroupED1Ev=0x0930731c _ZN7CHBListIP22CGGRImageInstanceGroupEixEi=0x093080cc _ZN7CHBListIP22CGGRImageInstanceGroupE6resizeEiRKS1_=0x09309954 _ZN7CHBListIP22CGGRImageInstanceGroupE6insertEiiPKS1_=0x0930a588 _ZN11CHBMapEntryIi7CHBListIP22CGGRImageInstanceGroupEEC1ERKiRKS3_=0x09309830 _ZN11CHBMapEntryIi7CHBListIP22CGGRImageInstanceGroupEED1Ev=0x09308100 */
#include "CG2DRenderer.h"

void CG2DRenderer::clearGroups()
{
    for (int i = m_groups.count() - 1; i >= 0; i--) {
        CG2DGroupList &groups = m_groups[i].m_value;
        int count = groups.count();
        for (int j = 0; j < count; j++)
            delete groups[j];
        groups.resize(0, 0);
    }
    m_groupCount = 0;
    for (int i = 0; i < m_overlays.count(); i++)
        delete m_overlays[i];
    m_overlays.resize(0, 0);
}

void CG2DRenderer::endOverlay()
{
    if (!m_overlay)
        hbAssertFailed(2642, fileCG2DRenderer);
    m_mutex.lock();
    m_overlays.insertSorted(m_overlay);
    m_mutex.unlock();
    m_overlay = 0;
}

int CG2DRenderer::isDrawn(CGGRImageInstanceGroup *group)
{
    if (group) {
        int index = m_groups.find(group->kind());
        if (index >= 0 && findGroup(&m_groups[index].m_value, group) >= 0)
            return group->isDrawn();
    }
    return 0;
}

static inline void appendGroup(CG2DGroupList &groups, CGGRImageInstanceGroup *const &group)
{
    groups.insert(groups.count(), 1, &group);
}

void CG2DRenderer::addGroup(CGGRImageInstanceGroup *group)
{
    int kind = group->kind();
    int index = m_groups.find(kind);
    if (index >= 0) {
        CG2DGroupList &groups = m_groups[index].m_value;
        appendGroup(groups, group);
    } else {
        CG2DGroupList groups;
        appendGroup(groups, group);
        m_groups.insertSorted(CG2DGroupEntry(kind, groups));
    }
}
