/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav */
/* asmtree-syms: _ZN12CWayPositionC1ERK9CWayPoint=0x08208230 __movstrSI12_i4=0x0804d180 */
#include "CWay.h"

struct CTripSegmentInfo {
    int m_values[6];
    const int *m_way;
    CWayPoint m_start;
    int m_values2[10];
};

struct CWayStart {
    CWayPoint m_position;
    int m_values[14];
};

int isEmptyPosition(const CWayPosition *position) __asm__("FUN_082099c4");
int getTripSegmentInfo(int country, CTripSegmentInfo *info) __asm__("FUN_08ecb728");
int readWayStart(int way, int isReverse, CWayStart *start) __asm__("FUN_082731a4");
int isTripWay(CWay *way) __asm__("FUN_08228d0c");
int getTripSegment(CWay *way) __asm__("FUN_081fd06a");

class CRouteSegmentPosition {
public:
    void getLastPosition(CWayPosition *position) __asm__("FUN_082206d8");

private:
    int m_values[40];
};

class CRouteSegment {
public:
    int getType() __asm__("FUN_082207a4");
    int getWay() __asm__("FUN_08220810");

    int m_values[158];
    CRouteSegmentPosition m_position;
};

class CRouteSegmentStart {
public:
    bool update(CRouteSegment *segment, const CTripDefinition *trip, CWay *way) __asm__("FUN_08220e34");
    int getSegmentEnd(int way, int isEnd, CWayPosition *position) __asm__("FUN_08220db8");

private:
    int m_values[1032];
    CWayPosition m_position;
};

bool CRouteSegmentStart::update(CRouteSegment *segment, const CTripDefinition *trip, CWay *way)
{
    bool isUpdated = false;
    if (segment->getType() == 1 && isTripWay(way)) {
        CWayPosition *position = &m_position;
        way->getStart(position);
        if (isEmptyPosition(position)) {
            CTripSegmentInfo info;
            if (!getTripSegmentInfo(trip->m_segments[getTripSegment(way)].m_country, &info)) {
                *position = CWayPosition(info.m_start);
                if (isEmptyPosition(position)) {
                    CWayStart start;
                    if (!readWayStart(*info.m_way & 0xffff7ffe, *info.m_way & 1, &start)) {
                        *position = CWayPosition(start.m_position);
                        isUpdated = true;
                    }
                } else {
                    isUpdated = true;
                }
            }
        } else {
            isUpdated = true;
        }
    } else if (segment->getType() == 16) {
        segment->m_position.getLastPosition(&m_position);
        isUpdated = true;
    } else if (segment->getWay()) {
        if (getSegmentEnd(segment->getWay(), 1, &m_position))
            isUpdated = true;
    }
    return isUpdated;
}
