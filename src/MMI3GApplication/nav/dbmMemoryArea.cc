/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin */
/* asmtree-syms: __movstrSI12_i4=0x0804d180 */
#include "dbmMemory.h"

enum { MAX_AREAS = 2, AREA_KIND = 0 };

struct SMemoryRange {
    SMemoryBlock *m_first;
    SMemoryBlock *m_last;
};

int initArea(char *start, char *end, SMemoryBlock *head, SMemoryBlock *tail, int size, int kind)
    __asm__("FUN_08eade4c");
SMemoryBlock *getNextBlock(SMemoryCursor *cursor) __asm__("FUN_08eadf58");
int updateAreaChecksum(SMemoryBlock *block) __asm__("FUN_08eae064");
int getLargestGap(unsigned int area, int *total) __asm__("FUN_08eae370");
int updateRangeChecksum(SMemoryRange *range) __asm__("FUN_08eaaf48");
void initGlobalArea() __asm__("FUN_08eaba88");

extern SMemoryArea memoryAreas[] __asm__("d_09d229e0");

extern const char memblpInitAreaHeadOrText[] __asm__("s_09887b40");
extern const char dbmMmpNextStepPtrText[] __asm__("s_09887c00");
extern const char loopDetectedText[] __asm__("s_09887c80");
extern const char memblockNotInAreaText[] __asm__("s_09887cf0");
extern const char tailNotFoundText[] __asm__("s_09887d6c");
extern const char tailIsNotLastText[] __asm__("s_09887ddc");
extern const char dbmMmpCrcUpdateAreaText[] __asm__("s_09887e4c");

int initArea(char *start, char *end, SMemoryBlock *head, SMemoryBlock *tail, int size, int kind)
{
    if (__builtin_expect(!head || !tail, 0)) {
        navTrace(navInfo, memblpInitAreaHeadOrText, head, tail);
        return -1;
    }
    unsigned char part = kind;
    initMemoryBlock(head, 0, 0, part);
    initMemoryBlock(tail, 0, 1, part);
    head->m_memory = start;
    head->m_data = start;
    head->m_size = size;
    head->m_previous = 0;
    head->m_next = tail;
    tail->m_memory = end;
    tail->m_data = end;
    tail->m_size = 0;
    tail->m_previous = head;
    tail->m_next = 0;
    return 0;
}

int getMemoryArea(unsigned int id, SMemoryArea *area)
{
    if (id >= MAX_AREAS)
        return -1;
    if (!area)
        return -2;
    *area = memoryAreas[id];
    return 0;
}

SMemoryBlock *getNextBlock(SMemoryCursor *cursor)
{
    if (!cursor) {
        navTrace(xacTraceChannel, dbmMmpNextStepPtrText, -1, 652);
        return 0;
    }
    SMemoryBlock *block = cursor->m_block;
    if (!block)
        return 0;
    if (cursor->m_count > cursor->m_limit) {
        navTrace(xacTraceChannel, loopDetectedText, -1, 668);
        return 0;
    }
    cursor->m_count++;
    if (block >= cursor->m_first && block <= *(SMemoryBlock **)cursor->m_last) {
        cursor->m_block = block->m_next;
    } else {
        XAC_TRACE(memblockNotInAreaText, -1, 680, block);
        cursor->m_block = 0;
    }
    if (!cursor->m_block) {
        if (block != cursor->m_last)
            navTrace(xacTraceChannel, tailNotFoundText, -1, 689);
    } else if (block == cursor->m_last) {
        navTrace(xacTraceChannel, tailIsNotLastText, -1, 696);
    }
    return cursor->m_block;
}

int setMemoryArea(unsigned int id, SMemoryArea area)
{
    if (id >= MAX_AREAS)
        return -1;
    memoryAreas[id] = area;
    return 0;
}

int updateAreaChecksum(SMemoryBlock *block)
{
    SMemoryArea area;
    SMemoryRange range;
    if (!block) {
        navTrace(navInfo, dbmMmpCrcUpdateAreaText);
        return -1;
    }
    int result = getMemoryArea(block->m_id, &area);
    if (result)
        return result;
    if (!block->m_size)
        return 0;
    if (!area.m_block)
        return -1;
    range.m_first = area.m_first;
    range.m_last = area.m_last;
    switch (block->m_id) {
    case 0:
        result = -1;
        break;
    case 1:
        result = updateRangeChecksum(&range);
        break;
    case 2:
        result = -1;
        break;
    }
    return result;
}

int getLargestGap(unsigned int area, int *total)
{
    int sum = 0;
    int largest = 0;
    SMemoryArea current;
    getMemoryArea(area, &current);
    SMemoryBlock *block = current.m_first;
    while (block) {
        SMemoryBlock *next = block->m_next;
        if (!next)
            break;
        int gap = next->m_memory - (block->m_memory + roundMemorySize(block->m_size));
        if (gap > 0) {
            sum += gap;
            if (gap > largest)
                largest = gap;
        }
        block = next;
    }
    if (total)
        *total = sum;
    return largest;
}
