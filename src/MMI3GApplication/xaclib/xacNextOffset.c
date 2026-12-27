/* cflags: -std=gnu99 -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rerun-cse-after-loop -fno-cse-follow-jumps -fno-cse-skip-blocks -fno-optimize-sibling-calls */

#include "xacVectors.h"

int xacNextVectorOffset(const char *block, unsigned offset) __asm__("FUN_08272350");
int xacIndexedOffset(const char *block, const short *offsets, unsigned count, unsigned index, unsigned short *next)
    __asm__("FUN_08272410");
int xacNextOffset(const char *block, unsigned offset, unsigned short *next) __asm__("FUN_082724a0");
int xacPreviousOffset(const char *block, unsigned offset, unsigned short *next) __asm__("FUN_08272548");

static inline int readBlockIndex(const char *data, SXacBlockIndex *index)
{
    const SXacVectorBlock *block = (const SXacVectorBlock *)data;
    const short **offsets = &index->m_offsets;
    unsigned *count = &index->m_count;
    if (XAC_BE16(block->m_version) > 4) {
        unsigned version = XAC_BE16(block->m_indexVersion);
        if (version == 1) {
            unsigned offset = XAC_BE32(block->m_index);
            if (!offset)
                return -1;
            index->m_offsets = (const short *)(data + offset);
            index->m_count = XAC_BE16(block->m_indexCount);
            return 0;
        }
        if (version != 0)
            return -1;
    }
    *offsets = 0;
    *count = 0;
    return 0;
}

int xacNextOffset(const char *block, unsigned offset, unsigned short *next)
{
    SXacBlockIndex index;
    if (!block)
        return 0;
    if (readBlockIndex(block, &index))
        return 0;
    if (index.m_offsets) {
        offset >>= 1;
        return offset < index.m_count ? xacIndexedOffset(block, index.m_offsets, index.m_count, offset, next) : 0;
    }
    if (next)
        *next = (int)index.m_offsets;
    return xacNextVectorOffset(block, offset);
}

int xacPreviousOffset(const char *block, unsigned offset, unsigned short *next)
{
    SXacBlockIndex index;
    if (!block)
        return 0;
    if (readBlockIndex(block, &index))
        return 0;
    if (index.m_offsets) {
        const unsigned entry = offset >> 1;
        return entry >= index.m_count ? 0 : xacIndexedOffset(block, index.m_offsets, index.m_count, entry, next);
    }
    if (next)
        *next = (int)index.m_offsets;
    return offset;
}
