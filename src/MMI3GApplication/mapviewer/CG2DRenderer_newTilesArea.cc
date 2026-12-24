/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -Isrc/MMI3GApplication/hb */
/* asmtree-syms: __fpscr_values=0x09a61230 _Znwj=0x0807e738 memcpy=0x08049910 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN13CG3DRectangleC1Ev=0x08d0b728 _ZN13CG3DRectangle5uniteERKS_=0x08d0cfbc _ZN13CG3DRectangle7includeERK7CGPixel=0x08d0ba20 _ZN15SGPolygonVertexC1ERK12SGGRPosition=0x093c5574 _ZN16CGPolygonClipperI16CGHorizontalAxisEC1Eif=0x09312fd4 _ZN16CGPolygonClipperI14CGVerticalAxisEC1Eif=0x09312fe6 _ZNK16CGPolygonClipperI16CGHorizontalAxisE4clipEP15SGPolygonVertexRiS4_=0x09317ee4 _ZNK16CGPolygonClipperI14CGVerticalAxisE4clipEP15SGPolygonVertexRiS4_=0x09318170 */
#include "CG2DRenderer.h"
#include "CGGRTile.h"
#include "CGPolygonClipper.h"
#include "CG3DRectangleSet.h"
#include "CHBTrace.h"

struct SGCornerOrder {
    int m_corners[4];
};

extern const SGCornerOrder cornerOrder __asm__("d_09a0cdf0");
extern const CHBTraceInfo traceComputeNewTilesBBox __asm__("d_09d8a3cc");
extern const char textNewTiles[] __asm__("s_09a0d0fc");
extern const char textUpdateRect[] __asm__("s_09a0d11c");

void includePolygon(const SGPolygonVertex *polygon, CG3DRectangle &area) __asm__("FUN_093c5810");
void includeRectangle(CG3DRectangle &rectangle, const CScreenRect &area) __asm__("FUN_09313368");

static inline int isEmpty(const CG3DRectangle &area)
{
    return !(area.left() < area.right() && area.top() < area.bottom());
}

static inline int hasExtent(const CG3DRectangle &area)
{
    return area.left() < area.right() || area.top() < area.bottom();
}

inline void CG2DRenderer::includeTile(CGGRTile *tile, CG3DRectangle &area) const
{
    CGGRTransform transform = m_target * tile->m_transform;
    const SGGRLimits &limits = tile->m_limits;
    SGPolygonVertex *polygon = 0;
    SGPolygonVertex *previous = 0;
    for (int i = 0; i < 4; i++) {
        const SGCornerOrder corners = cornerOrder;
        SGGRPosition corner = limits.corner(corners.m_corners[i]);
        SGGRPosition position = transform * corner;
        SGPolygonVertex *vertex = new SGPolygonVertex(position);
        if (!i)
            polygon = vertex;
        else
            vertex->m_next = previous;
        previous = vertex;
    }
    if (polygon)
        polygon->m_next = previous;
    CGPolygonClipper<CGHorizontalAxis> left(0, m_validRect.x());
    CGPolygonClipper<CGHorizontalAxis> right(1, m_validRect.right());
    CGPolygonClipper<CGVerticalAxis> top(0, m_validRect.y());
    CGPolygonClipper<CGVerticalAxis> bottom(1, m_validRect.bottom());
    int isInside;
    int isOutside;
    polygon = left.clip(polygon, isInside, isOutside);
    polygon = right.clip(polygon, isInside, isOutside);
    polygon = top.clip(polygon, isInside, isOutside);
    polygon = bottom.clip(polygon, isInside, isOutside);
    if (polygon) {
        includePolygon(polygon, area);
        deletePolygon(polygon);
    }
}

void CG2DRenderer::newTilesArea(CG3DRectangle &readyArea, CG3DRectangle &area, unsigned &changes)
{
    enum { CornerCount = 4 };

    CHBTrace trace(&traceComputeNewTilesBBox);
    int count = m_visibleTiles.count();
    changes = 0;
    for (int i = 0; i < count; i++) {
        CGGRTile *tile = m_visibleTiles[i];
        if (tile->isReady() && tile)
            includeTile(tile, readyArea);
    }
    area = readyArea;
    for (int i = 0; i < count; i++) {
        CGGRTile *tile = m_visibleTiles[i];
        if (!tile->isReady() && tile)
            includeTile(tile, area);
    }
    if (!isEmpty(area))
        changes = (unsigned)-1;
    if (!isEmpty(readyArea))
        trace.info(textNewTiles);
    if (m_styles && m_styles->isStyleChanged()) {
        includeRectangle(area, m_validRect);
        changes |= m_styles->changes();
        m_3532 = 1;
    }
    CG3DRectangle drawnArea;
    CG3DRectangle &bounds = drawnArea;
    if (m_drawnBounds.hasExtent()) {
        for (int i = 0; i < CornerCount; i++) {
            SGGRPosition corner = m_drawnBounds.corner(i);
            SGGRPosition position = m_target * corner;
            bounds.include((const CGPixel &)position);
        }
        m_drawnBounds.clear();
    }
    if (hasExtent(drawnArea)) {
        trace.info(textUpdateRect);
        readyArea.unite(bounds);
    }
}
