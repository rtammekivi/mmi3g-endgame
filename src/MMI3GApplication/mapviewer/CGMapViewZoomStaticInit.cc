/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
#include "CGStaticPoints.h"

void staticInitCGMapViewZoom() __asm__("FUN_08d20d20");

void staticInitCGMapViewZoom()
{
    if (++nullPositionGuard == 1) {
        nullPosition.m_first = 0;
        nullPosition.m_second = 0;
    }
}
