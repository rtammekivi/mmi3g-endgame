/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-strict-aliasing -fno-rtti -fno-rerun-cse-after-loop -fno-optimize-sibling-calls -fno-builtin */
/* asmtree-syms: memcpy=0x08049910 */

#include "xacTrace.h"
extern "C" void *memcpy(void *to, const void *from, unsigned size);
#include "xacVectors.h"

extern const char s_noVector[] __asm__("s_09432af8");
extern const char s_badVector[] __asm__("s_09432b18");

struct SXacWayFlags {
    unsigned m_class : 3;
    unsigned m_reserved3 : 12;
    unsigned m_hasLow : 1;
    unsigned m_reserved16 : 4;
    unsigned m_isOutside : 1;
    unsigned m_isTwoWay : 1;
    unsigned m_isOneWay : 1;
    unsigned m_reserved23 : 4;
    unsigned m_hasLinks : 1;
    unsigned m_hasNames : 1;
    unsigned m_hasMarks : 1;
    unsigned m_hasAreas : 1;
    unsigned m_hasHigh : 1;
};

struct SXacWayAreas {
    unsigned m_reserved0 : 15;
    unsigned m_hasLow : 1;
    unsigned m_reserved16 : 15;
    unsigned m_hasHigh : 1;
};

struct SXacPointAttributes {
    unsigned m_reserved0 : 9;
    unsigned m_kind : 2;
    unsigned m_reserved11 : 21;
    int m_reserved4;
};

struct SXacCachedVector {
    unsigned short m_layer;
    unsigned short m_block;
    int m_start;
    int m_end;
    unsigned short m_endLayer;
    unsigned short m_startIndex;
    unsigned short m_endIndex;
    short m_reserved18;
    SXacPoint m_first;
    SXacPoint m_last;
    int m_reserved44[4];
    union {
        unsigned m_flags;
        SXacWayFlags m_way;
    };
    SXacWayAreas m_areas;
    SXacWayAreas m_names;
    SXacPointAttributes m_attributes;
    int m_from;
    int m_to;
    int m_length;
    int m_otherLength;
    short m_hasLength;
};

struct SXacVectorAttributes {
    char m_reserved0[28];
    unsigned m_flags[2048];
};

extern const SXacWayAreas g_noAreas __asm__("d_0943329c");
extern const SXacWayAreas g_noNames __asm__("d_094332a0");

SXacVectorAttributes *xacGetVectorAttributes() __asm__("FUN_08eb3874");
int xacNextVectorOffset(const char *block, unsigned offset) __asm__("FUN_08272350");
int xacIndexedOffset(const char *block, const short *offsets, unsigned count, unsigned index, unsigned short *next)
    __asm__("FUN_08272410");
int xacPreviousOffset(const char *block, unsigned short offset, unsigned short *next) __asm__("FUN_08272548");
void xacReadCoordinate(const char *block, unsigned offset, SXacPoint *point) __asm__("FUN_082727e8");
void xacClearVectorCache(SXacVectorCache *cache) __asm__("FUN_0827d258");
SXacCachedVector *xacFindVector(SXacVectorCache *cache, unsigned number, unsigned offset) __asm__("FUN_0827d364");
SXacCachedVector *xacNewVector(SXacVectorCache *cache, unsigned number, unsigned offset) __asm__("FUN_0827d408");
void xacGetPointKey(const char *block, SXacPointAttributes *key) __asm__("FUN_08277f7c");
int xacCacheVector(SXacGlobals *state, const char *block, unsigned number, unsigned offset, short kinds)
    __asm__("FUN_08272938");

static inline int lacksLayer(const SXacGlobals *state, int layer)
{
    return !(((const unsigned char *)state)[4] >> layer & 1);
}

static inline int isSet(unsigned value, int bit)
{
    return value >> bit & 1;
}

static inline int testBit(unsigned value, int bit)
{
    return (value >> bit & 1) ? 1 : 0;
}

static inline int isClear(unsigned value, int bit)
{
    return !(value >> bit & 1);
}

static inline int readLength(const short *data)
{
    unsigned value = XAC_BE16(*data);
    return (value & 0xfff) << ((int)(value & 0x7000) >> 11);
}

static inline unsigned swapWord(unsigned value)
{
    unsigned swapped;
    __asm__("swap.b %0, %0;" : "=r"(swapped) : "0"(value));
    return (unsigned short)swapped;
}

static inline void readWay(SXacWayFlags *way, unsigned word)
{
    memcpy(way, &word, 4);
}

static inline short cacheVector(SXacGlobals *state, const char *block, unsigned number, unsigned offset, int kinds)
{
    unsigned short nextIndex;
    volatile SXacWayFlags way;
    const short *offsets;
    unsigned count;
    SXacVectorCache *cache = &state->m_vectors;
    const short *tail;
    unsigned version;
    const char *endBlock;
    unsigned end;
    unsigned endNumber;
    int start;
    SXacCachedVector *vector;
    int mark = xacCheckMark();
    if (mark != cache->m_state) {
        xacClearVectorCache(cache);
        cache->m_state = xacCheckMark();
    } else {
        vector = xacFindVector(cache, number, offset);
        if (vector) {
            cache->m_hits++;
            return (int)vector->m_way.m_class > kinds ? 2 : 0;
        }
    }
    cache->m_misses++;
    version = XAC_BE16(((SXacVectorBlock *)block)->m_version);
    if (xacGetBlockIndex(block, &offsets, &count))
        return -1;
    unsigned position;
    if (offsets) {
        unsigned index = offset >> 1;
        if (index >= count)
            return -1;
        position = swapWord(offsets[index]) * 2;
        start = xacIndexedOffset(block, offsets, count, index, &nextIndex);
    } else {
        start = 0;
        nextIndex = 0;
        position = offset;
    }
    const short *data = (const short *)(block + position);
    unsigned value = XAC_BE16(*data++);
    unsigned kind = value & 0xc000;
    if (kind != 0xc000) {
        if (kind == 0) {
            xacTrace(s_noVector, block, offset);
            return -1;
        }
        xacTrace(s_badVector, block, offset);
        return -1;
    }
    end = value & 0x3fff;
    value = XAC_BE16(*data++);
    unsigned head = value;
    endNumber = number;
    endBlock = block;
    if (!isClear(value, 14)) {
        int step = *data;
        __asm__ ("swap.b %0, %0;" : "=r" (step) : "0" (step));
        step &= 0x7fff;
        endNumber = (unsigned short)(swapWord((short)((SXacVectorBlock *)block)->m_firstNumber) + step);
        endBlock = (const char *)xacGetVectorBlock(endNumber);
        if (!endBlock)
            return 3;
    }
    tail = 0;
    if (isSet(value, 11)) {
        tail = data;
        if (isSet(value, 14))
            tail = data + 1;
        int back = value & 0x7ff;
        __asm__ ("" : "=r" (back) : "0" (back));
        back = back * 2 + 2;
        data = (const short *)((const char *)data - back);
        value = XAC_BE16(*data++);
    }
    if (isSet(value, 14))
        data++;
    unsigned attribute = value & 0x7ff;
    SXacVectorAttributes *attributes = xacGetVectorAttributes();
    if (!attributes)
        return -1;
    const char *table = (const char *)attributes + 28;
    attribute <<= 2;
    table += attribute;
    unsigned word = XAC_BE32(*(const unsigned *)table);
    if ((int)word < 0)
        word = (word & 0xffff) | XAC_BE16(*data++) << 16;
    if (isSet(word, 15))
        word = (word & 0xffff0000) | XAC_BE16(*data++);
    readWay((SXacWayFlags *)&way, word);
    if ((int)(*(const unsigned *)&way & 7) > kinds)
        return 2;
    vector = xacNewVector(cache, number, offset);
    memcpy(&vector->m_way, (SXacWayFlags *)&way, 4);
    if (!start)
        start = xacNextVectorOffset(block, offset);
    vector->m_startIndex = nextIndex;
    vector->m_start = start;
    xacReadCoordinate(block, start, &vector->m_first);
    unsigned short *endIndex = &vector->m_endIndex;
    *endIndex = 0;
    if (endBlock == block) {
        if (offsets)
            end = xacIndexedOffset(block, offsets, count, (unsigned short)end, endIndex);
        else
            end *= 2;
    } else {
        end = xacPreviousOffset(endBlock, end * 2, endIndex);
    }
    xacReadCoordinate(endBlock, end, &vector->m_last);
    vector->m_endLayer = endNumber;
    vector->m_end = end;
    vector->m_way.m_isOneWay = testBit(head, 13);
    vector->m_way.m_isTwoWay = testBit(head, 12);
    vector->m_way.m_isOutside = testBit(head, 14);
    if (vector->m_way.m_hasAreas) {
        unsigned areas = XAC_BE16(data[0]) << 16 | XAC_BE16(data[1]);
        memcpy(&vector->m_areas, &areas, 4);
        data += 2;
        vector->m_areas.m_hasHigh = 0;
        vector->m_areas.m_hasLow = 0;
    } else {
        memcpy(&vector->m_areas, &g_noAreas, 4);
    }
    if (vector->m_way.m_hasNames) {
        unsigned names = XAC_BE16(data[0]) << 16 | XAC_BE16(data[1]);
        memcpy(&vector->m_names, &names, 4);
        data += 2;
        vector->m_names.m_hasHigh = 0;
        vector->m_names.m_hasLow = 0;
    } else {
        memcpy(&vector->m_names, &g_noNames, 4);
    }
    vector->m_way.m_hasAreas = 0;
    vector->m_way.m_hasHigh = 1;
    vector->m_way.m_hasLow = 1;
    vector->m_from = 0x3ffff;
    vector->m_to = 0x3ffff;
    xacGetPointKey(block, &vector->m_attributes);
    if (vector->m_way.m_hasMarks) {
        value = XAC_BE16(*data++);
        while (isSet(value, 14))
            value = XAC_BE16(*data++);
    }
    if (tail)
        data = tail;
    if (version > 3 && vector->m_way.m_hasLinks) {
        unsigned link = XAC_BE16(*data++);
        while (isSet(link, 14)) {
            link = XAC_BE16(*data++);
            if (isSet(link, 13)) {
                if (isSet(XAC_BE16(*data++), 14))
                    data++;
            }
        }
    }
    if ((((int)vector->m_attributes.m_kind - 1) & 3) + 1 > 1) {
        vector->m_length = readLength(data);
        vector->m_hasLength = -1;
        if (version == 2 || (version > 2 && block[61] < 0)) {
            data++;
            vector->m_otherLength = readLength(data);
        } else {
            vector->m_otherLength = 0;
        }
    } else {
        vector->m_length = 0;
        vector->m_hasLength = 0;
        vector->m_otherLength = 0;
    }
    return 0;
}

int xacCacheVector(SXacGlobals *state, const char *block, unsigned number, unsigned offset, short kinds)
{
    if (!state)
        return -1;
    if (offset <= 1)
        return -1;
    if (!block) {
        block = (const char *)xacGetVectorBlock(number);
        if (!block)
            return -1;
    }
    char layers = block[57];
    __asm__ ("" : "=r" (layers) : "0" (layers));
    int layer = ((((unsigned)layers >> 1 & 3) - 1) & 3) + 1;
    if (lacksLayer(state, layer))
        return 1;
    return cacheVector(state, block, number, offset, kinds);
}
