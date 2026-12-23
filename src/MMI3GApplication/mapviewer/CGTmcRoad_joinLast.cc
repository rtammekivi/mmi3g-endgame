/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer */
#include "CGTmcRoad.h"

struct CGTmcRoadList {
    CGTmcRoad &at(int index) __asm__("FUN_09333020");
    int count() const { return m_count; }

    int m_count;
};

class CGTmcRoadJoiner {
public:
    int join(CGTmcRoad &road, CGTmcRoad &next) const __asm__("FUN_0934a08c");
    void reverse(CGTmcRoad &road) const __asm__("FUN_09349fe4");
    void joinLast(int index, CGTmcRoadList &roads) const __asm__("FUN_0934a168");
};

static inline int operator==(const CGTmcPoint &left, const CGTmcPoint &right)
{
    return left.m_x == right.m_x && left.m_y == right.m_y;
}

static inline CGTmcPoint &lastPoint(CGTmcPointList &points)
{
    return points.at(points.count() - 1);
}

void CGTmcRoadJoiner::joinLast(int index, CGTmcRoadList &roads) const
{
    for (; index < roads.count() - 1; index++) {
        CGTmcRoad &road = roads.at(index);
        if (road.m_points.count() > 1 && roads.at(roads.count() - 1).m_points.count() > 1) {
            int lastIndex = road.m_points.count() - 1;
            CGTmcPoint &first = roads.at(roads.count() - 1).m_points.at(0);
            CGTmcPoint &second = roads.at(roads.count() - 1).m_points.at(1);
            CGTmcPoint &beforeLast = roads.at(roads.count() - 1).m_points[roads.at(roads.count() - 1).m_points.count() - 2];
            CGTmcPoint &last = lastPoint(roads.at(roads.count() - 1).m_points);
            if (first == road.m_points.at(0) && !(second == road.m_points.at(1))) {
                reverse(roads.at(roads.count() - 1));
                join(roads.at(roads.count() - 1), road);
            } else if (first == lastPoint(road.m_points) && !(second == road.m_points.at(lastIndex - 1))) {
                if (join(road, roads.at(roads.count() - 1))) {
                    roads.at(roads.count() - 1).m_points.assign(road.m_points);
                    roads.at(roads.count() - 1).m_direction = road.m_direction;
                    roads.at(roads.count() - 1).m_side = road.m_side;
                }
            } else if (last == road.m_points.at(0) && !(beforeLast == road.m_points.at(1))) {
                join(roads.at(roads.count() - 1), road);
            } else if (last == lastPoint(road.m_points) && !(beforeLast == road.m_points.at(lastIndex - 1))) {
                reverse(road);
                join(roads.at(roads.count() - 1), road);
            }
        }
    }
}
