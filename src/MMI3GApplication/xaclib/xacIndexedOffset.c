/* cflags: -std=gnu99 -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-optimize-sibling-calls */

#include "xacVectors.h"

int xacIndexedOffset(const char *block, const short *offsets, unsigned count, unsigned index,
                     unsigned short *next) __asm__("FUN_08272410");

static inline unsigned readOffset(const short *offsets, unsigned index)
{
    int offset = offsets[index];
    __asm__ ("swap.b %0, %0;" : "=r" (offset) : "0" (offset));
    offset = (unsigned short)offset;
    offset *= 2;
    return offset;
}

static inline int isBadIndex(unsigned index, unsigned count)
{
    if (!index)
        return 1;
    if (index >= count)
        return 1;
    return 0;
}

int xacIndexedOffset(const char *block, const short *offsets, unsigned count, unsigned index, unsigned short *next)
{
    unsigned size, offset;
    const unsigned char *sizes;
    if (isBadIndex(index, count))
        return 0;
    sizes = (const unsigned char *)(offsets + count);
    sizes += 2;
    sizes += index;
    size = *sizes--;
    while (!size) {
        index = (unsigned short)(index - 1);
        size = *sizes--;
    }
    if (next)
        *next = index;
    offset = readOffset(offsets, index);
    switch (size) {
    case 1:
        size = XAC_BE16(*(const short *)(block + offset - 2)) * 2;
        break;
    case 255:
        return 0;
    default:
        size *= 2;
    }
    offset -= size;
    if (((unsigned char)block[offset] & 0xc0) == 0xc0)
        offset += 22;
    return offset;
}
