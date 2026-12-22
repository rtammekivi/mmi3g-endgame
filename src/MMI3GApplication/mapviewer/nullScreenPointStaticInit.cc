/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
#include "CGStaticPoints.h"

void staticInitNullScreenPoint(int initialize, int priority) __asm__("FUN_0931ea58");

void staticInitNullScreenPoint(int initialize, int priority)
{
    if (int now = priority == 0xffff && initialize == 1)
        if (++nullScreenPointGuard == 1) {
            nullScreenPoint.m_first = 0;
            nullScreenPoint.m_second = 0;
        }
    if (int now = priority == 0xffff && initialize == 0)
        --nullScreenPointGuard;
}
