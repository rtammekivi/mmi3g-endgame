/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/nav */
#include "SotAcdCDRead.h"

char *SotAcdCDRead::align(char *address) const
{
    int size = Alignment;
    if (!address)
        return 0;
    char *end = address + size;
    unsigned rest = (unsigned)address & (size - 1);
    return end - rest;
}
