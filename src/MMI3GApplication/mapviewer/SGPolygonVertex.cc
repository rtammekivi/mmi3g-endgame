/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -fcheck-new -fno-builtin-fabsf -fno-implicit-templates -Isrc/MMI3GApplication/hb */
/* asmtree-syms: __fpscr_values=0x09a61230 _Znwj=0x0807e738 _ZdlPv=0x0807e414 _ZN15SGPolygonVertexC1ERK15SGPolygonVector=0x093c55a8 _ZN15SGPolygonVertexC1EPKS_S1_f=0x093c55c8 _ZN13CG3DRectangle7includeERK7CGPixel=0x08d0ba20 fabsf=0x08049f68 */
#include "CGPolygonClipper.h"
#include "CG3DRectangleSet.h"

extern "C" float fabsf(float value);

void includePolygon(const SGPolygonVertex *polygon, CG3DRectangle &area) __asm__("FUN_093c5810");

static inline int isDifferent(const SGPolygonVertex *a, const SGPolygonVertex *b)
{
    return a != b;
}

static inline int isValid(const SGPolygonVertex *vertex)
{
    return vertex != 0;
}

SGPolygonVertex::SGPolygonVertex(const SGPolygonVertex *a, const SGPolygonVertex *b, float ratio) : SGPolygonVector(0, 0), m_next(0)
{
    if (isValid(a) & isValid(b))
        SGPolygonVector::operator=(*a * (1 - ratio) + *b * ratio);
}

void deletePolygon(SGPolygonVertex *polygon)
{
    SGPolygonVertex *vertex = polygon->m_next;
    while (isDifferent(vertex, polygon) & isValid(vertex)) {
        SGPolygonVertex *next = vertex->m_next;
        delete vertex;
        vertex = next;
    }
    delete polygon;
}

int SGPolygonVertex::operator==(const SGPolygonVertex &other) const
{
    if (!&other)
        return 0;
    SGPolygonVector difference = *this - other;
    return !(fabsf(difference.m_x) > 0) && !(fabsf(difference.m_y) > 0);
}

static inline float difference(float a, float b)
{
    return a - b;
}

int SGPolygonVertex::operator<(const SGPolygonVertex &other) const
{
    float distance = m_x - other.m_x;
    if (distance < 0)
        return 1;
    if (distance > 0)
        return 0;
    float y = m_y;
    float height = y - other.m_y;
    if (height < 0)
        return 1;
    return 0;
}

SGPolygonVertex *copyPolygon(const SGPolygonVertex *polygon)
{
    SGPolygonVertex *copy = new SGPolygonVertex(SGPolygonVector(*polygon));
    SGPolygonVertex *last = copy;
    const SGPolygonVertex *vertex = polygon->m_next;
    while (isDifferent(polygon, vertex) & isValid(vertex)) {
        SGPolygonVertex *next = new SGPolygonVertex(SGPolygonVector(*vertex));
        last->m_next = next;
        last = next;
        vertex = vertex->m_next;
    }
    if (vertex)
        last->m_next = copy;
    return copy;
}

void includePolygon(const SGPolygonVertex *polygon, CG3DRectangle &area)
{
    const SGPolygonVertex *vertex = polygon;
    do {
        area.include(CGPixel((int)vertex->m_x, (int)vertex->m_y));
        vertex = vertex->m_next;
    } while (vertex != polygon);
}
