/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav */
/* asmtree-syms: __movstrSI12_i4=0x0804d180 */
#include "CWayPosition.h"

class CWayPositionRange {
public:
    void set(int id, const CWayPosition &start, const CWayPosition &end) __asm__("FUN_0822aefc");

private:
    int m_state;
    int m_count;
    int m_id;
    CWayPosition m_start;
    CWayPosition m_end;
};

void CWayPositionRange::set(int id, const CWayPosition &start, const CWayPosition &end)
{
    m_count = 0;
    m_id = id;
    m_start = start;
    m_end = end;
    m_state = 1;
}
