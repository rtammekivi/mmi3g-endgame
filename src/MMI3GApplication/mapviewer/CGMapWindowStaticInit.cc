/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
#include "CGStaticPoints.h"

void staticInitCGMapWindow() __asm__("FUN_08d21704");

void staticInitCGMapWindow()
{
    if (++nullPositionGuard == 1) {
        nullPosition.m_first = 0;
        nullPosition.m_second = 0;
    }
}
