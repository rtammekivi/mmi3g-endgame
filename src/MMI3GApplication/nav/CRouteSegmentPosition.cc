/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav */
/* asmtree-syms: _ZN12CWayPositionC1ERK9CWayPoint=0x08208230 __movstrSI12_i4=0x0804d180 */
#include "CWayPosition.h"

class CRouteSegment {
public:
    void getFirstPosition(CWayPosition *position) __asm__("FUN_08220678");
    void getLastPosition(CWayPosition *position) __asm__("FUN_082206d8");
    void getStartPosition(CWayPosition *position) __asm__("FUN_08220738");
    bool isLast() __asm__("FUN_0828b5bc");

private:
    char m_data[3268];
    CWayPoint m_start;
    char m_data2[56];
    CWayPoint m_end;
};

void CRouteSegment::getFirstPosition(CWayPosition *position)
{
    if (isLast())
        *position = CWayPosition(m_start);
    else
        *position = CWayPosition(m_start);
}

void CRouteSegment::getLastPosition(CWayPosition *position)
{
    if (isLast())
        *position = CWayPosition(m_start);
    else
        *position = CWayPosition(m_end);
}

void CRouteSegment::getStartPosition(CWayPosition *position)
{
    *position = CWayPosition(m_start);
}
