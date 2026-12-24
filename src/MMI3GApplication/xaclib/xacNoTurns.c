/* cflags: -std=gnu99 -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-optimize-sibling-calls */

#include "xacTrace.h"
#include "xacVectors.h"

extern const char s_turnSource[] __asm__("s_09431f70");
#define XAC_SOURCE_FILE s_turnSource
extern char g_turnLock[] __asm__("d_0943255c");
extern const char s_turnLocked[] __asm__("s_09432388");
extern const char s_turnNoVector[] __asm__("s_094323c8");
extern const char s_turnBadVector[] __asm__("s_094323f8");
extern const char s_turnBadIndex[] __asm__("s_09432428");
extern const char s_turnBadRegion[] __asm__("s_0943247c");
extern const char s_turnBadPair[] __asm__("s_09432130");
extern const char s_turnChanged[] __asm__("s_094324b8");

int xacNextVectorOffset(const char *block, unsigned offset) __asm__("FUN_08272350");
int xacIndexedOffset(const char *block, const short *offsets, unsigned count, unsigned short index,
                     unsigned short *next) __asm__("FUN_08272410");
unsigned xacIndexedEnd(const char *block, const short *offsets, unsigned count, unsigned index)
    __asm__("FUN_082723a8");
int xacOppositeNode(const char *block, unsigned offset, unsigned short *number, int *start, unsigned short *next)
    __asm__("FUN_082725ec");
int xacGetVectorSize(const char *vector) __asm__("FUN_08273360");
int xacGetElementSize(const char *element) __asm__("FUN_082733b4");
void xacGetBlockRegion(SXacGlobals *state, unsigned number, short *country, short *area) __asm__("FUN_08275764");
int xacGetNoTurns(unsigned from, int direction, int size, int *vectorCount, int *pairCount, unsigned *vectors,
                  char *starts, unsigned char *pairs, unsigned *regions) __asm__("FUN_082707e8");

static inline unsigned readOffset(const short *offsets, unsigned index)
{
    int offset = offsets[index];
    __asm__ ("swap.b %0, %0;" : "=r" (offset) : "0" (offset));
    offset = (unsigned short)offset;
    offset *= 2;
    return offset;
}

static inline short readNoTurns(unsigned from, int direction, int size, int *vectorCount, int *pairCount,
                              unsigned *vectors, char *starts, unsigned char *pairs, unsigned *regions)
{
    unsigned short number;
    unsigned short nextIndex;
    const short *offsets;
    unsigned count;
    int start;
    const char *block;
    const char *data;
    const char *node;
    unsigned index;
    unsigned offset;
    unsigned value;
    int i;
    int found;
    SXacGlobals *state = xacState();
    unsigned end;
    if (!state)
        return -1;
    if (!(from & 0x7ffe))
        return -1;
    number = from >> 16;
    block = (const char *)xacGetVectorBlock(from >> 16);
    if (!block)
        return -1;
    offset = (unsigned short)from & 0x7ffe;
    if (xacGetBlockIndex(block, &offsets, &count))
        return -1;
    index = 0;
    data = block + offset;
    if (offsets) {
        index = offset >> 1;
        if (!index || index >= count)
            return -1;
        data = block + readOffset(offsets, index);
    }
    end = 0;
    nextIndex = 0;
    if (direction == 0) {
        int kind = *(const short *)data;
        __asm__ ("swap.b %0, %0;" : "=r" (kind) : "0" (kind));
        kind &= 0xc000;
        if (kind != 0xc000) {
            if (kind == 0) {
                xacTrace(s_turnNoVector, block, offset);
                return -1;
            }
            xacTrace(s_turnBadVector, block, offset);
            return -1;
        }
        if (offsets)
            start = xacIndexedOffset(block, offsets, count, index, &nextIndex);
        else
            start = xacNextVectorOffset(block, offset);
    } else {
        unsigned short previous = number;
        if (xacOppositeNode(block, offset, &number, &start, &nextIndex))
            return -1;
        if (number != previous) {
            block = (const char *)xacGetVectorBlock(number);
            if (!block)
                return -1;
            if (xacGetBlockIndex(block, &offsets, &count))
                return -1;
        }
    }
    if (offsets) {
        index = nextIndex;
        if (!index || index >= count)
            return -1;
        end = xacIndexedEnd(block, offsets, count, index);
        if (!end)
            return -1;
        data = block + readOffset(offsets, index);
        node = block + start;
    } else {
        index = 0;
        node = block + start;
        data = node + xacGetElementSize(node);
    }
    if (vectorCount) {
        *vectorCount = 0;
        for (i = 0; i < 12; i++) {
            unsigned position = data - block;
            unsigned short target = position;
            unsigned kind;
            if (offsets) {
                unsigned entry;
                unsigned twice;
                if (position >= end)
                    break;
                twice = index * 2;
                __asm__ ("" : "=r" (twice) : "0" (twice));
                entry = readOffset((const short *)((const char *)offsets + twice), 0);
                if (position == entry) {
                    target = twice;
                    index++;
                } else if (position > entry) {
                    xacTrace(s_turnBadIndex, from, direction, position, entry);
                    return -1;
                } else {
                    target = 1;
                }
            }
            value = XAC_BE16(*(const short *)data);
            kind = value & 0xc000;
            if (!kind)
                break;
            if (kind == 0xc000) {
                if (vectors)
                    vectors[i] = number << 16 | (target & 0x7ffe);
                if (starts)
                    starts[i] = 1;
            } else {
                unsigned short other = value & 0x3fff;
                other *= 2;
                if (kind == 0x4000) {
                    if (vectors)
                        vectors[i] = number << 16 | other;
                } else {
                    int step = ((const short *)data)[1];
                    unsigned short next;
                    __asm__ ("swap.b %0, %0" : "=r" (step) : "0" (step));
                    step &= 0x7fff;
                    unsigned first = (short)((SXacVectorBlock *)block)->m_firstNumber;
                    __asm__ ("swap.b %0, %0;" : "=r" (first) : "0" (first));
                    next = first + step;
                    if (!xacGetVectorBlock(next))
                        return -1;
                    if (vectors)
                        vectors[i] = next << 16 | (other & 0x7ffe);
                }
                if (starts)
                    starts[i] = 0;
            }
            data += xacGetVectorSize(data);
        }
        *vectorCount = i;
    }
    if (pairCount) {
        *pairCount = 0;
        found = 0;
        value = XAC_BE16(*(const short *)node);
        if ((value & 0xc000) == 0x8000) {
            int length;
            int position;
            if (value >> 13 & 1)
                node += 8;
            else
                node += 6;
            unsigned mask = value & 0xf00;
            __asm__ ("" : "=r" (mask) : "0" (mask));
            length = value >> 8;
            if (mask == 0xf00) {
                length = XAC_BE16(*(const short *)node);
                node += 2;
            } else {
                length &= 15;
            }
            length *= 2;
            for (position = 0; position < length;) {
                unsigned region = 0x3ffff;
                int pair = ((const unsigned char *)node)[position++];
                if (pair == 0xff)
                    break;
                if (found >= size)
                    return -1;
                if (pair == 0xfe) {
                    if (regions) {
                        short country;
                        short area;
                        region = ((const unsigned char *)node)[position++] << 8;
                        region |= ((const unsigned char *)node)[position++];
                        xacGetBlockRegion(state, number, &country, &area);
                        if (country < 0) {
                            xacTrace(s_turnBadRegion, from, direction);
                            return -1;
                        }
                        region |= (country & 0xfff) << 16;
                        region |= (area & 3) << 28;
                        region |= 0x40000000;
                    } else {
                        position += 2;
                    }
                    pair = ((const unsigned char *)node)[position++];
                }
                if (regions)
                    regions[found] = region;
                int low = pair & 15;
                int high = pair >> 4;
                if (low > 11 | high > 11) {
                    xacTrace(s_turnBadPair, from, direction);
                    return -1;
                }
                if (pairs)
                    pairs[found++] = pair;
            }
        }
        *pairCount = found;
    }
    return 0;
}

int xacGetNoTurns(unsigned from, int direction, int size, int *vectorCount, int *pairCount, unsigned *vectors,
                  char *starts, unsigned char *pairs, unsigned *regions)
{
    int mark;

    if (!(from & 0x7ffe)) {
        xacAssertFailed(0, XAC_SOURCE_FILE, 2279);
        return -1;
    }
    XAC_ASSERT((unsigned char)direction <= 1, 2283);
    if ((unsigned char)direction > 1)
        return -1;
    if (size < 0) {
        xacAssertFailed(0, XAC_SOURCE_FILE, 2293);
        return -1;
    }
    xacLock(g_turnLock);
    mark = xacCheckMark();
    if (mark < 0) {
        xacTrace(s_turnLocked, from, direction);
        goto failed;
    }
    if (readNoTurns(from, direction, size, vectorCount, pairCount, vectors, starts, pairs, regions))
        goto failed;
    if (mark != xacCheckMark()) {
        xacTrace(s_turnChanged, from, direction);
        goto failed;
    }
    xacUnlock(g_turnLock, 2331);
    return 0;
failed:
    xacUnlock(g_turnLock, 2336);
    return -1;
}
