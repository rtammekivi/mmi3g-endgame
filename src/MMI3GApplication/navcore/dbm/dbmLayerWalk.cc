/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -fno-defer-pop */
/* asmtree-syms: memset=0x0804b7cc */
#include "dbmCorridor.h"
#include "dbmLayers.h"
#include "dbmTrace.h"

enum { REMOVABLE = 5, PARTS_TO_REMOVE = 5080 };
enum { NOT_REACHED = 127, NOT_VISITED = -1, MAX_DISTANCE = 126, NO_FE = -1 };

extern const char s_protected[] __asm__("s_0989d2e8");
extern const char s_fullScout[] __asm__("s_0989d33c");
extern const char s_noMemory[] __asm__("s_0989d354");
extern const char s_layerWalk[] __asm__("s_0989d374");

extern "C" void *memset(void *to, int value, unsigned size);

int feUsage(int fe) __asm__("FUN_08ea49f8");
int isFePresent(int fe, int layer) __asm__("FUN_08235bd4");
int isDbmLocked(int fe, int layer) __asm__("FUN_08ea3760");
char *allocateBlock(SMemoryBlock *block, int size) __asm__("FUN_08ec43cc");
void collectGarbage(const char *reason, int size) __asm__("FUN_08ec4408");
void clearBlockCrc(SMemoryBlock *block) __asm__("FUN_08eae588");
void lockBlock(SMemoryBlock *block) __asm__("FUN_08eae854");
int areNeighbours(int fe, int otherFe) __asm__("FUN_08278248");
int unloadFe(int fe, int layer) __asm__("FUN_08ea5abc");

int removeUnusedFes()
{
    int removed = 0;
    for (short fe = 0; fe < s_dbmHeader->m_feCount; fe++) {
        if (feUsage(fe) != REMOVABLE)
            continue;
        if (containsArea(&s_navState.m_startFes, fe))
            continue;
        if (containsArea(&s_dbmData->m_targetFes, fe))
            continue;
        if (areNeighbours(fe, navState()->m_startFe) > 0) {
            dbmTrace(&traceDbm, s_protected, fe);
            unloadFe(fe, 2);
        } else {
            unloadParts(fe, 1, PARTS_TO_REMOVE);
            removed++;
        }
    }
    return removed;
}

int prepareWalkBlock(SMemoryBlock *block, const char *name, int size)
{
    char *data = allocateBlock(block, size);
    if (!data) {
        if (isScoutFe(s_startFe) > 0) {
            dbmTrace(&traceDbm, s_fullScout, name);
            return WALK_IS_SCOUT;
        }
        collectGarbage(name, size);
        data = allocateBlock(block, size);
        if (!data) {
            dbmTrace(&traceDbm, s_noMemory, name, size);
            return WALK_NO_MEMORY;
        }
    }
    memset(data, 0, size);
    clearBlockCrc(block);
    lockBlock(block);
    return 0;
}

int countFeSteps(int fe, int targetFe)
{
    short longest = 0;
    int count = s_dbmHeader->m_feCount;
    SMemoryBlock *block = &s_dbmData->m_walkBlock;
    int error = prepareWalkBlock(block, s_layerWalk, count);
    switch (error) {
    case WALK_IS_SCOUT:
        return 0;
    case WALK_NO_MEMORY:
        return NOT_REACHED;
    }
    char step;
    short i = 0;
    char *distances = block->m_data;
    for (; i < count; i++) {
        if (isDbmLocked(i, 1) && isFePresent(i, 1)) {
            if (longest < MAX_DISTANCE)
                longest++;
            distances[i] = NOT_VISITED;
        } else {
            distances[i] = NOT_REACHED;
        }
    }
    if (distances[fe] == NOT_VISITED)
        distances[fe] = 0;
    for (step = 1; step <= longest; step++) {
        for (i = 0; i < count; i++) {
            if (step != distances[i] + 1)
                continue;
            SNeighbourIterator iterator;
            for (int next = firstNeighbour(i, &iterator); next != NO_FE; next = nextNeighbour(&iterator)) {
                if (targetFe == next) {
                    discardBlock(block);
                    return step;
                }
                if (distances[next] == NOT_VISITED)
                    distances[next] = step;
            }
        }
    }
    discardBlock(block);
    return NOT_REACHED;
}
