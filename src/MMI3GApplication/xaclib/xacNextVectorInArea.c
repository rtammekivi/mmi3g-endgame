/* cflags: -std=gnu99 -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-optimize-sibling-calls */

#include "xacVectors.h"
#include "xacTrace.h"

extern const char s_noScanBlock[] __asm__("s_094326e8");
extern const char s_noIndexBlock[] __asm__("s_094326b0");
extern const char s_noVectorBlock[] __asm__("s_09432678");

typedef struct SXacVectorIterator SXacVectorIterator;
typedef int (*TXacNextVector)(SXacGlobals *state, SXacVectorIterator *iterator, SXacVectorInfo *info);

enum EXacIteratorKind {
    XAC_ITERATOR_DONE = 0,
    XAC_ITERATOR_AREA = 1,
    XAC_ITERATOR_STREET = 2,
    XAC_ITERATOR_AREA_UNCHECKED = 8
};

enum EXacScanState {
    XAC_SCAN_FAILED = -1,
    XAC_SCAN_NEXT_TILE = 1,
    XAC_SCAN_NEXT_BLOCK = 2,
    XAC_SCAN_CHECK_BLOCK = 3,
    XAC_SCAN_START_BLOCK = 4,
    XAC_SCAN_VECTORS = 5
};

typedef struct {
    SXacVectorBlock *m_block;
    unsigned m_index;
    int m_tile;
    unsigned short m_number;
    unsigned short m_tilesLeft;
    unsigned short m_version;
    short m_state;
} SXacBlockRef;

typedef struct {
    SXacBlockRef m_ref;
    unsigned short m_offset;
    unsigned short m_elements;
    unsigned short m_element;
    short m_reserved1a;
    SXacPos m_low;
    SXacPos m_high;
    unsigned m_groupOffset;
    short m_groupElements;
    char m_isUnchecked;
} SXacAreaScan;

typedef struct {
    int m_reserved0;
    unsigned m_name;
    int m_words[10];
} SXacStreetScan;

struct SXacVectorIterator {
    short m_kind;
    TXacNextVector m_next;
    int m_checkMark;
    short m_minClass;
    short m_maxClass;
    union {
        SXacAreaScan m_area;
        SXacStreetScan m_street;
    } m_scan;
};

typedef struct {
    unsigned short m_kind;
    int m_offset;
    int m_left;
    int m_bottom;
    int m_right;
    int m_top;
    unsigned short m_data;
} SXacVectorElement;

int xacNextScanBlock(SXacGlobals *state, SXacVectorIterator *iterator, const SXacPos *box) __asm__("FUN_08270ec8");
int xacScanNextBlock(SXacVectorIterator *iterator) __asm__("FUN_08270fc4");
int xacInitBlockScan(SXacVectorIterator *iterator, int isIndexed) __asm__("FUN_08271034");
char *xacCheckBlock(SXacBlockRef *block) __asm__("FUN_08270f7c");
unsigned xacBlockEnd(char *block) __asm__("FUN_082710fc");
int xacReadElement(const char *block, const char *data, SXacVectorElement *element) __asm__("FUN_08270da0");
int xacCrossesBox(const SXacPos *box, const SXacPos *from, const SXacPos *to) __asm__("FUN_08271290");
int xacGetVectorClass(const char *vector) __asm__("FUN_082731ec");
int xacReadVectorAt(SXacGlobals *state, char *block, unsigned short number, unsigned short offset, int direction,
                    SXacVectorInfo *info, int mode) __asm__("FUN_08272ef4");
int xacGetVectorSize(const char *vector) __asm__("FUN_08273360");
int xacGetElementSize(const char *element) __asm__("FUN_082733b4");
int xacNextVectorInArea(SXacGlobals *state, SXacVectorIterator *iterator, SXacVectorInfo *info, int step)
    __asm__("FUN_0827134c");

static inline int lacksLayer(const SXacGlobals *state, int layer)
{
    return !(((const unsigned char *)state)[4] >> layer & 1);
}

static inline int isInArea(const SXacVectorElement *element, const SXacVectorIterator *iterator)
{
    return element->m_left <= iterator->m_scan.m_area.m_high.m_x
           && element->m_right >= iterator->m_scan.m_area.m_low.m_x
           && element->m_bottom <= iterator->m_scan.m_area.m_high.m_y
           && element->m_top >= iterator->m_scan.m_area.m_low.m_y;
}

static inline int isOtherClass(const SXacVectorIterator *iterator, const char *block, unsigned offset)
{
    if (iterator->m_minClass >= 0 || iterator->m_maxClass >= 0) {
        int kind = xacGetVectorClass(block + offset);
        if (iterator->m_minClass >= 0 && iterator->m_minClass > kind)
            return 1;
        if (iterator->m_maxClass >= 0 && iterator->m_maxClass < kind)
            return 1;
    }
    return 0;
}

static inline int hasTag(const char *block)
{
    return block[0] == 'V' && block[1] == 'E';
}

static inline unsigned swapWord(unsigned value)
{
    unsigned swapped;
    __asm__("swap.b %0, %0;" : "=r"(swapped) : "0"(value));
    return (unsigned short)swapped;
}

static inline short scanIndex(SXacGlobals *state, SXacVectorIterator *iterator, SXacVectorInfo *info, SXacBlockRef *ref)
{
    char *block = xacCheckBlock(ref);
    if (!block) {
        xacTrace(s_noIndexBlock);
        return -1;
    }
    short *step = &ref->m_state;
    if (*step == 1) {
        SXacVectorElement element;
        unsigned offset = iterator->m_scan.m_area.m_groupOffset;
        if (!offset)
            return 2;
        if (!hasTag(block)) {
            xacTrace(s_noVectorBlock);
            return -1;
        }
        const char *data = block + offset;
        unsigned end = xacBlockEnd(block);
        if (data - block + 22 >= end)
            return 2;
        iterator->m_scan.m_area.m_groupElements = (unsigned char)data[1] + 1;
        xacReadElement(block, data, &element);
        iterator->m_scan.m_area.m_groupOffset = element.m_offset;
        if (!isInArea(&element, iterator)) {
            if (element.m_offset)
                return 5;
            return 2;
        }
        iterator->m_scan.m_area.m_offset = element.m_data >> 1;
        *step = 3;
    }
    if (*step == 3) {
        unsigned short *position = &iterator->m_scan.m_area.m_offset;
        unsigned short index = *position;
        unsigned count = XAC_BE16(((SXacVectorBlock *)block)->m_indexCount);
        const short *starts = (const short *)(block + ref->m_index);
        const char *marks = (const char *)starts + count * 2 + 2;
        for (;; index++) {
            if (index >= count)
                return 2;
            unsigned char mark = marks[index];
            if (mark) {
                if (mark == 255)
                    return 2;
                if (--iterator->m_scan.m_area.m_groupElements == 0) {
                    *step = 1;
                    return 5;
                }
            }
            unsigned offset = swapWord(starts[index]) * 2;
            if ((XAC_BE16(*(const short *)(block + offset)) & 0xc000) != 0xc000)
                continue;
            if (isOtherClass(iterator, block, offset))
                continue;
            if (xacReadVectorAt(state, block, iterator->m_scan.m_area.m_ref.m_number, index * 2, 1, info, 0))
                continue;
            if (xacCrossesBox(&iterator->m_scan.m_area.m_low, (const SXacPos *)&info->m_head,
                              (const SXacPos *)&info->m_vector.m_head)) {
                *position = index + 1;
                return 0;
            }
        }
    }
    return -1;
}

static inline short scanBlock(SXacGlobals *state, SXacVectorIterator *iterator, SXacVectorInfo *info, SXacBlockRef *ref)
{
    short result = -1;
    char *block = xacCheckBlock(ref);
    if (!block) {
        xacTrace(s_noScanBlock);
        return -1;
    }
    unsigned short *position = &iterator->m_scan.m_area.m_offset;
    const char *data = block + *position;
    short *step = &iterator->m_scan.m_area.m_ref.m_state;
    unsigned end = xacBlockEnd(block);
    switch (*step) {
    case 1: {
        SXacVectorElement element;
        if (data - block + 22 >= end)
            return 2;
        iterator->m_scan.m_area.m_groupElements = (unsigned char)data[1];
        int size = xacReadElement(block, data, &element);
        iterator->m_scan.m_area.m_groupOffset = element.m_offset;
        if (!(element.m_left <= iterator->m_scan.m_area.m_high.m_x
              && element.m_right >= iterator->m_scan.m_area.m_low.m_x
              && element.m_bottom <= iterator->m_scan.m_area.m_high.m_y
              && element.m_top >= iterator->m_scan.m_area.m_low.m_y)) {
            if (!element.m_offset)
                return 2;
            *position = element.m_offset;
            return 5;
        }
        data += size;
        *step = 2;
    }
    case 2:
        if (iterator->m_scan.m_area.m_element >= iterator->m_scan.m_area.m_elements)
            return 2;
        if (data - block + 4 >= end)
            return 2;
        data += xacGetElementSize(data);
        *step = 3;
    case 3:
        for (;;) {
            unsigned offset = data - block;
            if (offset + 2 > end)
                return 2;
            unsigned value = XAC_BE16(*(const short *)data);
            unsigned kind = value & 0xc000;
            if (__builtin_expect(!kind, 1)) {
                data += 2;
                if (value) {
                    short *count = (short *)&iterator->m_scan.m_area.m_element;
                    __asm__ ("" : "=r" (count) : "0" (count));
                    ++*count;
                    count += 12;
                    int left = --*count;
                    count -= 15;
                    if (left == 0)
                        *count = 1;
                    else
                        *count = 2;
                    result = 5;
                    break;
                }
                value = XAC_BE16(*(const short *)(data + 10));
                if (value >> 15 & 1)
                    data += 16;
                else
                    data += 12;
            } else {
                if (kind == 0xc000 && !isOtherClass(iterator, data, 0)) {
                    if (!xacReadVectorAt(state, block, iterator->m_scan.m_area.m_ref.m_number, offset, 1, info, 0)) {
                        if (xacCrossesBox(&iterator->m_scan.m_area.m_low, (const SXacPos *)&info->m_head,
                                          (const SXacPos *)&info->m_vector.m_head))
                            result = 0;
                    }
                }
                int length = xacGetVectorSize(data);
                if (length <= 0)
                    return -1;
                data += length;
            }
            if (result != -1)
                break;
        }
        *position = data - block;
        return result;
    }
    return -1;
}

int xacNextVectorInArea(SXacGlobals *state, SXacVectorIterator *iterator, SXacVectorInfo *info, int step)
{
    for (;;) {
        switch (step) {
        case XAC_SCAN_NEXT_TILE:
            step = xacNextScanBlock(state, iterator, &iterator->m_scan.m_area.m_low);
            break;
        case XAC_SCAN_NEXT_BLOCK:
            step = xacScanNextBlock(iterator);
            break;
        case XAC_SCAN_CHECK_BLOCK: {
            SXacVectorBlock *block = iterator->m_scan.m_area.m_ref.m_block;
            char flags = block->m_reserved38[1];
            __asm__ ("" : "=r" (flags) : "0" (flags));
            int layer = (((unsigned)flags >> 1 & 3) - 1 & 3) + 1;
            int next;
            if (lacksLayer(state, layer)) {
                next = XAC_SCAN_NEXT_BLOCK;
            } else {
                next = XAC_SCAN_NEXT_BLOCK;
                if ((int)XAC_BE32(block->m_right) <= iterator->m_scan.m_area.m_high.m_x
                    && (int)XAC_BE32(block->m_top) <= iterator->m_scan.m_area.m_high.m_y
                    && (int)XAC_BE32(block->m_left) >= iterator->m_scan.m_area.m_low.m_x
                    && (int)XAC_BE32(block->m_bottom) >= iterator->m_scan.m_area.m_low.m_y)
                    next = XAC_SCAN_START_BLOCK;
            }
            step = (short)next;
            break;
        }
        case XAC_SCAN_START_BLOCK:
            step = xacInitBlockScan(iterator, 1);
            break;
        case XAC_SCAN_VECTORS: {
            SXacBlockRef *ref = &iterator->m_scan.m_area.m_ref;
            if (ref->m_index)
                step = scanIndex(state, iterator, info, ref);
            else
                step = scanBlock(state, iterator, info, ref);
            break;
        }
        case 0:
            return 0;
        default:
            return step < 0 ? step : -1;
        }
    }
}
