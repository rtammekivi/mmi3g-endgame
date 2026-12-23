/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -fno-cse-skip-blocks -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _Znwj=0x0807e738 __fpscr_values=0x09a61230 _ZN11CScreenRectC1ERK12CScreenPointRK11CScreenSize=0x080bc2a0 _ZN11CScreenRectC1Ev=0x080bbd60 _ZN21CGGRRectangleInstanceC1ERK11CScreenRectRK14CGSurfaceColorRK12CScreenPointS5_S5_=0x0931e2c8 _ZN18CGGRBitmapInstanceC1EP7CGImageRK11CScreenRectRK12SGGlobePointfRK14CGSurfaceColorRK12CScreenPointSA_SD_=0x0931e8a8 */
#include "CG2DRenderer.h"

void CG2DRenderer::addRectangle(const CGSurfaceColor &color, const CScreenRect &area, const CScreenPoint &shadowOffset, const CGSurfaceColor &shadowColor, const CGSurfaceColor &borderColor)
{
    if (!m_group) {
        hbAssertFailed(2283, fileCG2DRenderer);
        return;
    }
    CScreenPoint offset = viewOffset();
    CScreenRect moved(area.origin() - offset, area.size());
    CGGRImageInstance *instance = new CGGRRectangleInstance(moved, color, shadowOffset, shadowColor, borderColor);
    m_group->append(instance);
}

void CG2DRenderer::addBitmap(CGImage *image, const CGSurfaceColor &color, const CScreenPoint &position, float rotation, const CScreenPoint &shadowOffset, const CGSurfaceColor &shadowColor, int originX, int originY, int width, int height, const CScreenPoint &centre)
{
    if (int isMissing = !m_group || !image) {
        hbAssertFailed(2255, fileCG2DRenderer);
        return;
    }
    if (!width)
        width = image->width();
    if (!height)
        height = image->height();
    CScreenSize size(width, height);
    CScreenPoint offset = viewOffset();
    CScreenRect area(position - offset, size);
    SGGlobePoint origin(originX, originY);
    CGGRImageInstance *instance = new CGGRBitmapInstance(image, area, origin, rotation, color, shadowOffset, shadowColor, centre);
    m_group->append(instance);
}
