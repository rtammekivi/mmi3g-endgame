/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin */
/* asmtree-syms: malloc=0x0805e5e0 free=0x0805e7a0 */
#include "dbmMemory.h"

struct SProcessCache {
    int m_generation;
    int m_4[3];
};

enum { PROCESS_CACHE = 1 };

SProcessCache *getThreadData(int key) __asm__("FUN_08e88220");
int setThreadData(int key, SProcessCache *cache) __asm__("FUN_08e881dc");
void initProcessCache(int *cache) __asm__("FUN_08ea3f68");
void requestFreeMemory(SMemoryBlock *block, int size, const char *text) __asm__("FUN_08eb4668");
void waitForMemory() __asm__("FUN_08eb4a34");
void compactMemory() __asm__("FUN_08eb49dc");
int getFreeMemory(int *total) __asm__("FUN_08ebe7b4");
int getFreeSpace(const SMemoryBlock *block) __asm__("FUN_08eae8d8");
char *allocateMemory(SMemoryBlock *block, int size, int wanted) __asm__("FUN_08eba268");
char *allocateHighMemory(SMemoryBlock *block, int size) __asm__("FUN_08eba620");
SProcessCache *getProcessCache() __asm__("FUN_08eb9fa8");
char *insertBlockBehind(SMemoryBlock *block, int size, SMemoryBlock *hint) __asm__("FUN_08eba160");
char *resizeBlock(SMemoryBlock *block, int minimum, int maximum) __asm__("FUN_08eba41c");
char *insertBlockBefore(SMemoryBlock *block, int size, SMemoryBlock *hint) __asm__("FUN_08eba51c");
extern "C" void *malloc(unsigned int size);
extern "C" void free(void *data);

extern int isMemorySplit __asm__("d_09a5be7c");
extern int cacheGeneration __asm__("d_09a5be78");

extern const char dbmGetProcCacheErrorText[] __asm__("s_0989109c");
extern const char dbmGetProcCacheErrorText2[] __asm__("s_098910cc");
extern const char memblkNotFreeMemText[] __asm__("s_098910f8");
extern const char hintblkIsFreeHintText[] __asm__("s_09891180");
extern const char hintblkHasNoNextHintText[] __asm__("s_0989120c");
extern const char notEnoughMemorySizeText[] __asm__("s_0989129c");
extern const char memblkNULLText[] __asm__("s_09891328");
extern const char allocatingText[] __asm__("s_098913a0");
extern const char allocateText[] __asm__("s_098913ac");
extern const char allocateMemoryFailedTrotzGarbageText[] __asm__("s_098913b8");
extern const char allocateMemoryFailedSizeText[] __asm__("s_098913ec");
extern const char blockToAllocateFailedText[] __asm__("s_09891410");
extern const char memblkIsFreeMemText[] __asm__("s_0989142c");
extern const char memblkHasNoNextMemText[] __asm__("s_098914b4");
extern const char reallocateMaxText[] __asm__("s_09891540");
extern const char reallocateText[] __asm__("s_09891550");
extern const char reallocateHasNotEnoughMemoryText[] __asm__("s_0989155c");
extern const char reallocateFailedText[] __asm__("s_09891590");
extern const char hintblkHasNoPrevHintText[] __asm__("s_098915c0");
extern const char allocByteAtAdrText[] __asm__("s_09891650");
extern const char allocateMemoryHighFailedSizeText[] __asm__("s_09891670");
extern const char blockToAllocateHighFailedText[] __asm__("s_0989169c");

SProcessCache *getProcessCache()
{
    SProcessCache *cache = getThreadData(PROCESS_CACHE);
    if (!cache) {
        cache = (SProcessCache *)malloc(sizeof(SProcessCache));
        if (!cache) {
            navTrace(navInfo, dbmGetProcCacheErrorText);
            return 0;
        }
        if (setThreadData(PROCESS_CACHE, cache) < 0) {
            free(cache);
            navTrace(navInfo, dbmGetProcCacheErrorText2);
            return 0;
        }
        cache->m_generation = 0;
    }
    int generation = cacheGeneration;
    if (cache->m_generation != generation) {
        initProcessCache(cache->m_4);
        cache->m_generation = generation;
    }
    return cache;
}

char *insertBlockBehind(SMemoryBlock *block, int size, SMemoryBlock *hint)
{
    if (!block || block->m_memory) {
        XAC_TRACE(memblkNotFreeMemText, -1, 263, block);
        return 0;
    }
    if (!hint || !hint->m_memory) {
        XAC_TRACE(hintblkIsFreeHintText, -1, 269, hint);
        return 0;
    }
    if (!hint->m_next) {
        XAC_TRACE(hintblkHasNoNextHintText, -1, 275, hint);
        return 0;
    }
    char *memory = hint->m_memory + roundMemorySize(hint->m_size);
    if (memory + size > hint->m_next->m_memory) {
        XAC_TRACE(notEnoughMemorySizeText, -1, 282, size);
        return 0;
    }
    dropChecksum(hint);
    block->m_data = 0;
    block->m_memory = memory;
    block->m_size = size;
    block->m_previous = hint;
    block->m_next = hint->m_next;
    hint->m_next = block;
    restoreChecksum(hint);
    if (block->m_next)
        block->m_next->m_previous = block;
    dropChecksum(block);
    return block->m_memory;
}

char *allocateMemory(SMemoryBlock *block, int size, int wanted)
{
    if (!block) {
        navTrace(xacTraceChannel, memblkNULLText, -1, 71);
        return 0;
    }
    if (block->m_memory) {
        XAC_TRACE(memblkNotFreeMemText, -1, 79, block);
        dumpMemoryBlock(allocatingText, block);
        releaseBlock(block);
    }
    for (int attempt = 0; attempt <= 2; attempt++) {
        int free = 0;
        if (__builtin_expect(attempt == 1 && wanted < 0, 0))
            continue;
        switch (attempt) {
        case 1:
            requestFreeMemory(0, wanted > 0 ? wanted : -1, allocateText);
            break;
        case 2:
            waitForMemory();
            break;
        }
        SMemoryBlock *found = 0;
        int best = size - 1;
        SMemoryBlock *next;
        for (SMemoryBlock *current = &navDatabase->m_memory.m_head; current; current = next) {
            next = current->m_next;
            if (next) {
                int space = getFreeSpace(current);
                free += space;
                if (__builtin_expect(wanted > 0 && space >= wanted, 0))
                    return insertBlockBehind(block, wanted, current);
                if (space > best) {
                    best = space;
                    found = current;
                }
            }
        }
        if (found)
            return insertBlockBehind(block, best, found);
        if (free < size)
            break;
        if (attempt > 0)
            navTrace(navInfo, allocateMemoryFailedTrotzGarbageText);
    }
    navTrace(*(const CNavTraceChannel *)0, allocateMemoryFailedSizeText, size);
    dumpMemoryBlock(blockToAllocateFailedText, block);
    return 0;
}

char *resizeBlock(SMemoryBlock *block, int minimum, int maximum)
{
    if (!block || !block->m_memory) {
        XAC_TRACE(memblkIsFreeMemText, -1, 340, block);
        return 0;
    }
    if (!block->m_next) {
        XAC_TRACE(memblkHasNoNextMemText, -1, 346, block);
        return 0;
    }
    if (maximum <= 0)
        requestFreeMemory(block, -1, reallocateMaxText);
    else if (maximum > block->m_next->m_memory - block->m_memory)
        requestFreeMemory(block, maximum, reallocateText);
    int size = block->m_next->m_memory - block->m_memory;
    if (size < minimum) {
        navTrace(navInfo, reallocateHasNotEnoughMemoryText, minimum, size);
        dumpMemoryBlock(reallocateFailedText, block);
        return 0;
    }
    if (__builtin_expect(maximum > 0 && size > maximum, 0))
        size = maximum;
    block->m_size = size;
    block->m_state = MEMORY_CHANGED;
    return block->m_memory;
}

char *insertBlockBefore(SMemoryBlock *block, int size, SMemoryBlock *hint)
{
    if (!block || block->m_memory) {
        XAC_TRACE(memblkNotFreeMemText, -1, 579, block);
        return 0;
    }
    if (!hint || !hint->m_memory) {
        XAC_TRACE(hintblkIsFreeHintText, -1, 585, hint);
        return 0;
    }
    if (!hint->m_previous) {
        XAC_TRACE(hintblkHasNoPrevHintText, -1, 591, hint);
        return 0;
    }
    char *end = hint->m_previous->m_memory + roundMemorySize(hint->m_previous->m_size) + roundMemorySize(size);
    if (end >= hint->m_memory) {
        XAC_TRACE(notEnoughMemorySizeText, -1, 597, size);
        return 0;
    }
    block->m_memory = hint->m_memory - roundMemorySize(size);
    block->m_data = 0;
    block->m_size = size;
    block->m_next = hint;
    block->m_previous = hint->m_previous;
    hint->m_previous = block;
    if (block->m_previous)
        block->m_previous->m_next = block;
    dropChecksum(block);
    return block->m_memory;
}

inline char *allocateFromEnd(SMemoryBlock *block, int size)
{
    if (!block) {
        navTrace(xacTraceChannel, memblkNULLText, -1, 506);
        return 0;
    }
    if (block->m_memory) {
        XAC_TRACE(memblkNotFreeMemText, -1, 515, block);
        dumpMemoryBlock(allocatingText, block);
        releaseBlock(block);
    }
    int total;
    getFreeMemory(&total);
    if (total >= roundMemorySize(size)) {
        compactMemory();
        SMemoryBlock *previous;
        for (SMemoryBlock *current = &navDatabase->m_memory.m_tail; current; current = previous) {
            previous = current->m_previous;
            if (previous) {
                char *end = previous->m_memory + roundMemorySize(previous->m_size);
                if (end + roundMemorySize(size) <= current->m_memory) {
                    char *memory = insertBlockBefore(block, size, current);
                    navTrace(*(const CNavTraceChannel *)0, allocByteAtAdrText, size, memory);
                    return memory;
                }
            }
        }
    }
    navTrace(navInfo, allocateMemoryHighFailedSizeText, size);
    dumpMemoryBlock(blockToAllocateHighFailedText, block);
    return 0;
}

char *allocateHighMemory(SMemoryBlock *block, int size)
{
    if (isMemorySplit)
        return allocateFromEnd(block, size);
    return allocateMemory(block, size, size);
}
