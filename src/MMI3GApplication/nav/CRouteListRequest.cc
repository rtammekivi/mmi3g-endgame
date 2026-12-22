/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav */
/* asmtree-syms: _ZN12CWayPositionC1Ev=0x0820e17c __movstrSI12_i4=0x0804d180 */
#include "CWayPosition.h"

class CRouteListRange {
public:
    void reset() __asm__("FUN_08227364");
    void clear() __asm__("FUN_08227304");
    void set(const CWayPosition &start, const CWayPosition &current, const CWayPosition &end, int level, int count,
             int direction) __asm__("FUN_082272d0");

private:
    CWayPosition m_start;
    CWayPosition m_current;
    CWayPosition m_end;
    int m_level;
    int m_count;
    int m_direction;
};

void CRouteListRange::reset()
{
    m_start = CWayPosition();
    m_current = CWayPosition();
    m_end = CWayPosition();
}

void CRouteListRange::set(const CWayPosition &start, const CWayPosition &current, const CWayPosition &end, int level,
                          int count, int direction)
{
    m_start = start;
    m_current = current;
    m_end = end;
    m_level = level;
    m_count = count;
    m_direction = direction;
}

void CRouteListRange::clear()
{
    set(CWayPosition(), CWayPosition(), CWayPosition(), 0x3ffff, 0, 0);
}
