/* cflags: -std=gnu99 -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-optimize-sibling-calls */

#include "xacVectors.h"

int xacGetVectorClass(const char *vector) __asm__("FUN_082731ec");
int xacGetVectorKind(const char *block, unsigned offset) __asm__("FUN_082732c0");

static inline unsigned readOffset(const short *offsets, unsigned index)
{
    int offset = offsets[index];
    __asm__ ("swap.b %0, %0;" : "=r" (offset) : "0" (offset));
    offset = (unsigned short)offset;
    offset *= 2;
    return offset;
}

int xacGetVectorKind(const char *block, unsigned offset)
{
    SXacBlockIndex table;
    unsigned position;
    if (!block)
        return -1;
    if (xacFindBlockIndex(block, &table))
        return -1;
    position = offset;
    if (table.m_offsets) {
        unsigned index = offset >> 1;
        if (index >= table.m_count)
            return -1;
        position = readOffset(table.m_offsets, index);
    }
    return xacGetVectorClass(block + position);
}
