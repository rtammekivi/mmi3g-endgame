/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN7CHBListI16CGTextureCornersEC1Ev=0x092afcfc _ZN7CHBListI16CGTextureCornersED1Ev=0x092afba8 _Z16hbListLowerBoundI14CGTextureEntry16CGTextureCompareEiPKT_iRS3_T0_=0x092b004c __fpscr_values=0x09a61230 _Znaj=0x0807e760 _ZdaPv=0x0807e79c _ZN16CGTextureCornersC1Ev=0x092afcc8 _ZN16CGTextureCornersC1Etttt=0x092b00e8 _Z10hbListCopyI16CGTextureCornersEvPT_PKS1_i=0x092b010c _ZN7CHBListI16CGTextureCornersE6insertEiiPKS0_=0x092b0b0c _ZN7CHBListI16CGTextureCornersE6removeEii=0x092b0c54 _ZN7CHBListI16CGTextureCornersEixEi=0x092afea4 _ZN9CHBStringD1Ev=0x08077774 printf=0x08048fc4 */
#include "CGTextureCorners.h"
#include "CHBString.h"

void hbErrorLog(int code, int level, const char *format, ...) __asm__("FUN_08082e60");
extern "C" int printf(const char *format, ...);

extern const char edgeCollapseError[] __asm__("s_09a02858");
extern const char errorReturned[] __asm__("s_09a02880");
extern const char textLine[] __asm__("s_09a028a4");
extern const unsigned short largestWaste __asm__("d_098336ec");

template <class T> void hbListCopy(T *to, const T *from, int count)
{
    int isInvalid = to == 0 || from == 0 || count < 0;
    if (isInvalid) {
        hbAssertFailed(51, textureManagerFile);
        return;
    }
    while (count-- > 0)
        to[count] = from[count];
}

template <> CHBList<CGTextureCorners>::CHBList();
template <> CHBList<CGTextureCorners>::~CHBList();
template <> CGTextureCorners &CHBList<CGTextureCorners>::operator[](int i);

SGTextureCorner SGTextureCorner::operator-(const SGTextureCorner &other) const
{
    int left = other.m_x;
    int x = m_x - left;
    int top = other.m_y;
    return SGTextureCorner(x, m_y - top);
}

CGTextureCorners::CGTextureCorners(unsigned short left, unsigned short top, unsigned short right, unsigned short bottom)
    : m_from(left, top), m_to(right, bottom)
{
}

template void hbListCopy(CGTextureCorners *to, const CGTextureCorners *from, int count);

template int hbListLowerBound(const CGTextureEntry *entries, int count, const CGTextureEntry &entry, CGTextureCompare compare);

void CGTextureAreaList::splitBeside(const CGTextureCorners &area, const SGTextureSize &size, CGTextureCorners &first, CGTextureCorners &second)
{
    first = CGTextureCorners(area.m_from.x() + size.m_width, area.m_from.y(), area.m_to.x(), area.m_from.y() + size.m_height);
    second = CGTextureCorners(area.m_from.x(), area.m_from.y() + size.m_height, area.m_to.x(), area.m_to.y());
}

void CGTextureAreaList::splitBelow(const CGTextureCorners &area, const SGTextureSize &size, CGTextureCorners &first, CGTextureCorners &second)
{
    first = CGTextureCorners(area.m_from.x(), area.m_from.y() + size.m_height, area.m_from.x() + size.m_width, area.m_to.y());
    second = CGTextureCorners(area.m_from.x() + size.m_width, area.m_from.y(), area.m_to.x(), area.m_to.y());
}

static inline unsigned short surface(const SGTextureCorner &size)
{
    return size.x() * size.y();
}

unsigned short CGTextureAreaList::smaller(const CGTextureCorners &first, const CGTextureCorners &second)
{
    unsigned area = surface(first.size());
    unsigned otherArea = surface(second.size());
    unsigned result = area;
    if (area >= otherArea)
        result = otherArea;
    return result;
}

int CGTextureAreaList::findBest(const SGTextureSize &size)
{
    unsigned leastWaste = largestWaste;
    int best = -1;
    int count = m_count;
    for (int i = 0; i < count; i++) {
        if ((*this)[i].size().x() >= size.m_width) {
            if ((*this)[i].size().y() >= size.m_height) {
                unsigned current = waste(i, size);
                if (current < leastWaste) {
                    leastWaste = current;
                    best = i;
                }
            }
        }
    }
    return best;
}

unsigned short SGTextureCorner::operator[](int axis) const
{
    switch (axis) {
    case 0:
        return m_x;
    case 1:
        return m_y;
    default:
        hbAssertFailed(318, textureManagerFile);
        return 0;
    }
}

void CGTextureCorners::add(const SGTextureCorner &corner)
{
    for (int axis = 0; axis < 2; axis++) {
        unsigned value = corner[axis];
        if (value < m_from[axis])
            m_from[axis] = value;
        if (value > m_to[axis])
            m_to[axis] = value;
    }
}

template void CHBList<CGTextureCorners>::insert(int index, int count, const CGTextureCorners *values);
template void CHBList<CGTextureCorners>::remove(int first, int last);

static inline void hbCheckPrint(CHBString &text)
{
    hbErrorLog(0, 1, text.c_str());
    printf(textLine, text.c_str());
}

static inline void replaceAreas(CGTextureAreaList &areas, int i, int j, const SGTextureCorner &from, const SGTextureCorner &to)
{
    CGTextureCorners united(from, to);
    areas.remove(i, i);
    if (i < j)
        areas.remove(j - 1, j - 1);
    if (i > j)
        areas.remove(j, j);
    areas.insert(areas.count(), 1, &united);
}

int CGTextureAreaList::mergeNeighbours()
{
    bool isDone;
    do {
        isDone = true;
        for (int i = 0; i < m_count; i++) {
            bool isMerged = false;
            for (int j = 0; j < m_count; j++) {
                if (i == j)
                    continue;
                const CGTextureCorners &other = (*this)[j];
                int side = CGTextureCorners::commonSide(this, (*this)[i], other);
                if (side) {
                    switch (side) {
                    case 1:
                        replaceAreas(*this, i, j, SGTextureCorner((*this)[j].left(), (*this)[j].top()),
                                     SGTextureCorner((*this)[i].right(), (*this)[i].bottom()));
                        isMerged = true;
                        isDone = false;
                        break;
                    case 3:
                        replaceAreas(*this, i, j, SGTextureCorner((*this)[i].left(), (*this)[i].top()),
                                     SGTextureCorner((*this)[j].right(), (*this)[j].bottom()));
                        isMerged = true;
                        isDone = false;
                        break;
                    case 2:
                        replaceAreas(*this, i, j, SGTextureCorner((*this)[i].left(), (*this)[i].top()),
                                     SGTextureCorner((*this)[j].right(), (*this)[j].bottom()));
                        isMerged = true;
                        isDone = false;
                        break;
                    case 4:
                        replaceAreas(*this, i, j, SGTextureCorner((*this)[j].left(), (*this)[j].top()),
                                     SGTextureCorner((*this)[i].right(), (*this)[i].bottom()));
                        isMerged = true;
                        isDone = false;
                        break;
                    default: {
                        CHBString text;
                        text.format(errorReturned, textureManagerFile, 729, edgeCollapseError);
                        hbCheckPrint(text);
                    }
                    }
                }
                if (isMerged)
                    break;
            }
            if (isMerged)
                break;
        }
    } while (!isDone);
    return 0;
}

void CGTextureAreaList::add(const CGTextureCorners &area)
{
    SGTextureCorner size = area.size();
    if (!size.m_x || !size.m_y)
        return;
    if (!m_count) {
        insert(0, 1, &area);
        return;
    }
    CGTextureCorners united = area;
    int isChanged;
    do {
        isChanged = 0;
        int count = m_count;
        for (int i = 0; i < count; i++) {
            if ((*this)[i] == area)
                return;
            if (CGTextureCorners::commonSide(this, (*this)[i], area)) {
                united.unite((*this)[i]);
                remove(i, i);
                isChanged = 1;
                break;
            }
        }
    } while (isChanged);
    insert(m_count, 1, &united);
}

void CGTextureAreaList::split(int index, const SGTextureSize &size)
{
    const CGTextureCorners &area = (*this)[index];
    CGTextureCorners right;
    CGTextureCorners below;
    splitBeside(area, size, right, below);
    int besideArea = smaller(right, below);
    CGTextureCorners first;
    CGTextureCorners second;
    splitBelow(area, size, first, second);
    int belowArea = smaller(first, second);
    remove(index, index);
    if (besideArea < belowArea) {
        add(right);
        add(below);
    } else {
        add(first);
        add(second);
    }
}

void CGTextureAreaList::release(const CGTextureCorners &area)
{
    if (area.left() >= area.right() || area.top() >= area.bottom())
        return;
    if (isEmpty()) {
        insert(0, 1, &area);
    } else {
        CHBList<CGTextureCorners> parts;
        parts.insert(parts.m_count, 1, &area);
        while (!subtractFrom(parts))
            ;
        for (int i = 0; i < parts.m_count; i++)
            insert(m_count, 1, &parts[i]);
        mergeNeighbours();
    }
}

int CGTextureCorners::contains(const SGTexturePoint &position) const
{
    int isInside = 0;
    if (position.x() >= m_from.x() && position.x() <= m_to.x() && position.y() >= m_from.y() && position.y() <= m_to.y())
        isInside = 1;
    return isInside;
}

int CGTextureAreaList::isCovered(const CGTextureCorners &outer, const CGTextureCorners &inner)
{
    if (outer.left() == inner.left() && outer.right() == inner.right() && outer.top() == inner.top() && outer.bottom() == inner.bottom())
        return 1;
    SGTexturePoint topLeft(inner.left(), inner.top());
    SGTexturePoint topRight(inner.right(), inner.top());
    SGTexturePoint bottomRight(inner.right(), inner.bottom());
    SGTexturePoint bottomLeft(inner.left(), inner.bottom());
    int isCovered = 0;
    if (outer.contains(topLeft) && outer.contains(topRight) && outer.contains(bottomRight) && outer.contains(bottomLeft))
        isCovered = 1;
    return isCovered;
}

int CGTextureAreaList::subtractFrom(CHBList<CGTextureCorners> &parts)
{
    int isDone = 1;
    if (!parts.m_count)
        return 1;
    for (int index = parts.m_count - 1; index >= 0; index--) {
        CGTextureCorners part = parts[index];
        for (int i = 0; i < m_count; i++) {
            int isSplit = 0;
            if ((*this)[i] == part || isCovered((*this)[i], part)) {
                parts.remove(index, index);
                break;
            }
            if (CGTextureCorners::isOverlapping(this, (*this)[i], part)) {
                if (part.left() < (*this)[i].left()) {
                    SGTextureCorner from(part.left(), part.top());
                    SGTextureCorner to((*this)[i].left(), part.bottom());
                    CGTextureCorners rest(from, to);
                    if (rest.left() < rest.right() && rest.top() < rest.bottom()) {
                        parts.insert(parts.m_count, 1, &rest);
                        isDone = 0;
                        isSplit = 1;
                    }
                }
                if (part.top() < (*this)[i].top()) {
                    CGTextureCorners rest;
                    if (part.left() > (*this)[i].left())
                        rest.add(SGTextureCorner(part.left(), part.top()));
                    else
                        rest.add(SGTextureCorner((*this)[i].left(), part.top()));
                    if (part.right() > (*this)[i].right())
                        rest.add(SGTextureCorner((*this)[i].right(), (*this)[i].top()));
                    else
                        rest.add(SGTextureCorner(part.right(), (*this)[i].top()));
                    if (rest.left() < rest.right() && rest.top() < rest.bottom()) {
                        parts.insert(parts.m_count, 1, &rest);
                        isDone = 0;
                        isSplit = 1;
                    }
                }
                if (part.right() > (*this)[i].right()) {
                    SGTextureCorner from((*this)[i].right(), part.top());
                    SGTextureCorner to(part.right(), part.bottom());
                    CGTextureCorners rest(from, to);
                    if (rest.left() < rest.right() && rest.top() < rest.bottom()) {
                        parts.insert(parts.m_count, 1, &rest);
                        isDone = 0;
                        isSplit = 1;
                    }
                }
                if (part.bottom() > (*this)[i].bottom()) {
                    CGTextureCorners rest;
                    if (part.left() > (*this)[i].left())
                        rest.add(SGTextureCorner(part.left(), (*this)[i].bottom()));
                    else
                        rest.add(SGTextureCorner((*this)[i].left(), (*this)[i].bottom()));
                    if (part.right() > (*this)[i].right())
                        rest.add(SGTextureCorner((*this)[i].right(), part.bottom()));
                    else
                        rest.add(SGTextureCorner(part.right(), part.bottom()));
                    if (rest.left() < rest.right() && rest.top() < rest.bottom()) {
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
