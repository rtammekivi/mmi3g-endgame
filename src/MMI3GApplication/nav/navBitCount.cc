/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/nav */
#include "CNavAttributeList.h"

extern "C" int abs(int value);

int bitCount(int value)
{
    if (value == 0)
        return 0;
    int rest = abs(value);
    int count = 1;
    if (value > 0xffff) {
        count = 17;
        rest >>= 16;
    }
    while (rest) {
        rest >>= 1;
        count++;
    }
    return count;
}

int bitCount(unsigned int value)
{
    int count = 0;
    if (value) {
        if (value > 0xffff) {
            value >>= 16;
            count = 16;
        }
        while (value) {
            value >>= 1;
            count++;
        }
    }
    return count;
}
