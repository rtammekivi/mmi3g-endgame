/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav */
#include "CWay.h"

int getBlockedLength(const CWayElement *element, int first, int count) __asm__("FUN_08ecc444");
int getBlockedLength(CWay *way) __asm__("FUN_08229420");

int getBlockedLength(CWay *way)
{
    int length = -1;
    if (way->isBlocked())
        length = getBlockedLength(way->getElement(), 0, 2);
    return length;
}
