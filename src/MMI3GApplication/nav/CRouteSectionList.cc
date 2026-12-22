/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav */
/* asmtree-syms: _ZN13CSectionPointC1Eii=0x082083a0 __movstrSI12_i4=0x0804d180 */
#include "CWayPosition.h"

struct CWayEnds {
    CWayPoint m_start;
    int m_values[14];
};

class CSectionPoint {
public:
    CSectionPoint() {}
    CSectionPoint(int way, int segment);
    void set(int way, int segment) __asm__("FUN_0820838c");
    int isEmpty() const __asm__("FUN_082099c4");

    int m_way;
    int m_segment;
    int m_offset;
};

class CSectionBounds {
public:
    void clear() __asm__("FUN_082099e0");
    void append(const CSectionPoint &point) __asm__("FUN_08209a70");
    void getCenter(CSectionPoint *center) __asm__("FUN_08209b94");

private:
    int m_values[3];
};

class CWayStreamIterator {
public:
    int getIndex() __asm__("FUN_0821bff4");
    int getWay() __asm__("FUN_0821c008");
    int isValid() __asm__("FUN_0821c06c");
    void seekTo(int index) __asm__("FUN_0822aa54");
    CWayStreamIterator &operator++() __asm__("FUN_0822ac30");
};

int readWayEnds(int way, CWayEnds *ends) __asm__("FUN_08223fb8");
int getDistance(const CSectionPoint *first, const CSectionPoint *second) __asm__("FUN_0827c6ac");

class CRouteSectionList {
public:
    void read(CWayStreamIterator *iterator, int start) __asm__("FUN_0822c82c");

private:
    int m_values[8];
    CSectionPoint m_center;
    unsigned int m_maximum;
    unsigned int m_count;
    int m_start;
    CSectionBounds m_bounds;
    CSectionPoint m_points[121];
    int m_sectionCount;
    int m_values2[2740];
    int m_distance;
    int m_maximumDistance;
    int m_readCount;
    int m_values3[3];
    int m_wayCount;
};

void CRouteSectionList::read(CWayStreamIterator *iterator, int start)
{
    m_sectionCount = 0;
    m_count = 0;
    m_readCount = 0;
    m_start = start;
    if (iterator->getIndex() != start)
        iterator->seekTo(start);
    m_bounds.clear();
    int way = iterator->getWay();
    while (iterator->isValid() && way && m_count < m_maximum) {
        m_count++;
        m_wayCount++;
        CWayEnds ends;
        if (readWayEnds(way, &ends)) {
            CSectionPoint point(ends.m_start.m_wayId, ends.m_start.m_segment);
            if (!point.isEmpty())
                m_bounds.append(point);
            m_points[m_count] = point;
        } else {
            m_points[m_count].set(0, 0);
        }
        ++*iterator;
        way = iterator->getWay();
    }
    m_bounds.getCenter(&m_center);
    m_distance = getDistance(&m_center, m_points);
    if (m_distance > m_maximumDistance)
        m_maximumDistance = m_distance;
}
