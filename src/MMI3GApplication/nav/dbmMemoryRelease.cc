/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin */
#include "navDatabase.h"

extern const CNavTraceChannel xacTraceChannel __asm__("d_09a5b6a4");

int getFreeMemory(int *total) __asm__("FUN_08ebe7b4");
void collectGarbage(int size) __asm__("FUN_08eb4a08");
void waitForMemory() __asm__("FUN_08eb4a34");
int hasFreeMemory(int size, int *total, int isTraced) __asm__("FUN_08eb4ae8");
int removeUnusedChunks(const SDestinationList *list, short count) __asm__("FUN_08eb3d94");
int unloadChunk(int chunk, int layer, int parts) __asm__("FUN_08ec4430");
int checkFreeMemory(int size, int *total, int isTraced, int isFast) __asm__("FUN_08eb4a54");
void freeScoutMemory(int size) __asm__("FUN_08eb454c");

extern SDestinationList scoutDestinations __asm__("d_09d22d6c");
extern short usedDestinations __asm__("d_09a5be0c");

extern const char acdbmCreateFreeMemoryBlockText[] __asm__("s_0988d638");
extern const char unloadZenFromZielFesText[] __asm__("s_0988d3e0");

int checkFreeMemory(int size, int *total, int isKnown, int isCollecting)
{
    if (!isKnown)
        getFreeMemory(total);
    if (!total) {
        navTrace(xacTraceChannel, acdbmCreateFreeMemoryBlockText, -1, 0x18b);
        return 0;
    }
    if (*total >= size) {
        if (isCollecting) {
            if (*total < size * 8)
                collectGarbage(size);
            else
                collectGarbage(0);
        } else {
            waitForMemory();
        }
        if (getFreeMemory(total) >= size)
            return 1;
    }
    return 0;
}

void freeScoutMemory(int size)
{
    int total = 0;
    if (hasFreeMemory(size, &total, 0))
        return;
    removeUnusedChunks(&scoutDestinations, scoutDestinations.m_count);
    if (hasFreeMemory(size, &total, 0))
        return;
    const SDestinationList *list = &scoutDestinations;
    for (short i = 0; i < list->m_count; i++) {
        SListIndex j;
        for (j.m_value = 0; j.m_value < list->m_lists[i].m_count; j.m_value++) {
            int chunk = list->m_lists[i].m_chunks[j.m_value];
            navTrace(navInfo, unloadZenFromZielFesText, chunk);
            unloadChunk(chunk, 1, 0x1380);
        }
    }
    if (hasFreeMemory(size, &total, 0))
        return;
    removeUnusedChunks(&scoutDestinations, usedDestinations);
    hasFreeMemory(size, &total, 0);
}
