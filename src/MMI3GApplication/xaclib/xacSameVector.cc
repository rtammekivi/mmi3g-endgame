/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-strict-aliasing -fno-rtti -fno-builtin -fno-optimize-sibling-calls */

#include "xacVectors.h"
#include "xacTrace.h"

extern char g_sameVectorLock[] __asm__("d_09433354");

int xacFindVectorBody(const char *block, unsigned short offset) __asm__("FUN_082743e8");
int xacIsSameVector(unsigned first, unsigned second) __asm__("FUN_082744b4");

int xacIsSameVector(unsigned first, unsigned second)
{
    const char *block;
    int body;
    int same;
    unsigned firstNumber;
    unsigned secondNumber;

    if (first == second)
        return 1;
    firstNumber = first >> 16;
    secondNumber = second >> 16;
    if (secondNumber != firstNumber)
        return 0;
    xacLock(g_sameVectorLock);
    same = 0;
    if (xacCheckMark() >= 0) {
        block = (const char *)xacGetVectorBlock(secondNumber);
        if (block) {
            body = xacFindVectorBody(block, (unsigned short)(first & 0x7ffe));
            if (body >= 0)
                if (body == xacFindVectorBody(block, (unsigned short)(second & 0x7ffe)))
                    same = 1;
        }
    }
    xacUnlock(g_sameVectorLock, 3829);
    return same;
}
