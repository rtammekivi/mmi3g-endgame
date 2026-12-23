/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -Isrc/MMI3GApplication/hb */
/* asmtree-syms: __fpscr_values=0x09a61230 _Znwj=0x0807e738 _ZN22CGGRImageInstanceGroupC1Ei=0x0931ec58 _ZN11CScreenRectC1Ev=0x080bbd60 _ZN7CHBListI18SG25DInstanceGroupE6insertEiiPKS0_=0x0931169c _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CG25DRenderer.h"

extern const CHBTraceInfo traceUpdate __asm__("d_09d8a328");
extern const char textUpdatingArea[] __asm__("s_09a0c64c");
extern int fadeFlags __asm__("d_09a5f68c");

enum { NoFading = 1024 };

template <> void CHBList<SG25DInstanceGroup>::insert(int index, int n, const SG25DInstanceGroup *values);

void CG25DRenderer::cycleFade(int isEnabled)
{
    const int &isStarted = isEnabled;
    m_fade = (fadeFlags & NoFading) <= 0 && isStarted ? m_fade ? 2 : 1 : 0;
}

CGGRImageInstanceGroup *CG25DRenderer::beginGroup(int kind)
{
    if (m_newGroup.m_group)
        hbAssertFailed(940, fileCG25DRenderer);
    else
        m_newGroup.m_group = new CGGRImageInstanceGroup(kind);
    return m_newGroup.m_group;
}

void CG25DRenderer::endGroup()
{
    if (!m_newGroup.m_group) {
        hbAssertFailed(991, fileCG25DRenderer);
    } else {
        m_newGroup.m_group->intersect(CScreenRect());
        m_newGroup.m_priority = m_context.priority();
        m_groups.insert(m_groups.count(), 1, &m_newGroup);
        m_newGroup.m_group = 0;
    }
}

void CG25DRenderer::updateArea(const SG25DUpdateArea &area)
{
    CHBTrace trace(&traceUpdate);
    trace.info(textUpdatingArea, area.m_position, area.m_size);
    m_isAreaChanged = 1;
    m_tiles.setArea(area);
}
