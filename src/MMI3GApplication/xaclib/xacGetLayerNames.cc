/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-optimize-sibling-calls */

#include "xacTrace.h"
#include "xacVectors.h"

static inline int isSet(unsigned value, int bit)
{
    return value >> bit & 1;
}

static inline int isClear(unsigned value, int bit)
{
    return !(value >> bit & 1);
}

typedef struct {
    int m_reserved0[16];
    int m_count;
    int m_reserved68[33];
} SXacNameChunk;

extern const char s_vectorSource[] __asm__("s_09432a7c");
#define XAC_SOURCE_FILE s_vectorSource
extern const char s_noVector[] __asm__("s_09433034");
extern const char s_badVector[] __asm__("s_09433064");
const char *xacGetVectorAttributes(void) __asm__("FUN_08eb3874");
int xacReadNameChunk(SXacGlobals *state, unsigned name, int parts, SXacNameChunk *chunk) __asm__("FUN_08278740");
int xacTypeOf(int index, SXacNameChunk *chunk) __asm__("FUN_08279ec8");

static inline unsigned readOffset(const short *offsets, unsigned index)
{
    int offset = offsets[index];
    __asm__ ("swap.b %0, %0;" : "=r" (offset) : "0" (offset));
    offset = (unsigned short)offset;
    offset *= 2;
    return offset;
}

int xacGetLayerNames(SXacGlobals *state, int area, int place, int part, unsigned short letters, short size,
                     short *count, unsigned *names, int *types) __asm__("FUN_082740bc");

int xacGetLayerNames(SXacGlobals *state, int area, int place, int part, unsigned short letters, short size,
                     short *count, unsigned *names, int *types)
{
    SXacNameChunk chunk;
    const short *offsets;
    unsigned offsetCount;
    const char *block;
    const char *entry;
    unsigned offset;
    unsigned high;
    unsigned low;
    int kind;

    XAC_ASSERT(count, 3522);
    XAC_ASSERT(names, 3523);
    XAC_ASSERT(size >= 0, 3524);
    if (!names)
        return -1;
    if (size < 0)
        return -1;
    if (!count)
        return -1;
    *count = 0;
    unsigned name = (area & 0xfff) << 16;
    int layer = place & 3;
    name |= layer << 28;
    name |= 0x40000000;
    if (xacReadNameChunk(state, name, 1, &chunk))
        return -1;
    if (chunk.m_count <= 0)
        goto done;
    block = (const char *)xacGetVectorBlock(part);
    if (!block)
        return -1;
    if (xacGetBlockIndex(block, &offsets, &offsetCount))
        return -1;
    offset = letters;
    if (offsets) {
        unsigned index = letters >> 1;
        if (index >= offsetCount)
            return -1;
        offset = readOffset(offsets, index);
    }
    high = (unsigned char)block[offset++];
    low = (unsigned char)block[offset++];
    kind = high & 0xc0;
    if (kind != 0xc0) {
        if (kind == 0)
            xacTrace(s_noVector, block, offset);
        else
            xacTrace(s_badVector, block, offset);
        return -1;
    }
    high = (unsigned char)block[offset++];
    low = (unsigned char)block[offset++];
    if (isSet(high, 3)) {
        high = (high & 7) << 8 | low;
        high *= 2;
        high += 2;
        XAC_ASSERT(high < offset, 3602);
        offset -= high;
        high = (unsigned char)block[offset++];
        low = (unsigned char)block[offset++];
    }
    if (isSet(high, 6))
        offset += 2;
    high = (high & 7) << 8 | low;
    entry = xacGetVectorAttributes();
    if (!entry)
        return -1;
    entry += 28;
    high <<= 2;
    entry += high;
    high = (unsigned char)*entry;
    if ((signed char)high < 0) {
        high = (unsigned char)block[offset];
        offset += 2;
    }
    entry += 2;
    if (*entry < 0)
        offset += 2;
    if (isSet(high, 6))
        offset += 4;
    if (isSet(high, 4))
        offset += 4;
    if (isSet(high, 5)) {
        short used = *count;
        while (used < size) {
            int index;
            high = (unsigned char)block[offset++];
            low = (unsigned char)block[offset++];
            index = (high & 63) << 8 | low;
            if (index != 0x3fff) {
                if (index >= chunk.m_count)
                    return -1;
                names[used] = (area & 0xfff) << 16 | index | layer << 28 | 0x40000000;
                if (types)
                    types[used] = xacTypeOf(index, &chunk);
                used++;
            }
            if (isClear(high, 6))
                break;
        }
        *count = used;
    }
done:
    return 0;
}
