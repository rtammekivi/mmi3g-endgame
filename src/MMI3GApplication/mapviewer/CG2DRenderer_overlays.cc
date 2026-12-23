/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _Znwj=0x0807e738 _ZdlPv=0x0807e414 __fpscr_values=0x09a61230 _ZN11CG2DOverlayC1ERK15SGGlobePosition=0x09321914 _ZN11CScreenRectC1ERK12CScreenPointRK11CScreenSize=0x080bc2a0 _ZN16CG2DOverlayImageC1EP7CGImageRK11CScreenRectRK12SGGlobePointRK14CGSurfaceColor=0x09321814 _ZN11CG2DOverlayD1Ev=0x09321a44 SyncMutexLock_r=0x0804aeb8 SyncMutexUnlock_r=0x0804a8d0 __tls=0x0804a908 */
#include "CG2DRenderer.h"

CG2DOverlay *CG2DRenderer::createOverlay(int x, int y)
{
    if (m_overlay)
        hbAssertFailed(2582, fileCG2DRenderer);
    SGGlobePosition position(x, y);
    m_inverse.apply(position);
    m_overlay = new CG2DOverlay(position);
    return m_overlay;
}

void CG2DRenderer::releaseOverlay(CG2DOverlay *overlay)
{
    if (overlay) {
        m_mutex.lock();
        int index = m_overlays.find(overlay);
        if (index >= 0) {
            m_overlays.remove(index, index);
            delete overlay;
        }
        m_mutex.unlock();
    }
}

void CG2DRenderer::addOverlayImage(CGImage *image, const CGSurfaceColor &color, int x, int y, int originX, int originY, int width, int height, int isImage)
{
    if (image) {
        if (!m_overlay)
            hbAssertFailed(2605, fileCG2DRenderer);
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
