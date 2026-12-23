/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fomit-frame-pointer -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _Znaj=0x0807e760 _ZdaPv=0x0807e79c memcpy=0x08049910 */
#include "../hb/CGHydraContainerServer.h"
#include "CGdbCoordinateRectSet.h"

extern const CGTraceInfo addInfo __asm__("d_0981e420");
extern const char boundsCondition[] __asm__("s_0981e3c0");
extern const char boundsText[] __asm__("s_0981e3dc");
extern const char rectsCondition[] __asm__("s_0981e414");
extern const char rectsText[] __asm__("s_0981e3f4");

void *operator new[](unsigned size) throw();

inline int isSearching(int index, int count, int merged)
{
    return (index < count) & (merged < 0);
}

inline int isEmptyRect(int xMin, int yMin, int xMax, int yMax)
{
    return (xMin >= xMax) | (yMin >= yMax);
}

void CGdbCoordinateRectSet::add(int xMin, int yMin, int xMax, int yMax)
{
    CGTraceScope scope(&addInfo);
    if (isEmptyRect(xMin, yMin, xMax, yMax))
        CGCHECK(2, &addInfo, 55, boundsCondition, (boundsText));
    if (m_count == 0) {
        m_bounds.m_left = xMin;
        m_bounds.m_bottom = yMin;
        m_bounds.m_right = xMax;
        m_bounds.m_top = yMax;
    } else {
        if (m_bounds.m_left > xMin)
            m_bounds.m_left = xMin;
        if (m_bounds.m_bottom > yMin)
            m_bounds.m_bottom = yMin;
        if (m_bounds.m_right < xMax)
            m_bounds.m_right = xMax;
        if (m_bounds.m_top < yMax)
            m_bounds.m_top = yMax;
    }
    if (!m_rects || m_count + 1 >= m_capacity) {
        int capacity = m_capacity * 2 + 10;
        SGdbCoordinateRect *newRects = new SGdbCoordinateRect[capacity];
        if (!newRects)
            CGCHECK(2, &addInfo, 78, rectsCondition, (rectsText));
        if (!newRects)
            return;
        if (m_rects) {
            for (int i = 0; i < m_count; i++)
                newRects[i] = m_rects[i];
            delete[] m_rects;
        }
        m_rects = newRects;
        m_capacity = capacity;
    }
    int index = m_count;
    m_rects[index].m_left = xMin;
    m_rects[index].m_bottom = yMin;
    m_rects[index].m_right = xMax;
    m_rects[index].m_top = yMax;
    m_count++;
    int i;
    for (;;) {
        int merged = -1;
        for (i = 0; isSearching(i, m_count, merged); i++) {
            if (i != index) {
                if (m_rects[i].m_left <= m_rects[index].m_left && m_rects[i].m_right >= m_rects[index].m_right && m_rects[i].m_bottom <= m_rects[index].m_bottom && m_rects[i].m_top >= m_rects[index].m_top) {
                    merged = i;
                } else if (m_rects[i].m_left == m_rects[index].m_right && m_rects[i].m_bottom == m_rects[index].m_bottom && m_rects[i].m_top == m_rects[index].m_top) {
                    m_rects[i].m_left = m_rects[index].m_left;
                    merged = i;
                } else if (m_rects[i].m_right == m_rects[index].m_left && m_rects[i].m_bottom == m_rects[index].m_bottom && m_rects[i].m_top == m_rects[index].m_top) {
                    m_rects[i].m_right = m_rects[index].m_right;
                    merged = i;
                } else if (m_rects[i].m_bottom == m_rects[index].m_top && m_rects[i].m_left == m_rects[index].m_left && m_rects[i].m_right == m_rects[index].m_right) {
                    m_rects[i].m_bottom = m_rects[index].m_bottom;
                    merged = i;
                } else if (m_rects[i].m_top == m_rects[index].m_bottom && m_rects[i].m_left == m_rects[index].m_left && m_rects[i].m_right == m_rects[index].m_right) {
                    m_rects[i].m_top = m_rects[index].m_top;
                    merged = i;
                }
            }
        }
        if (merged < 0)
            return;
        for (i = index + 1; i < m_count; i++)
            m_rects[i - 1] = m_rects[i];
        m_count--;
        if (merged < index)
            index = merged;
        else
            index = merged - 1;
    }
}
