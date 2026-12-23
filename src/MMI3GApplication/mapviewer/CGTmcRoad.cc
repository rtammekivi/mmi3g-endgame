/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer */
/* asmtree-syms: memcpy=0x08049910 */
#include "CGTmcRoad.h"

class CGTmcRoadJoiner {
public:
    int join(CGTmcRoad &road, CGTmcRoad &next) const __asm__("FUN_0934a08c");
    void reverse(CGTmcRoad &road) const __asm__("FUN_09349fe4");
};

extern const char tmcDataSource[] __asm__("s_09a137d0");

CGTmcRoad &CGTmcRoad::operator=(const CGTmcRoad &other)
{
    if (this != &other) {
        m_points = other.m_points;
        m_direction = other.m_direction;
        m_side = other.m_side;
        m_start = other.m_start;
        m_end = other.m_end;
        m_events.resize(0, 0);
        m_events.addAll(other.m_events);
        m_key = other.m_key;
    }
    return *this;
}

void CGTmcRoadJoiner::reverse(CGTmcRoad &road) const
{
    road.m_side = -road.m_side;
    road.m_direction = -road.m_direction;
    int count = road.m_points.count();
    for (int i = 0; i < count / 2; i++) {
        CGTmcPoint point = road.m_points.at(i);
        road.m_points.at(i) = road.m_points.at(count - 1 - i);
        road.m_points.at(count - 1 - i) = point;
    }
}

int CGTmcRoadJoiner::join(CGTmcRoad &road, CGTmcRoad &next) const
{
    if (!road.isSameRoad(next))
        return 0;
    if (road.m_points.count() <= 1)
        hbAssertFailed(1635, tmcDataSource);
    road.m_points.reserve(road.m_points.count() + next.m_points.count());
    for (int i = 1; i < next.m_points.count(); i++)
        road.m_points.append(next.m_points.at(i));
    if (road.m_points.count() <= 1)
        hbAssertFailed(1643, tmcDataSource);
    next.m_points.resize(0, CGTmcPoint());
    return 1;
}
