/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _Znwj=0x0807e738 _ZN15SGPolygonVertexC1ERK15SGPolygonVector=0x093c55a8 */
#include "CG3DRenderer.h"

struct SGPolygonVector {
    SGPolygonVector() : m_x(0), m_y(0) {}
    SGPolygonVector(float x, float y) : m_x(x), m_y(y) {}
    SGPolygonVector(const SGPolygonVector &other) : m_x(other.m_x), m_y(other.m_y) {}
    ~SGPolygonVector() {}

    float m_x;
    float m_y;
};

struct SGPolygonVertex : SGPolygonVector {
    SGPolygonVertex(const SGPolygonVector &position);

    SGPolygonVertex *m_next;
};

void deletePolygon(SGPolygonVertex *polygon) __asm__("FUN_093c566c");
void visibleCorners(const CG3DCamera *camera, SGPolygonVector *corners, int isFlat) __asm__("FUN_09335f64");

int CG3DRenderer::isAreaCovered(const SGPolygonTile *const *tiles, unsigned count) const
{
    int isAreaCovered = 0;
    if (m_projection) {
        SGPolygonVector corners[4];
        visibleCorners(m_projection, corners, 0);
        SGPolygonVertex *polygon = 0;
        SGPolygonVertex *previous = 0;
        for (int i = 0; i < 4; i++) {
            SGPolygonVertex *vertex = new SGPolygonVertex(SGPolygonVector(corners[i].m_x, corners[i].m_y));
            if (!i)
                polygon = vertex;
            else
                vertex->m_next = previous;
            previous = vertex;
        }
        if (polygon)
            polygon->m_next = previous;
        if (isCovered(polygon, tiles, count))
            isAreaCovered = 1;
        if (polygon)
            deletePolygon(polygon);
    }
    return isAreaCovered;
}
