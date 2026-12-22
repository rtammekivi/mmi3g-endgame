/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -fno-defer-pop */
#include "dbmData.h"
#include "dbmTrace.h"

enum { STEP_FREE, STEP_COLLECT, STEP_COMPACT, TRACE_TEXT_SIZE = 30, REDUCE_FACTOR = 8, ALIGNMENT = 512 };

struct SFreeChain {
    int m_unknown0;
    SMemoryBlock *m_first;
    SMemoryBlock *m_last;
};

extern int s_isHighAllowed __asm__("d_09a5bed0");
extern const char s_noTotal[] __asm__("s_098994ac");
extern const char s_noBlock[] __asm__("s_09899588");
extern const char s_notFree[] __asm__("s_09899600");
extern const char s_allocating[] __asm__("s_09899688");
extern const char s_allocate[] __asm__("s_09899694");
extern const char s_failedTwice[] __asm__("s_098996a0");
extern const char s_failed[] __asm__("s_098996d4");
extern const char s_failedBlock[] __asm__("s_098996f8");
extern const char s_allocated[] __asm__("s_098998a8");
extern const char s_allocateHigh[] __asm__("s_098998c8");
extern const char s_failedHigh[] __asm__("s_098998e0");
extern const char s_failedHighBlock[] __asm__("s_0989990c");
extern const char s_noAligned[] __asm__("s_0989992c");

int formatText(char *text, int size, const char *format, ...) __asm__("FUN_08e85840");
int freeMemory(int area, int *total) __asm__("FUN_08eae370");
void compactMemory(int area) __asm__("FUN_08ec3f84");
void reduceMemory(int area, int size) __asm__("FUN_08ec3f58");
int getChain(int area, SFreeChain *chain) __asm__("FUN_08eadee0");
int gapAfter(const SMemoryBlock *block) __asm__("FUN_08eae8d8");
char *insertBlock(SMemoryBlock *memory, int size, SMemoryBlock *after) __asm__("FUN_08eba160");
char *insertBlockHigh(SMemoryBlock *memory, int size, SMemoryBlock *before) __asm__("FUN_08eba51c");
void collectMemory(int area, int mode, int size, const char *reason) __asm__("FUN_08ec3bb4");
int alignSize(int size) __asm__("FUN_08ebdee4");
void prepareHigh(int area) __asm__("FUN_08ec3f20");
void moveBlock(SMemoryBlock *memory, int data, int mode, int offset) __asm__("FUN_08eaed40");
int resizeBlock(SMemoryBlock *memory, int size) __asm__("FUN_08eae910");
int createFreeBlock(int area, int size, int *total, int isMeasured, int isReduced) __asm__("FUN_08ec3fa4");
char *allocateMemory(int area, SMemoryBlock *memory, int size, int limit) __asm__("FUN_08ec405c");
char *allocateMemoryHigh(int area, SMemoryBlock *memory, int size) __asm__("FUN_08ec41f0");
char *allocateAreaSectors(int area, SMemoryBlock *memory, int count) __asm__("FUN_08ec4344");

int createFreeBlock(int area, int size, int *total, int isMeasured, int isReduced)
{
    if (!isMeasured)
        freeMemory(area, total);
    if (!total) {
        dbmTrace(&traceNavError, s_noTotal, -1, 417);
        return 0;
    }
    if (*total >= size) {
        if (isReduced) {
            if (*total < size * REDUCE_FACTOR)
                reduceMemory(area, size);
            else
                reduceMemory(area, 0);
        } else {
            compactMemory(area);
        }
        if (freeMemory(area, total) >= size)
            return 1;
    }
    return 0;
}

char *allocateMemory(int area, SMemoryBlock *memory, int size, int limit)
{
    SFreeChain chain;
    if (!memory) {
        dbmTrace(&traceNavError, s_noBlock, -1, 103);
        return 0;
    }
    if (memory->m_address) {
        dbmTrace(&traceNavError, s_notFree, -1, 111, memory);
        traceBlock(s_allocating, memory);
        freeBlock(memory);
    }
    getChain(area, &chain);
    for (int step = STEP_FREE; step <= STEP_COMPACT; step++) {
        int total = 0;
        int isCollecting = step == STEP_COLLECT;
        int isUnlimited = limit < 0;
        if (!(isUnlimited & isCollecting)) {
            switch (step) {
            case STEP_COLLECT:
                collectMemory(area, 0, limit > 0 ? limit : -1, s_allocate);
                break;
            case STEP_COMPACT:
                compactMemory(area);
                break;
            }
            SMemoryBlock *best = 0;
            int bestSize = size - 1;
            for (SMemoryBlock *block = chain.m_first; block;) {
                SMemoryBlock *next = block->m_next;
                if (next) {
                    int gap = gapAfter(block);
                    total += gap;
                    if (areBoth(limit > 0, gap >= limit))
                        return insertBlock(memory, limit, block);
                    if (gap > bestSize) {
                        bestSize = gap;
                        best = block;
                    }
                }
                block = next;
            }
            if (best)
                return insertBlock(memory, bestSize, best);
            if (total < size)
                break;
            if (step > STEP_FREE)
                dbmTrace(&traceDbm, s_failedTwice);
        }
    }
    dbmTrace(0, s_failed, size);
    traceBlock(s_failedBlock, memory);
    return 0;
}

static inline char *allocateFromEnd(int area, SMemoryBlock *memory, int size)
{
    SFreeChain chain;
    char text[32];
    int total;
    if (!memory) {
        dbmTrace(&traceNavError, s_noBlock, -1, 450);
        return 0;
    }
    if (memory->m_address) {
        dbmTrace(&traceNavError, s_notFree, -1, 459, memory);
        formatText(text, TRACE_TEXT_SIZE, s_allocateHigh, area);
        traceBlock(text, memory);
        freeBlock(memory);
    }
    getChain(area, &chain);
    freeMemory(area, &total);
    if (total >= alignSize(size)) {
        prepareHigh(area);
        for (SMemoryBlock *block = chain.m_last; block;) {
            SMemoryBlock *previous = block->m_previous;
            if (previous) {
                char *end = previous->m_address + alignSize(previous->m_size);
                end += alignSize(size);
                if (end <= block->m_address) {
                    char *address = insertBlockHigh(memory, size, block);
                    dbmTrace(0, s_allocated, size, address);
                    return address;
                }
            }
            block = previous;
        }
    }
    dbmTrace(&traceDbm, s_failedHigh, size);
    traceBlock(s_failedHighBlock, memory);
    return 0;
}

char *allocateMemoryHigh(int area, SMemoryBlock *memory, int size)
{
    if (s_isHighAllowed)
        return allocateFromEnd(area, memory, size);
    return allocateMemory(area, memory, size, size);
}

char *allocateAreaSectors(int area, SMemoryBlock *memory, int count)
{
    int size = count * SECTOR_SIZE;
    char *address = allocateMemoryHigh(area, memory, size + ALIGNMENT - 1);
    if (!address)
        return 0;
    moveBlock(memory, 0, 0, ((int)address + ALIGNMENT - 1 & -ALIGNMENT) - (int)address);
    resizeBlock(memory, size);
    if (memory)
        return memory->m_address;
    dbmTrace(&traceNavError, s_noAligned, -1, 285);
    return 0;
}
