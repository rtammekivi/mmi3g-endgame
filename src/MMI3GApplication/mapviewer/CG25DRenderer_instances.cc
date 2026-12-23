/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -Isrc/MMI3GApplication/hb */
/* asmtree-syms: __fpscr_values=0x09a61230 _ZN11CScreenRectC1ERK12CScreenPointRK11CScreenSize=0x080bc2a0 _ZN11CScreenRectC1Ev=0x080bbd60 _Znwj=0x0807e738 _ZN18CGGRBitmapInstanceC1EP7CGImageRK11CScreenRectRK12SGGlobePointfRK14CGSurfaceColorRK12CScreenPointSA_SD_=0x0931e8a8 _ZN7CHBListI18SG25DInstanceGroupEixEi=0x0930e650 _ZN7CHBListI18SG25DInstanceGroupE6resizeEiRKS0_=0x0931157c */
#include "CG25DRenderer.h"

void CG25DRenderer::addBitmap(CGImage *image, const CGSurfaceColor &color, const CScreenPoint &position, float rotation, const CScreenPoint &shadowOffset, const CGSurfaceColor &shadowColor, int originX, int originY, unsigned width, unsigned height, const CScreenPoint &centre)
{
    if (int isMissing = !m_newGroup.m_group || !image) {
        hbAssertFailed(960, fileCG25DRenderer);
        return;
    }
    if (!width)
        width = image->width();
    if (!height)
        height = image->height();
    CScreenSize size(width, height);
    if (isEmpty(m_newGroup.m_group->bounds().size()))
        m_newGroup.m_position = CScreenPoint(position.x() + width / 2, position.y() + height / 2);
    CScreenPoint offset = viewOffset();
    CScreenRect area(position - offset, size);
    SGGlobePoint origin(originX, originY);
    CGGRImageInstance *instance = new CGGRBitmapInstance(image, area, origin, rotation, color, shadowOffset, shadowColor, centre);
    m_newGroup.m_group->append(instance);
}

void CG25DRenderer::clearGroups()
{
    for (int i = 0; i < m_groups.count(); i++)
        delete m_groups[i].m_group;
    m_groups.resize(0, SG25DInstanceGroup());
}
