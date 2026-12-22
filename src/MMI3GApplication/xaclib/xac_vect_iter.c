/* cflags: -std=gnu99 -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-strict-aliasing -fno-rerun-cse-after-loop */
/* asmtree-syms: memset=0x0804b7cc */

#include "xacVectors.h"
#include "xacTrace.h"

extern const char s_xac_vect_iter[] __asm__("s_094325bc");
extern const char s_noStreetMark[] __asm__("s_09432930");
extern const char s_vectorsChanged[] __asm__("s_094328bc");
extern const char s_vectorsChangedMeanwhile[] __asm__("s_094328e0");
extern char g_iteratorMutex[] __asm__("d_094329c8");
#define XAC_SOURCE_FILE s_xac_vect_iter

void *memset(void *destination, int value, unsigned size);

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

int xacScanNextBlock(SXacVectorIterator *iterator) __asm__("FUN_08270fc4");
unsigned xacBlockEnd(SXacVectorBlock *block) __asm__("FUN_082710fc");
int xacFirstVectorInStreet(SXacGlobals *state, SXacVectorIterator *iterator, SXacVectorInfo *info) __asm__("FUN_08271c18");
int xacNextVector(SXacVectorIterator *iterator, SXacVectorInfo *info) __asm__("FUN_08271dbc");
int xacGetFirstVectorInStreet(SXacVectorIterator *iterator, SXacVectorInfo *info, unsigned name, int minClass,
                              short maxClass) __asm__("FUN_08271f80");

unsigned xacBlockEnd(SXacVectorBlock *block)
{
    unsigned end = XAC_BE32(block->m_size) + 20;
#define XAC_LIMIT_END(position) \
    { \
        unsigned offset = XAC_BE32(position); \
        if (offset) { \
            if (end > offset) \
                end = offset; \
        } \
    }
    switch (XAC_BE16(block->m_version)) {
    case 0:
    case 1:
    case 2:
    case 3:
        if (end > 0x8000)
            end = 0x8000;
        return end;
    case 4:
        if (end > 0x8000)
            end = 0x8000;
        XAC_LIMIT_END(block->m_offset50)
        XAC_LIMIT_END(block->m_offset54)
        XAC_LIMIT_END(block->m_offset60)
        return end;
    case 5:
        XAC_LIMIT_END(block->m_offset50)
        XAC_LIMIT_END(block->m_offset54)
        XAC_LIMIT_END(block->m_offset60)
        {
            unsigned offset = XAC_BE32(block->m_index);
            if (offset) {
                if (end > offset)
                    end = offset;
            } else if (end > 0x8000) {
                end = 0x8000;
            }
        }
        return end;
    default:
        return XAC_BE32(block->m_end);
    }
}

int xacScanNextBlock(SXacVectorIterator *iterator)
{
    unsigned short number = iterator->m_scan.m_area.m_ref.m_number;
    for (;;) {
        if (--iterator->m_scan.m_area.m_ref.m_tilesLeft == 0xffff)
            return XAC_SCAN_NEXT_TILE;
        SXacVectorBlock *block = xacGetVectorBlock(++number);
        if (block && XAC_BE16(block->m_vectors)) {
            iterator->m_scan.m_area.m_ref.m_block = block;
            iterator->m_scan.m_area.m_ref.m_number = XAC_BE16(block->m_number);
            return XAC_SCAN_CHECK_BLOCK;
        }
    }
}

int xacNextVector(SXacVectorIterator *iterator, SXacVectorInfo *info)
{
    int result;
    SXacGlobals *state;
    XAC_ASSERT(iterator, 2185);
    if (!iterator)
        return -1;
    XAC_ASSERT(info, 2188);
    if (!info)
        return -1;
    if (iterator->m_kind == XAC_ITERATOR_DONE)
        return -1;
    state = xacState();
    if (!state) {
        iterator->m_kind = XAC_ITERATOR_DONE;
        return -1;
    }
    result = -1;
    xacLock(g_iteratorMutex);
    if (iterator->m_checkMark != xacCheckMark() && iterator->m_kind != XAC_ITERATOR_AREA_UNCHECKED) {
        xacTrace(s_vectorsChanged);
    } else {
        result = iterator->m_next(state, iterator, info);
        if (result == 0) {
            if (iterator->m_checkMark != xacCheckMark() && iterator->m_kind != XAC_ITERATOR_AREA_UNCHECKED) {
                xacTrace(s_vectorsChangedMeanwhile);
                result = -1;
            }
        }
    }
    xacUnlock(g_iteratorMutex, 2227);
    if (result)
        iterator->m_kind = XAC_ITERATOR_DONE;
    return result;
}

int xacGetFirstVectorInStreet(SXacVectorIterator *iterator, SXacVectorInfo *info, unsigned name, int minClass,
                              short maxClass)
{
    int result;
    XAC_ASSERT(iterator, 2142);
    if (!iterator)
        return -1;
    iterator->m_checkMark = xacCheckMark();
    if (iterator->m_checkMark < 0) {
        xacTrace(s_noStreetMark, name);
        result = -1;
    } else {
        iterator->m_kind = XAC_ITERATOR_STREET;
        iterator->m_next = xacFirstVectorInStreet;
        iterator->m_minClass = minClass;
        iterator->m_maxClass = maxClass;
        memset(&iterator->m_scan, 0, 48);
        iterator->m_scan.m_street.m_name = name;
        result = xacNextVector(iterator, info);
    }
    return result;
}
