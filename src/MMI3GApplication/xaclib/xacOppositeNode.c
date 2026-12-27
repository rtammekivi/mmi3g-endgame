/* cflags: -std=gnu99 -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-optimize-sibling-calls */

#include "xacTrace.h"
#include "xacVectors.h"

extern const char s_oppositeNoVector[] __asm__("s_09432a10");
extern const char s_oppositeBadVector[] __asm__("s_09432a48");

int xacIndexedOffset(const char *block, const short *offsets, unsigned count, unsigned index, unsigned short *next)
    __asm__("FUN_08272410");
int xacPreviousOffset(const char *block, unsigned offset, unsigned short *next) __asm__("FUN_08272548");

static inline unsigned readOffset(const short *offsets, unsigned index)
{
    int offset = offsets[index];
    __asm__("swap.b %0, %0;" : "=r"(offset) : "0"(offset));
    offset = (unsigned short)offset;
    offset *= 2;
    return offset;
}

int xacOppositeNode(const char *block, unsigned offset, unsigned short *number, int *start, unsigned short *next)
    __asm__("FUN_082725ec");
int xacOppositeNode(const char *block, unsigned offset, unsigned short *number, int *start, unsigned short *next)
{
    SXacBlockIndex index;
    unsigned position;
    unsigned value;
    unsigned target;
    unsigned kind;
    unsigned char flags;

    if (xacFindBlockIndex(block, &index))
        return -1;
    position = offset;
    if (index.m_offsets) {
        unsigned entry = offset >> 1;
        if (!entry || entry >= index.m_count)
            return -1;
        position = readOffset(index.m_offsets, entry);
    }
    value = XAC_BE16(*(const short *)(block + position));
    position += 2;
    kind = value & 0xc000;
    if (kind != 0xc000) {
        if (!kind) {
            xacTrace(s_oppositeNoVector, block, offset);
            return -1;
        }
        xacTrace(s_oppositeBadVector, block, offset);
        return -1;
    }
    flags = block[position];
    target = value & 0x3fff;
    if (next)
        *next = 0;
    if ((flags >> 6 ^ 1) & 1) {
        *number = XAC_BE16(((SXacVectorBlock *)block)->m_number);
        if (start) {
            if (index.m_offsets)
                *start = xacIndexedOffset(block, index.m_offsets, index.m_count, target, next);
            else
                *start = target * 2;
        }
    } else {
        int step;
        int first;
        position += 2;
        step = *(const short *)(block + position);
        __asm__("swap.b %0, %0;" : "=r"(step) : "0"(step));
        step &= 0x7fff;
        first = (short)((SXacVectorBlock *)block)->m_firstNumber;
        __asm__("swap.b %0, %0;" : "=r"(first) : "0"(first));
        first += step;
        *number = first;
        if (start) {
            unsigned twice = target * 2;
            *start = xacPreviousOffset((const char *)xacGetVectorBlock((unsigned short)first), twice, next);
        }
    }
    return 0;
}
