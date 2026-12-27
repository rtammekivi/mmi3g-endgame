/* cflags: -std=gnu99 -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-optimize-sibling-calls */

#include "xacVectors.h"

unsigned xacIndexedEnd(const char *block, const short *offsets, unsigned count, unsigned index) __asm__("FUN_082723a8");

static inline unsigned readOffset(const short *offsets, unsigned index)
{
    int offset = offsets[index];
    __asm__ ("swap.b %0, %0;" : "=r" (offset) : "0" (offset));
    offset = (unsigned short)offset;
    offset *= 2;
    return offset;
}

unsigned xacIndexedEnd(const char *block, const short *offsets, unsigned count, unsigned index)
{
    unsigned offset, end;
    const unsigned char *sizes;
    unsigned char size;
    if (!index)
        return 0;
    sizes = (const unsigned char *)(offsets + count) + index + 2;
    do {
        sizes++;
        index++;
        size = *sizes;
    } while (size == 0 && index < count);
    offset = readOffset(offsets, index);
    end = offset;
    switch (size) {
    case 1:
        end = offset - XAC_BE16(*(const short *)(block + offset - 2)) * 2;
        break;
    case 255:
        break;
    default:
        end = offset - size * 2;
    }
    return end;
}
