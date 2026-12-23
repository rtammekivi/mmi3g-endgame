/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN7CHBListI13CG3DRectangleEixEi=0x08d0b970 _ZN7CHBListI13CG3DRectangleE6removeEii=0x08d0badc _ZN16CG3DRectangleSet3addERK13CG3DRectangle=0x08d0cb90 */
#include "CG3DRectangleSet.h"

template <> void CG3DRectangleList::remove(int first, int last);

void intersectRectangle(CG3DRectangle &rectangle, const CG3DRectangle &other) __asm__("FUN_093174e0");
void includeRectangle(CG3DRectangle &rectangle, const CScreenRect &area) __asm__("FUN_09313368");
int isOverlapping(CG3DRectangleList &rectangles, const CG3DRectangle &area) __asm__("FUN_09316cf0");
void clipRectangles(CG3DRectangleList &rectangles, const CG3DRectangle &area) __asm__("FUN_09317524");
void addRectangles(CG3DRectangleSet &set, CG3DRectangleList &rectangles) __asm__("FUN_0931a02c");

static inline int larger(int a, int b)
{
    if (a > b)
        return a;
    return b;
}

static inline int smaller(int a, int b)
{
    if (a < b)
        return a;
    return b;
}

void intersectRectangle(CG3DRectangle &rectangle, const CG3DRectangle &other)
{
    rectangle.m_topLeft.m_x = larger(rectangle.m_topLeft.m_x, other.m_topLeft.m_x);
    rectangle.m_topLeft.m_y = larger(rectangle.m_topLeft.m_y, other.m_topLeft.m_y);
    rectangle.bottomRight().m_x = smaller(rectangle.right(), other.right());
    rectangle.bottomRight().m_y = smaller(rectangle.bottom(), other.bottom());
}

void includeRectangle(CG3DRectangle &rectangle, const CScreenRect &area) __asm__("FUN_09313368");
int isOverlapping(CG3DRectangleList &rectangles, const CG3DRectangle &area) __asm__("FUN_09316cf0");
void clipRectangles(CG3DRectangleList &rectangles, const CG3DRectangle &area)
{
    for (int i = rectangles.count() - 1; i >= 0; i--) {
        intersectRectangle(rectangles[i], area);
        const CG3DRectangle &rectangle = rectangles[i];
        if (rectangle.left() >= rectangle.right() || rectangle.top() >= rectangle.bottom())
            rectangles.remove(i, i);
    }
}

void addRectangles(CG3DRectangleSet &set, CG3DRectangleList &rectangles)
{
    int count = rectangles.count();
    for (int i = 0; i < count; i++)
        set.add(rectangles[i]);
}

void includeRectangle(CG3DRectangle &rectangle, const CScreenRect &area)
{
    if (area.x() < rectangle.left())
        rectangle.m_topLeft.m_x = area.x();
    if (area.right() > rectangle.right())
        rectangle.bottomRight().m_x = area.right();
    if (area.y() < rectangle.top())
        rectangle.m_topLeft.m_y = area.y();
    if (area.bottom() > rectangle.bottom())
        rectangle.bottomRight().m_y = area.bottom();
}

static inline int isTouching(const CG3DRectangle &a, const CG3DRectangle b)
{
    return b.left() <= a.right() && b.top() <= a.bottom() && b.right() >= a.left() && b.bottom() >= a.top();
}

int isOverlapping(CG3DRectangleList &rectangles, const CG3DRectangle &area)
{
    if (area.left() < area.right() && area.top() < area.bottom()) {
        int count = rectangles.count();
        for (int i = 0; i < count; i++) {
            if (isTouching(rectangles[i], area))
                return 1;
        }
    }
    return 0;
}
