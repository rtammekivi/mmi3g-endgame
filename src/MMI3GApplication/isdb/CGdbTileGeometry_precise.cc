/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fomit-frame-pointer -Isrc/MMI3GApplication/isdb -Isrc/MMI3GApplication/hydra -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/profilemanager */
/* asmtree-syms: __divdi3_i4=0x0804ab70 */
#include "CGdbTileElement.h"

int snapToSegment(int x1, int y1, int x2, int y2, int *x, int *y) __asm__("FUN_08ca8e58");

struct SGdbPoint {
    int m_x;
    int m_y;
};

struct SPrecisePoint {
    SPrecisePoint(const SGdbPoint &point)
    {
        m_x = static_cast<long long>(point.m_x) * 1250 / 9;
        m_y = point.m_y * 90;
    }

    int m_x;
    int m_y;
};

int CGdbTileGeometry::findPrecisePosition(int x, int y, int nodeIndex, int *preciseX, int *preciseY)
{
    SGdbPoint start;
    SGdbPoint end;
    restart();
    for (int i = 0; i <= nodeIndex; i++) {
        if (!getNextPoint(start.m_x, start.m_y))
            return 0;
    }
    if (!getNextPoint(end.m_x, end.m_y))
        return 0;
    SPrecisePoint preciseStart(start);
    SPrecisePoint preciseEnd(end);
    SGdbPoint point;
    point.m_x = x;
    point.m_y = y;
    SPrecisePoint precise(point);
    snapToSegment(preciseStart.m_x, preciseStart.m_y, preciseEnd.m_x, preciseEnd.m_y, &precise.m_x, &precise.m_y);
    *preciseX = precise.m_x;
    *preciseY = precise.m_y;
    return 1;
}
