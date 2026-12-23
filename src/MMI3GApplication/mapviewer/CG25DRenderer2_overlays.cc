/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -Isrc/MMI3GApplication/hb */
/* asmtree-syms: __fpscr_values=0x09a61230 _ZN11CScreenRectC1ERK12CScreenPointRK11CScreenSize=0x080bc2a0 _ZN11CScreenRectC1Ev=0x080bbd60 _Znwj=0x0807e738 _ZN11CG2DOverlayC1ERK15SGGlobePosition=0x09321914 _ZN16CG2DOverlayImageC1EP7CGImageRK11CScreenRectRK12SGGlobePointRK14CGSurfaceColor=0x09321814 */
#include "CG25DRenderer2.h"

CG2DOverlay *CG25DRenderer2::createOverlay(int x, int y)
{
    if (m_overlay)
        hbAssertFailed(1432, fileCG25DRenderer2);
    m_overlay = new CG2DOverlay(SGGlobePosition(x, y));
    return m_overlay;
}

void CG25DRenderer2::addOverlayImage(CGImage *image, const CGSurfaceColor &color, int x, int y, int originX, int originY, int width, int height, int isImage)
{
    if (image) {
        if (!m_overlay)
            hbAssertFailed(1454, fileCG25DRenderer2);
        if (!width)
            width = image->width();
        if (!height)
            height = image->height();
        CScreenSize size(width, height);
        CScreenRect area(CScreenPoint(x, y), size);
        SGGlobePoint origin(originX, originY);
        CG2DOverlayImage *overlay = new CG2DOverlayImage(image, area, origin, color);
        if (!isImage)
            m_overlay->addShadow(overlay);
        else
            m_overlay->add(overlay);
    }
}
