/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -Isrc/MMI3GApplication/hb */
/* asmtree-syms: __fpscr_values=0x09a61230 memset=0x0804b7cc _ZN16CGPolygonClipperI16CGHorizontalAxisEC1Eif=0x09312fd4 _ZN16CGPolygonClipperI14CGVerticalAxisEC1Eif=0x09312fe6 _ZNK16CGPolygonClipperI16CGHorizontalAxisE4clipEP15SGPolygonVertexRiS4_=0x09317ee4 _ZNK16CGPolygonClipperI14CGVerticalAxisE4clipEP15SGPolygonVertexRiS4_=0x09318170 */
#include "CGPolygonClipper.h"
#include "CGGRJobContext.h"
#include "CGGlobeRenderer.h"

extern "C" float fabsf(float value) __asm__("FUN_08049f68");

struct SGPolygonArea {
    SGGRPosition corner(unsigned corner) const __asm__("FUN_092cfd8c");

    SGGRPosition m_from;
    SGGRPosition m_to;
};

struct SGPolygonTile {
    int m_0[5];
    SGGRJobTransform m_transform;
    int m_68;
    SGPolygonArea m_area;
    int m_88[44];
    int m_isEmpty;
};

float triangleArea(const SGPolygonVector &a, const SGPolygonVector &b)
{
    return fabsf(a.m_x * b.m_y - a.m_y * b.m_x) * 0.5f;
}

float CGGlobeRendererBase::polygonArea(const SGPolygonVertex *polygon) const
{
    float area = 0;
    if (polygon) {
        const SGPolygonVertex *vertex = polygon->m_next;
        const SGPolygonVertex *next = vertex->m_next;
        if (int isLine = polygon == vertex || polygon == next)
            return area;
        SGPolygonVector side = *vertex - *polygon;
        while (next != polygon) {
            SGPolygonVector nextSide = *next - *polygon;
            area += triangleArea(side, nextSide);
            side = nextSide;
            next = next->m_next;
        }
    }
    return area;
}

void CGGlobeRendererBase::clipPolygon(SGPolygonVertex *&polygon, const SGPolygonTile *tile) const
{
    if (!tile)
        return;
    const SGPolygonArea &area = tile->m_area;
    SGGRJobTransform transform(tile->m_transform);
    SGGRPosition topLeft = (const CGGRTransform &)transform * area.corner(0);
    SGGRPosition bottomRight = (const CGGRTransform &)transform * area.corner(3);
    CGPolygonClipper<CGHorizontalAxis> left(0, topLeft.m_x);
    CGPolygonClipper<CGHorizontalAxis> right(1, bottomRight.m_x);
    CGPolygonClipper<CGVerticalAxis> top(0, topLeft.m_y);
    CGPolygonClipper<CGVerticalAxis> bottom(1, bottomRight.m_y);
    int isInside;
    int isOutside;
    polygon = left.clip(polygon, isInside, isOutside);
    polygon = right.clip(polygon, isInside, isOutside);
    polygon = top.clip(polygon, isInside, isOutside);
    polygon = bottom.clip(polygon, isInside, isOutside);
}

int CGGlobeRendererBase::isCovered(const SGPolygonVertex *polygon, const SGPolygonTile *const *tiles, unsigned count) const
{
    if (int isValid = polygon && tiles) {
        float coveredArea = 0;
        float area = polygonArea(polygon);
        for (unsigned i = 0; i < count; i++) {
            if (!tiles[i]->m_isEmpty) {
                SGPolygonVertex *part = copyPolygon(polygon);
                clipPolygon(part, tiles[i]);
                coveredArea += polygonArea(part);
                if (part)
                    deletePolygon(part);
            }
        }
        if (area * 0.99f > coveredArea)
            return 0;
    }
    return 1;
}
