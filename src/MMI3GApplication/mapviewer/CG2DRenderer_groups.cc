/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _Znwj=0x0807e738 _ZN22CGGRImageInstanceGroupC1Ei=0x0931ec58 _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _ZN11CScreenRectC1ERK12CScreenPointRK11CScreenSize=0x080bc2a0 */
#include "CG2DRenderer.h"

extern const char textMap[] __asm__("d_09a0cd00");

CGGRImageInstanceGroup *CG2DRenderer::beginGroup(int kind)
{
    if (m_group)
        hbAssertFailed(856, fileCG2DRenderer);
    m_group = new CGGRImageInstanceGroup(kind);
    m_groupCount++;
    return m_group;
}

void CG2DRenderer::endGroup()
{
    if (!m_group) {
        hbAssertFailed(2302, fileCG2DRenderer);
    } else {
        m_group->intersect(viewArea());
        addGroup(m_group);
        m_group = 0;
    }
}

void CG2DRenderer::createSurface()
{
    CGMemTrackerScope scope(textMap);
    m_context.graphics()->createPbuffer(&m_surface);
    m_buffer.create(this, 1);
}

void CG2DRenderer::drawGroup(CGGRImageInstanceGroup *group, const CScreenRect &area)
{
    if (group)
        group->draw(area, viewOffset(), (CGAGLQnx *)m_context.m_surface, &m_surface);
}

void CG2DRenderer::drawGroupShadows(CGGRImageInstanceGroup *group, const CScreenRect &area)
{
    if (group)
        group->drawShadows(m_context.m_factory, area, viewOffset(), (CGAGLQnx *)m_context.m_surface, &m_surface);
}

CScreenRect CG2DRenderer::visibleArea() const
{
    return CScreenRect(CScreenPoint((int)-m_view.x(), (int)-m_view.y()), m_surface.size());
}

int CG2DRenderer::invalidate(unsigned changes)
{
    int isChanged = 0;
    if (changes & (SurfaceChange | TileChange) || (changes & StyleChange && !m_tiles.m_hasTiles && ((const SG2DSharedTiles *)m_context.m_factory)->m_count)) {
        isChanged = 1;
        m_buffer.invalidate();
    }
    return isChanged;
}
