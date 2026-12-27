/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-optimize-sibling-calls */
/* asmtree-syms: memset=0x0804b7cc */

#include "xacVectors.h"
#include "xacTrace.h"

extern const char s_checkFailed[] __asm__("s_09432904");

extern "C" void *memset(void *destination, int value, unsigned size);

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

int xacFirstVector(SXacGlobals *state, SXacVectorIterator *iterator, SXacVectorInfo *info) __asm__("FUN_0827185c");
int xacNextVector(SXacVectorIterator *iterator, SXacVectorInfo *info) __asm__("FUN_08271dbc");
int xacGetFirstVectorInArea(SXacVectorIterator *iterator, SXacVectorInfo *info, const SXacPos *low, const SXacPos *high,
                            short minClass, short maxClass, int isUnchecked) __asm__("FUN_08271eb4");

int xacGetFirstVectorInArea(SXacVectorIterator *iterator, SXacVectorInfo *info, const SXacPos *low, const SXacPos *high,
                            short minClass, short maxClass, int isUnchecked)
{
    if (!info)
        return -1;
    if (!iterator)
        return -1;
    if (!low)
        return -1;
    if (!high)
        return -1;
    iterator->m_checkMark = xacCheckMark();
    if (iterator->m_checkMark < 0) {
        xacTrace(s_checkFailed);
        iterator->m_kind = XAC_ITERATOR_DONE;
        return -1;
    }
    iterator->m_kind = isUnchecked ? 8 : 1;
    iterator->m_next = xacFirstVector;
    iterator->m_minClass = minClass;
    iterator->m_maxClass = maxClass;
    memset(&iterator->m_scan, 0, sizeof(iterator->m_scan));
    iterator->m_scan.m_area.m_low.m_x = low->m_x;
    iterator->m_scan.m_area.m_low.m_y = low->m_y;
    iterator->m_scan.m_area.m_high.m_x = high->m_x;
    iterator->m_scan.m_area.m_high.m_y = high->m_y;
    char flag;
    if (isUnchecked)
        flag = 1;
    else
        flag = 0;
    iterator->m_scan.m_area.m_isUnchecked = flag;
    return xacNextVector(iterator, info);
}
