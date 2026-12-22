/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fomit-frame-pointer -Isrc/MMI3GApplication/hb */
/* asmtree-syms: memcpy=0x08049910 */
#include "../hb/CGHydraContainerServer.h"
#include "CGdbRawRouteContent.h"

extern const CGTraceInfo boundsInfo __asm__("d_0981c280");
extern const char boundsCondition[] __asm__("s_0981bf64");
extern const char boundsText[] __asm__("s_0981bfb8");

void CGdbRawRouteContent::buildBoxes()
{
    CGTraceMark mark;
    m_box.m_left = 0x7fffffff;
    m_box.m_bottom = 0x7fffffff;
    m_box.m_right = 0x80000000;
    m_box.m_top = 0x80000000;
    const SRoutePoint *points[4];
    points[0] = &m_start;
    points[1] = &m_end;
    points[2] = &m_backwardEnd;
    points[3] = &m_backwardStart;
    for (int i = 0; i < 4; i++) {
        const SRoutePoint *point = points[i];
        if (point->m_x || point->m_y) {
            if (point->m_x < m_box.m_left)
                m_box.m_left = point->m_x;
            if (point->m_y < m_box.m_bottom)
                m_box.m_bottom = point->m_y;
            if (point->m_x > m_box.m_right)
                m_box.m_right = point->m_x;
            if (point->m_y > m_box.m_top)
                m_box.m_top = point->m_y;
        }
    }
    if (m_vectorCount > 0) {
        int boxCount = (m_vectorCount + 127) >> 7;
        for (int i = 0; i < boxCount; i++) {
            SRouteBox *box = &boxes()[i];
            box->clear();
            int vector = i * 128;
            int last = vector + 128;
            if (last > m_vectorCount)
                last = m_vectorCount;
            for (; vector < last; vector++)
                box->add(vectors()[vector]);
            if (box->m_left < m_box.m_left)
                m_box.m_left = box->m_left;
            if (box->m_bottom < m_box.m_bottom)
                m_box.m_bottom = box->m_bottom;
            if (box->m_right > m_box.m_right)
                m_box.m_right = box->m_right;
            if (box->m_top > m_box.m_top)
                m_box.m_top = box->m_top;
        }
    }
    m_hasBoxes = 1;
}

void CGdbRawRouteContent::getBounds(unsigned iFromVectorIndex, unsigned iToVectorIndex, SRouteBox &box) const
{
    CGTraceScope scope(&boundsInfo);
    if (!m_vectorCount) {
        box.m_left = 0;
        box.m_bottom = 0;
        box.m_right = 0;
        box.m_top = 0;
        return;
    }
    if (!(iFromVectorIndex <= iToVectorIndex && static_cast<int>(iToVectorIndex) < m_vectorCount))
        CGCHECK(2, &boundsInfo, 142, boundsCondition, (boundsText, iFromVectorIndex, iToVectorIndex));
    box.clear();
    if (m_hasBoxes) {
        unsigned firstBox = (iFromVectorIndex + 127) >> 7;
        unsigned lastBox = iToVectorIndex >> 7;
        if (firstBox < lastBox) {
            unsigned firstVector = firstBox * 128;
            unsigned lastVector = lastBox * 128;
            unsigned i;
            for (i = iFromVectorIndex; i < firstVector; i++)
                box.add(vectors()[i]);
            for (i = firstBox; i < lastBox; i++)
                box.add(boxes()[i]);
            for (i = lastVector; i <= iToVectorIndex; i++)
                box.add(vectors()[i]);
            return;
        }
    }
    for (unsigned i = iFromVectorIndex; i <= iToVectorIndex; i++)
        box.add(vectors()[i]);
}

inline int greaterOf(int first, int second)
{
    if (first >= second)
        return first;
    return second;
}

inline int isPassing(int x, int y, int previousX, int previousY)
{
    return previousX != 2 && ((x != previousX) | (y != previousY)) && ((x != previousX) | (x == 0)) && ((y != previousY) | (y == 0));
}

int CGdbRawRouteContent::findVectorInArea(int left, int bottom, int right, int top, int margin, int isWithEnds)
{
    CGTraceMark mark;
    if (!m_hasBoxes)
        buildBoxes();
    int boxCount = (m_vectorCount + 127) >> 7;
    left -= margin;
    bottom -= margin;
    right += margin;
    top += margin;
    for (int i = 0; i < boxCount; i++) {
        const SRouteBox *source = &boxes()[i];
        SRouteBox box = *source;
        if (left <= box.m_right && bottom <= box.m_top && right >= box.m_left && top >= box.m_bottom) {
            int vector = i * 128;
            int last = vector + 128;
            if (last >= m_vectorCount)
                last = m_vectorCount;
            int previousX = 2;
            int previousY = 2;
            for (; vector < last; vector++) {
                const SRouteVector &position = vectors()[vector];
                int x = 0;
                int y = 0;
                if (position.m_x >= right)
                    x = 1;
                else if (position.m_x <= left)
                    x = -1;
                if (position.m_y >= top)
                    y = 1;
                else if (position.m_y < bottom)
                    y = -1;
                if ((x == 0 && y == 0) || isPassing(x, y, previousX, previousY)) {
                    if (vector == 0)
                        return 0;
                    return vector - 1;
                }
                previousX = x;
                previousY = y;
            }
        }
    }
    if (isWithEnds) {
        if ((m_backwardStart.m_x || m_backwardStart.m_y) && left <= m_backwardStart.m_x && right > m_backwardStart.m_x && bottom <= m_backwardStart.m_y && top > m_backwardStart.m_y) {
            int last = m_vectorCount - 1;
            return greaterOf(last, 0);
        }
        if ((m_start.m_x || m_start.m_y) && left <= m_start.m_x && right > m_start.m_x && bottom <= m_start.m_y && top > m_start.m_y)
            return 0;
    }
    return -1;
}
