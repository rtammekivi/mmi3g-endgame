/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN16CG3DRectangleSet3cutERK13CG3DRectangle=0x0931a074 _ZN7CHBListI13CG3DRectangleEixEi=0x08d0b970 _ZN16CG3DRectangleSet9isCoveredERK13CG3DRectangleS2_=0x08d0c734 _ZN7CHBListI13CG3DRectangleE6removeEii=0x08d0badc _ZN16CG3DRectangleSet13isOverlappingERK13CG3DRectangleS2_=0x08d0b7a2 _ZN13CG3DRectangleC1ERK7CGPixelS2_=0x08d0b784 _ZN7CHBListI13CG3DRectangleE6insertEiiPKS0_=0x08d0c2d0 _ZN13CG3DRectangleC1Ev=0x08d0b728 _ZN13CG3DRectangle7includeERK7CGPixel=0x08d0ba20 */
#include "CG3DRectangleSet.h"

template <> void CG3DRectangleList::insert(int index, int n, const CG3DRectangle *values);
template <> void CG3DRectangleList::remove(int first, int last);

static inline int isEqual(const CG3DRectangle &a, const CG3DRectangle &b)
{
    return a.left() == b.left() && a.right() == b.right() && a.top() == b.top() && a.bottom() == b.bottom();
}

static inline int isFilled(const CG3DRectangle &area)
{
    return area.left() < area.right() && area.top() < area.bottom();
}

int CG3DRectangleSet::cut(const CG3DRectangle &area)
{
    int count = m_count;
    for (int i = 0; i < count; i++) {
        if (m_count < count)
            break;
        int isCut = 0;
        if (isEqual((*this)[i], area) || isCovered(area, (*this)[i])) {
            remove(i, i);
            i--;
            count--;
        } else if (isOverlapping((*this)[i], area)) {
            if (area.left() > (*this)[i].left()) {
                CGPixel topLeft((*this)[i].left(), (*this)[i].top());
                CGPixel bottomRight(area.left(), (*this)[i].bottom());
                CG3DRectangle part(topLeft, bottomRight);
                if (isFilled(part)) {
                    insert(m_count, 1, &part);
                    isCut = 1;
                }
            }
            if (area.top() > (*this)[i].top()) {
                CG3DRectangle part;
                if (area.left() > (*this)[i].left())
                    part.include(CGPixel(area.left(), (*this)[i].top()));
                else
                    part.include(CGPixel((*this)[i].left(), (*this)[i].top()));
                if (area.right() > (*this)[i].right())
                    part.include(CGPixel((*this)[i].right(), area.top()));
                else
                    part.include(CGPixel(area.right(), area.top()));
                if (isFilled(part)) {
                    insert(m_count, 1, &part);
                    isCut = 1;
                }
            }
            if (area.right() < (*this)[i].right()) {
                CGPixel topLeft(area.right(), (*this)[i].top());
                CGPixel bottomRight((*this)[i].right(), (*this)[i].bottom());
                CG3DRectangle part(topLeft, bottomRight);
                if (isFilled(part)) {
                    insert(m_count, 1, &part);
                    isCut = 1;
                }
            }
            if (area.bottom() < (*this)[i].bottom()) {
                CG3DRectangle part;
                if (area.left() > (*this)[i].left())
                    part.include(CGPixel(area.left(), area.bottom()));
                else
                    part.include(CGPixel((*this)[i].left(), area.bottom()));
                if (area.right() > (*this)[i].right())
                    part.include(CGPixel((*this)[i].right(), (*this)[i].bottom()));
                else
                    part.include(CGPixel(area.right(), (*this)[i].bottom()));
                if (isFilled(part)) {
                    insert(m_count, 1, &part);
                    isCut = 1;
                }
            }
            if (isCut) {
                remove(i, i);
                i--;
                count--;
            }
        }
    }
    return 1;
}
