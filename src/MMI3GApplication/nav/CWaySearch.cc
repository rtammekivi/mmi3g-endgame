/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav */
/* asmtree-syms: _ZN10CWayStreamC1Ev=0x08ecdb84 _ZN12CWayPositionC1ERK9CWayPoint=0x08208230 __movstrSI12_i4=0x0804d180 */
#include "CWayPosition.h"

struct CSegmentDetails {
    CWayPoint m_start;
    int m_value;
    CWayPoint m_end;
    int m_values[10];
};

int readSegmentDetails(int way, int segment, CSegmentDetails *details) __asm__("FUN_08220da0");
int getSegmentEnd(int way, int segment, int isEnd, CWayPosition *position) __asm__("FUN_08220db8");

int getSegmentEnd(int way, int segment, int isEnd, CWayPosition *position)
{
    CSegmentDetails details;
    int isRead = readSegmentDetails(way, segment, &details);
    if (isRead) {
        switch (isEnd) {
        case 0:
            *position = CWayPosition(details.m_start);
            break;
        case 1:
            *position = CWayPosition(details.m_end);
            break;
        }
    }
    return isRead;
}

extern const CWayPoint noWayPoint __asm__("d_0943586c");

class CRoutePart {
public:
    void getEnds(CWayPosition *start, CWayPosition *end) __asm__("FUN_0822b350");
    void readPoint(const CWayPoint *points, int count, int index, CWayPoint *point) __asm__("FUN_0827c844");

private:
    int m_values[4];
    CWayPoint m_points[1];
    int m_values2[7];
    int m_count;
};

void CRoutePart::getEnds(CWayPosition *start, CWayPosition *end)
{
    CWayPoint point = noWayPoint;
    if (m_count > 20)
        readPoint(m_points, m_count, m_count - 20, &point);
    else
        point = m_points[0];
    *start = CWayPosition(point);
    *end = CWayPosition(point);
}

class CWaySegmentSearch {
public:
    bool search(int way, int segment, const int *targets, unsigned int count, int from, int &to) __asm__("FUN_082237cc");
    int isConnected(int way, int segment, int target, int from, int &to) __asm__("FUN_08223644");
};

bool CWaySegmentSearch::search(int way, int segment, const int *targets, unsigned int count, int from, int &to)
{
    bool isFound = false;
    if (((way != 0) & (targets != 0)) != 0) {
        for (unsigned int i = 0; i < count; i++) {
            if (isConnected(way, segment, targets[i], from, to)) {
                isFound = true;
                break;
            }
        }
    }
    return isFound;
}

class CWayStream {
public:
    CWayStream();
    int open() __asm__("FUN_08ecce40");
    int hasWays() __asm__("FUN_08ecd214");
    int getPosition() __asm__("FUN_08ecf904");
    int getWay() __asm__("FUN_08ecd2a8");

private:
    int m_values[222];
};

int getWayLength(int way) __asm__("FUN_08223ce4");
bool getWayRange(int *start, int *end) __asm__("FUN_08223da8");

bool getWayRange(int *start, int *end)
{
    CWayStream stream;
    if (stream.open())
        return false;
    if (!stream.hasWays()) {
        *start = -1;
        *end = -1;
        return false;
    }
    *start = stream.getPosition();
    if (*start < 0) {
        *end = *start;
        return true;
    }
    int length = getWayLength(stream.getWay());
    *end = stream.getPosition() + length;
    return true;
}
