/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin-memset */
/* asmtree-syms: _ZN11CTmcSegmentC1Ev=0x0826ef80 memset=0x0804b7cc */
#pragma interface
#include "tmcRoute.h"

extern "C" void *memset(void *destination, int value, unsigned size);

CTmcSegment::CTmcSegment()
    : m_start(-1), m_end(-1), m_startTime(-1), m_endTime(-1), m_speed(-1), m_messages(0), m_32(-1)
{
    memset(&m_road, 0, sizeof m_road);
}
