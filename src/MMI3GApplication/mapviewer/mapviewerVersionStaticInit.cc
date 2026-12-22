/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
#include "CGStaticPoints.h"

struct CHBVersion;

void constructVersion(CHBVersion *version, int major, int minor) __asm__("FUN_08084d62");
void destroyVersion(CHBVersion *version) __asm__("FUN_08084da2");

extern CHBVersion mapviewerVersion __asm__("d_09a6c738");

void staticInitMapviewerVersion(int initialize, int priority) __asm__("FUN_080d1f8c");

void staticInitMapviewerVersion(int initialize, int priority)
{
    if (int now = priority == 0xffff && initialize == 1)
        if (++nullPositionGuard == 1) {
            nullPosition.m_first = 0;
            nullPosition.m_second = 0;
        }
    if (int now = priority == 0xffff && initialize == 1)
        constructVersion(&mapviewerVersion, 1, 0);
    if (int now = priority == 0xffff && initialize == 0)
        destroyVersion(&mapviewerVersion);
}
