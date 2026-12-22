/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav */
/* asmtree-syms: __movstrSI12_i4=0x0804d180 */
#include "CWayPosition.h"

int comparePositions(const CWayPoint *first, const CWayPoint *second) __asm__("FUN_0827c6ac");

class CWayPositionTracker {
public:
    void set(void *way, const CWayPoint &end, const CWayPoint &start) __asm__("FUN_0822b20c");

private:
    int m_isActive;
    int m_state;
    void *m_way;
    CWayPoint m_start;
    CWayPoint m_end;
    int m_isLong;
};

void CWayPositionTracker::set(void *way, const CWayPoint &end, const CWayPoint &start)
{
    if (way) {
        m_state = 0;
        m_way = way;
        m_end = end;
        m_start = start;
        m_isLong = 0;
        if (comparePositions(&start, &end) > 4)
            m_isLong = 1;
        m_isActive = 1;
    }
}
