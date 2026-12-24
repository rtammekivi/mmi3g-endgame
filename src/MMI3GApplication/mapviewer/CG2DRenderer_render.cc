/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN16CG3DRectangleSetC1Ev=0x08d0b770 _ZN16CG3DRectangleSetC1ERKS_=0x09313e28 _ZN16CG3DRectangleSetD1Ev=0x08d0b64c _ZN16CG3DRectangleSet3addERK13CG3DRectangle=0x08d0cb90 _ZN13CG3DRectangleC1ERK11CScreenRect=0x08d0b6cc */
#include "CG2DRenderer.h"
#include "CG3DRectangleSet.h"

void clipRectangles(CG3DRectangleList &rectangles, const CG3DRectangle &area) __asm__("FUN_09317524");
void addRectangles(CG3DRectangleSet &set, CG3DRectangleList &rectangles) __asm__("FUN_0931a02c");

static inline int hasExtent(const CScreenRect &area)
{
    return area.size().width() && area.size().height();
}

void CG2DRenderer::render(const CGGRTileList &tiles, const CScreenRect &area, const CGGRCancelFlag &cancelFlag, SGGRRenderOptions &options,
    CG3DRectangleList &plain, CG3DRectangleList &shadowed)
{
    CG3DRectangleSet plainAreas;
    const CScreenRect &visibleArea = hasExtent(area) ? area : m_updateRect;
    if (hasExtent(area)) {
        plainAreas.add(CG3DRectangle(visibleArea));
        plainAreas.subtract(CG3DRectangle(m_updateRect));
    }
    clipRectangles(plain, CG3DRectangle(visibleArea));
    clipRectangles(shadowed, CG3DRectangle(visibleArea));
    CG3DRectangleSet shadowedAreas(plainAreas);
    addRectangles(plainAreas, plain);
    addRectangles(shadowedAreas, shadowed);
    renderTiles(tiles, plainAreas, shadowedAreas, visibleArea, cancelFlag, options);
}
