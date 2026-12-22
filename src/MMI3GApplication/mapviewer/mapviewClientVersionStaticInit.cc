/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
#include "CGStaticPoints.h"

struct CHBVersion;

void constructVersion(CHBVersion *version, int major, int minor) __asm__("FUN_08084d62");
void destroyVersion(CHBVersion *version) __asm__("FUN_08084da2");

extern CHBVersion mapviewClientVersion __asm__("d_09d0f3d0");

void staticInitMapviewClientVersion(int initialize, int priority) __asm__("FUN_08d5af6c");

void staticInitMapviewClientVersion(int initialize, int priority)
{
    if (int now = priority == 0xffff && initialize == 1)
        if (++nullPositionGuard == 1) {
            nullPosition.m_first = 0;
            nullPosition.m_second = 0;
        }
    if (int now = priority == 0xffff && initialize == 1)
        constructVersion(&mapviewClientVersion, 1, 0);
    if (int now = priority == 0xffff && initialize == 0)
        destroyVersion(&mapviewClientVersion);
}
