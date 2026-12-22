/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
#include "CGStaticPoints.h"

static inline void staticInitNullPosition(int initialize, int priority)
{
    if (int now = priority == 0xffff && initialize == 1)
        if (++nullPositionGuard == 1) {
            nullPosition.m_first = 0;
            nullPosition.m_second = 0;
        }
}

void globalInitMapSelector() __asm__("FUN_08556f24");
void globalInitMapBasicHighSelector() __asm__("FUN_085571dc");

void globalInitMapSelector()
{
    staticInitNullPosition(1, 0xffff);
}

void globalInitMapBasicHighSelector()
{
    staticInitNullPosition(1, 0xffff);
}
