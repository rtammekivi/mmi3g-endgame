/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer */
#include "CGStaticPoints.h"

void initializeNullPosition() __asm__("FUN_09262798");
void initializeNullPosition()
{
    if (++nullPositionGuard == 1) {
        nullPosition.m_first = 0;
        nullPosition.m_second = 0;
    }
}
