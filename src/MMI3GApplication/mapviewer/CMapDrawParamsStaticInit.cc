/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
#include "CGStaticPoints.h"

void staticInitCMapDrawParams() __asm__("FUN_08d33b84");

void staticInitCMapDrawParams()
{
    if (++nullPositionGuard == 1) {
        nullPosition.m_first = 0;
        nullPosition.m_second = 0;
    }
}
