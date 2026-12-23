/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new */
/* asmtree-syms: __fpscr_values=0x09a61230 _Znwj=0x0807e738 _ZdlPv=0x0807e414 _ZN15SGPolygonVertexC1EPKS_S1_f=0x093c55c8 _ZNK16CGPolygonClipperI16CGHorizontalAxisE8classifyEP15SGPolygonVertexRiS4_RS3_S5_S5_S5_=0x09317d3c _ZNK16CGPolygonClipperI16CGHorizontalAxisE9intersectEPK15SGPolygonVertexS4_=0x09317de8 _ZNK16CGPolygonClipperI16CGHorizontalAxisE3cutEPK15SGPolygonVertexS4_=0x09317e54 _ZNK16CGPolygonClipperI16CGHorizontalAxisE8simplifyEP15SGPolygonVertex=0x09316d80 _ZNK16CGPolygonClipperI16CGHorizontalAxisE4clipEP15SGPolygonVertexRiS4_=0x09317ee4 _ZNK16CGPolygonClipperI14CGVerticalAxisE8classifyEP15SGPolygonVertexRiS4_RS3_S5_S5_S5_=0x09317fb8 _ZNK16CGPolygonClipperI14CGVerticalAxisE9intersectEPK15SGPolygonVertexS4_=0x0931806c _ZNK16CGPolygonClipperI14CGVerticalAxisE3cutEPK15SGPolygonVertexS4_=0x093180e0 _ZNK16CGPolygonClipperI14CGVerticalAxisE8simplifyEP15SGPolygonVertex=0x09316dfc _ZNK16CGPolygonClipperI14CGVerticalAxisE4clipEP15SGPolygonVertexRiS4_=0x09318170 */
#include "CGPolygonClipper.h"

enum { LineVertexCount = 2 };

template <class Axis>
void CGPolygonClipper<Axis>::classify(SGPolygonVertex *polygon, int &isInside, int &isOutside, SGPolygonVertex *&lastInside, SGPolygonVertex *&firstOutside, SGPolygonVertex *&lastOutside, SGPolygonVertex *&firstInside) const
{
    lastInside = 0;
    lastOutside = 0;
    SGPolygonVertex *vertex = polygon;
    SGPolygonVertex *next;
    int wasContained = contains(*vertex);
    isOutside = 1;
    isInside = 1;
    do {
        next = vertex->m_next;
        int isContained = contains(*next);
        if (isContained) {
            isOutside = 0;
            if (!wasContained) {
                lastOutside = vertex;
                firstInside = next;
            }
        } else {
            isInside = 0;
            if (wasContained) {
                lastInside = vertex;
                firstOutside = next;
            }
        }
        vertex = next;
        wasContained = isContained;
    } while (next != polygon);
    if (!isInside && !isOutside && (!lastInside || !lastOutside)) {
        isInside = 0;
        isOutside = 1;
    }
}

template <class Axis>
SGPolygonVertex *CGPolygonClipper<Axis>::intersect(const SGPolygonVertex *a, const SGPolygonVertex *b) const
{
    float distance = Axis::value(*b) - Axis::value(*a);
    float ratio = distance != 0 ? (m_limit - Axis::value(*a)) / distance : 0;
    return new SGPolygonVertex(a, b, ratio);
}

template <class Axis>
SGPolygonVertex *CGPolygonClipper<Axis>::cut(const SGPolygonVertex *a, const SGPolygonVertex *b) const
{
    SGPolygonVertex *vertex;
    if (*a < *b)
        vertex = intersect(a, b);
    else
        vertex = intersect(b, a);
    if (*vertex == *a)
        *vertex = *a;
    else if (*vertex == *b)
        *vertex = *b;
    return vertex;
}

template <class Axis> SGPolygonVertex *CGPolygonClipper<Axis>::simplify(SGPolygonVertex *polygon) const
{
    int count = 0;
    do {
        SGPolygonVertex *next = polygon->m_next;
        if (polygon == next) {
            delete polygon;
            return 0;
        }
        if (*polygon == *next) {
            polygon->m_next = next->m_next;
            delete next;
        } else {
            polygon = next;
        }
        count++;
    } while (count <= LineVertexCount);
    if (polygon->count() <= LineVertexCount) {
        deletePolygon(polygon);
        polygon = 0;
    }
    return polygon;
}

template <class Axis>
SGPolygonVertex *CGPolygonClipper<Axis>::clip(SGPolygonVertex *polygon, int &isInside, int &isOutside) const
{
    if (!polygon)
        return 0;
    if (polygon->count() <= LineVertexCount) {
        deletePolygon(polygon);
        return 0;
    }
    SGPolygonVertex *lastInside;
    SGPolygonVertex *firstOutside;
    SGPolygonVertex *lastOutside;
    SGPolygonVertex *firstInside;
    classify(polygon, isInside, isOutside, lastInside, firstOutside, lastOutside, firstInside);
    if (isInside)
        return polygon;
    if (isOutside) {
        deletePolygon(polygon);
        return 0;
    }
    SGPolygonVertex *leaving = cut(lastInside, firstOutside);
    SGPolygonVertex *entering = cut(lastOutside, firstInside);
    lastInside->m_next = leaving;
    leaving->m_next = entering;
    entering->m_next = firstInside;
    SGPolygonVertex *vertex = firstOutside;
    while (vertex != firstInside) {
        SGPolygonVertex *next = vertex->m_next;
        delete vertex;
        vertex = next;
    }
    return simplify(lastInside);
}

template class CGPolygonClipper<CGHorizontalAxis>;
template class CGPolygonClipper<CGVerticalAxis>;
