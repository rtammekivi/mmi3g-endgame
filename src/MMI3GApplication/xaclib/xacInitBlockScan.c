/* cflags: -std=gnu99 -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-strict-aliasing */

#include "xacVectors.h"
#include "xacTrace.h"

extern const char s_noBlock[] __asm__("s_09432614");

enum EXacScanState {
    XAC_SCAN_FAILED = -1,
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
    short m_kind;
    int (*m_next)(void);
    int m_checkMark;
    short m_minClass;
    short m_maxClass;
    SXacAreaScan m_scan;
} SXacVectorIterator;

typedef struct {
    unsigned short m_value;
} SXacBlockOffset;

SXacVectorBlock *xacCheckBlock(const SXacBlockRef *ref) __asm__("FUN_08270f7c");
int xacInitBlockScan(SXacVectorIterator *iterator, int isIndexed) __asm__("FUN_08271034");

static inline int xacReadWord(int value)
{
    __asm__("swap.b %0, %0;" : "=r"(value) : "0"(value));
    return value;
}

static inline int xacStartScan(SXacVectorIterator *iterator, int isIndexed)
{
    SXacBlockRef *ref = &iterator->m_scan.m_ref;
    SXacVectorBlock *block = xacCheckBlock(ref);
    unsigned short version;
    if (!block) {
        xacTrace(s_noBlock);
        return XAC_SCAN_FAILED;
    }
    iterator->m_scan.m_elements = xacReadWord((short)block->m_elements);
    iterator->m_scan.m_element = 0;
    ref->m_state = 1;
    ref->m_index = 0;
    version = ref->m_version = xacReadWord((short)block->m_version);
    if (version <= 2) {
        iterator->m_scan.m_offset = 60;
    } else {
        SXacBlockOffset offset;
        iterator->m_scan.m_offset = offset.m_value = xacReadWord((short)block->m_firstOffset);
        if (version > 4) {
            unsigned index = XAC_BE32(block->m_index);
            ref->m_index = index;
            if (index) {
                unsigned short indexVersion = xacReadWord((short)block->m_indexVersion);
                if (indexVersion != 1)
                    return XAC_SCAN_FAILED;
                if (isIndexed) {
                    iterator->m_scan.m_groupOffset = offset.m_value;
                    while (0) { }
                    iterator->m_scan.m_offset = 0;
                } else {
                    iterator->m_scan.m_offset = 1;
                    ref->m_state = isIndexed;
                }
            }
        }
    }
    return XAC_SCAN_VECTORS;
}

int xacInitBlockScan(SXacVectorIterator *iterator, int isIndexed)
{
    return xacStartScan(iterator, isIndexed);
}
