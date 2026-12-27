/* cflags: -std=gnu99 -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-optimize-sibling-calls */

#include "xacVectors.h"

static inline int isSet(unsigned value, int bit)
{
    return value >> bit & 1;
}

static inline unsigned readOffset(const short *offsets, unsigned index)
{
    int offset = offsets[index];
    __asm__ ("swap.b %0, %0;" : "=r" (offset) : "0" (offset));
    offset = (unsigned short)offset;
    offset *= 2;
    return offset;
}

int xacFindVectorBody(const char *block, unsigned offset) __asm__("FUN_082743e8");

int xacFindVectorBody(const char *block, unsigned offset)
{
    SXacBlockIndex idx;
    unsigned high;
    unsigned low;
    unsigned position;
    int kind;

    if (xacFindBlockIndex(block, &idx))
        return -1;
    position = offset;
    if (idx.m_offsets) {
        unsigned index = offset >> 1;
        if (index >= idx.m_count)
            return -1;
        position = readOffset(idx.m_offsets, index);
    }
    high = (unsigned char)block[position++];
    low = (unsigned char)block[position++];
    kind = high & 0xc0;
    if (kind != 0xc0)
        return -1;
    high = (unsigned char)block[position++];
    low = (unsigned char)block[position++];
    if (isSet(high, 3)) {
        high = (high & 7) << 8 | low;
        high *= 2;
        high += 2;
        position -= high;
    }
    return position;
}
