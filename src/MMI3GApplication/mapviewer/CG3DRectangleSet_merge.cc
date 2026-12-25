/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: __fpscr_values=0x09a61230 _ZN13CG3DRectangle5uniteERKS_=0x08d0cfbc _ZN13CG3DRectangleC1Eiiii=0x08d0b664 _ZN13CG3DRectangleC1Ev=0x08d0b728 _ZN16CG3DRectangleSet10wastedAreaEiRK7CGPixel=0x08d0bcac _ZN16CG3DRectangleSet11smallerAreaERK13CG3DRectangleS2_=0x08d0bc60 _ZN16CG3DRectangleSet12adjacentEdgeERK13CG3DRectangleS2_=0x08d0b7dc _ZN16CG3DRectangleSet12edgeCollapseEv=0x08d0c410 _ZN16CG3DRectangleSet12splitColumnsERK13CG3DRectangleRK7CGPixelRS0_S6_=0x08d0bbd8 _ZN16CG3DRectangleSet12subtractFromER7CHBListI13CG3DRectangleE=0x08d0c824 _ZN16CG3DRectangleSet13isOverlappingERK13CG3DRectangleS2_=0x08d0b7a2 _ZN16CG3DRectangleSet3addERK13CG3DRectangle=0x08d0cb90 _ZN16CG3DRectangleSet5mergeERK13CG3DRectangle=0x08d0cffc _ZN16CG3DRectangleSet5splitEiRK7CGPixel=0x08d0d108 _ZN16CG3DRectangleSet8findBestERK7CGPixel=0x08d0bd44 _ZN16CG3DRectangleSet9isCoveredERK13CG3DRectangleS2_=0x08d0c734 _ZN16CG3DRectangleSet9splitRowsERK13CG3DRectangleRK7CGPixelRS0_S6_=0x08d0bb50 _ZN7CHBListI13CG3DRectangleE6insertEiiPKS0_=0x08d0c2d0 _ZN13CG3DRectangleC1ERK7CGPixelS2_=0x08d0b784 _ZN13CG3DRectangle7includeERK7CGPixel=0x08d0ba20 _ZN7CHBListI13CG3DRectangleE6removeEii=0x08d0badc _ZN7CHBListI13CG3DRectangleEC1Ev=0x08d0b750 _ZN7CHBListI13CG3DRectangleED1Ev=0x08d0b624 _ZN7CHBListI13CG3DRectangleEixEi=0x08d0b970 _ZNK13CG3DRectangle4sizeEv=0x08d0bab8 _ZNK13CG3DRectangle8containsERK9CG3DPoint=0x08d0c6e8 */
#include "CG3DRectangleSet.h"

extern const int maximumInt __asm__("d_098336f0");

template <> void CG3DRectangleList::insert(int index, int n, const CG3DRectangle *values);
template <> void CG3DRectangleList::remove(int first, int last);

int CG3DRectangleSet::isOverlapping(const CG3DRectangle &a, const CG3DRectangle &b)
{
    int isOverlapping = 0;
    if (a.left() < b.right() && a.right() > b.left() && a.top() < b.bottom() && a.bottom() > b.top())
        isOverlapping = 1;
    return isOverlapping;
}

int CG3DRectangleSet::adjacentEdge(const CG3DRectangle &a, const CG3DRectangle &b)
{
    if (a.left() == b.left() && a.right() == b.right() && a.top() == b.bottom())
        return CG3DRectangle::Top;
    if (a.left() == b.left() && a.right() == b.right() && a.bottom() == b.top())
        return CG3DRectangle::Bottom;
    if (a.top() == b.top() && a.bottom() == b.bottom() && a.right() == b.left())
        return CG3DRectangle::Left;
    if (a.top() == b.top() && a.bottom() == b.bottom() && a.left() == b.right())
        return CG3DRectangle::Right;
    return CG3DRectangle::NotAdjacent;
}

int CG3DRectangleSet::isCovered(const CG3DRectangle &outer, const CG3DRectangle &inner)
{
    if (outer.left() == inner.left() && outer.right() == inner.right() && outer.top() == inner.top()
        && outer.bottom() == inner.bottom())
        return 1;
    CG3DPoint topLeft(inner.left(), inner.top());
    CG3DPoint topRight(inner.right(), inner.top());
    CG3DPoint bottomRight(inner.right(), inner.bottom());
    CG3DPoint bottomLeft(inner.left(), inner.bottom());
    int isCovered = 0;
    if (outer.contains(topLeft) && outer.contains(topRight) && outer.contains(bottomRight)
        && outer.contains(bottomLeft))
        isCovered = 1;
    return isCovered;
}

void CG3DRectangleSet::splitRows(const CG3DRectangle &area, const CGPixel &size, CG3DRectangle &side,
                                 CG3DRectangle &below)
{
    side = CG3DRectangle(area.left() + size.x(), area.top(), area.right(), area.top() + size.y());
    below = CG3DRectangle(area.left(), area.top() + size.y(), area.right(), area.bottom());
}

void CG3DRectangleSet::splitColumns(const CG3DRectangle &area, const CGPixel &size, CG3DRectangle &below,
                                    CG3DRectangle &side)
{
    below = CG3DRectangle(area.left(), area.top() + size.y(), area.left() + size.x(), area.bottom());
    const int &width = size.m_x;
    side = CG3DRectangle(area.left() + width, area.top(), area.right(), area.bottom());
}

int CG3DRectangleSet::smallerArea(const CG3DRectangle &a, const CG3DRectangle &b)
{
    int areaA = a.area();
    int areaB = b.area();
    int smallest = areaA;
    if (areaA >= areaB)
        smallest = areaB;
    return smallest;
}

int CG3DRectangleSet::findBest(const CGPixel &size)
{
    int best = maximumInt;
    int index = -1;
    int count = m_count;
    for (int i = 0; i < count; i++) {
        if (int isFitting = (*this)[i].size().x() >= size.x() && (*this)[i].size().y() >= size.y()) {
            int waste = wastedArea(i, size);
            if (waste < best) {
                best = waste;
                index = i;
            }
        }
    }
    return index;
}

void CG3DRectangleSet::add(const CG3DRectangle &rectangle)
{
    if (rectangle.left() >= rectangle.right() || rectangle.top() >= rectangle.bottom())
        return;
    if (isEmpty()) {
        insert(0, 1, &rectangle);
    } else {
        CG3DRectangleList parts;
        parts.insert(parts.m_count, 1, &rectangle);
        while (!subtractFrom(parts))
            ;
        for (int i = 0; i < parts.m_count; i++)
            insert(m_count, 1, &parts[i]);
        edgeCollapse();
    }
}

void CG3DRectangleSet::merge(const CG3DRectangle &rectangle)
{
    CGPixel size = rectangle.size();
    if (size.x() <= 0 || size.y() <= 0)
        return;
    if (m_count == 0) {
        insert(0, 1, &rectangle);
    } else {
        CG3DRectangle merged = rectangle;
        bool isMerged;
        do {
            isMerged = false;
            int count = m_count;
            for (int i = 0; i < count; i++) {
                const CG3DRectangle &area = (*this)[i];
                if (area.left() == rectangle.left() && area.right() == rectangle.right()
                    && area.top() == rectangle.top() && area.bottom() == rectangle.bottom())
                    return;
                if (adjacentEdge((*this)[i], rectangle)) {
                    merged.unite((*this)[i]);
                    remove(i, i);
                    isMerged = true;
                    break;
                }
            }
        } while (isMerged);
        insert(m_count, 1, &merged);
    }
}

void CG3DRectangleSet::split(int index, const CGPixel &size)
{
    const CG3DRectangle &area = (*this)[index];
    CG3DRectangle side;
    CG3DRectangle below;
    splitRows(area, size, side, below);
    int rowsArea = smallerArea(side, below);
    CG3DRectangle belowColumn;
    CG3DRectangle sideColumn;
    splitColumns(area, size, belowColumn, sideColumn);
    int columnsArea = smallerArea(belowColumn, sideColumn);
    remove(index, index);
    if (rowsArea < columnsArea) {
        merge(side);
        merge(below);
    } else {
        merge(belowColumn);
        merge(sideColumn);
    }
}

static inline int isFilled(const CG3DRectangle &area)
{
    return area.left() < area.right() && area.top() < area.bottom();
}

static inline int isEqual(const CG3DRectangle &a, const CG3DRectangle &b)
{
    return a.left() == b.left() && a.right() == b.right() && a.top() == b.top() && a.bottom() == b.bottom();
}

int CG3DRectangleSet::subtractFrom(CG3DRectangleList &parts)
{
    int isDone = 1;
    if (!parts.m_count)
        return 1;
    for (int index = parts.m_count - 1; index >= 0; index--) {
        CG3DRectangle part = parts[index];
        for (int i = 0; i < m_count; i++) {
            int isSplit = 0;
            if (isEqual((*this)[i], part) || isCovered((*this)[i], part)) {
                parts.remove(index, index);
                break;
            }
            if (isOverlapping((*this)[i], part)) {
                if (part.left() < (*this)[i].left()) {
                    CGPixel from(part.left(), part.top());
                    CGPixel to((*this)[i].left(), part.bottom());
                    CG3DRectangle rest(from, to);
                    if (isFilled(rest)) {
                        parts.insert(parts.m_count, 1, &rest);
                        isDone = 0;
                        isSplit = 1;
                    }
                }
                if (part.top() < (*this)[i].top()) {
                    CG3DRectangle rest;
                    if (part.left() > (*this)[i].left())
                        rest.include(CGPixel(part.left(), part.top()));
                    else
                        rest.include(CGPixel((*this)[i].left(), part.top()));
                    if (part.right() > (*this)[i].right())
                        rest.include(CGPixel((*this)[i].right(), (*this)[i].top()));
                    else
                        rest.include(CGPixel(part.right(), (*this)[i].top()));
                    if (isFilled(rest)) {
                        parts.insert(parts.m_count, 1, &rest);
                        isDone = 0;
                        isSplit = 1;
                    }
                }
                if (part.right() > (*this)[i].right()) {
                    CGPixel from((*this)[i].right(), part.top());
                    CGPixel to(part.right(), part.bottom());
                    CG3DRectangle rest(from, to);
                    if (isFilled(rest)) {
                        parts.insert(parts.m_count, 1, &rest);
                        isDone = 0;
                        isSplit = 1;
                    }
                }
                if (part.bottom() > (*this)[i].bottom()) {
                    CG3DRectangle rest;
                    if (part.left() > (*this)[i].left())
                        rest.include(CGPixel(part.left(), (*this)[i].bottom()));
                    else
                        rest.include(CGPixel((*this)[i].left(), (*this)[i].bottom()));
                    if (part.right() > (*this)[i].right())
                        rest.include(CGPixel((*this)[i].right(), part.bottom()));
                    else
                        rest.include(CGPixel(part.right(), part.bottom()));
                    if (isFilled(rest)) {
                        parts.insert(parts.m_count, 1, &rest);
                        isDone = 0;
                        isSplit = 1;
                    }
                }
                if (isSplit) {
                    parts.remove(index, index);
                    break;
                }
            }
        }
    }
    return isDone;
}
