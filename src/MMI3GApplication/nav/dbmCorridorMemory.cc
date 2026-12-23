/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin */
#include "navDatabase.h"
#include "dbmRouteTable.h"

struct SCorridorSizes {
    int m_records[15];
    int m_recordRest;
    int m_64;
    int m_68;
    int m_tables;
    int m_header;
    int m_kept;
    int m_full;
    int m_minimal;
    int m_normal;
    int m_complete;
    int m_center;
    int m_centerNames;
    int m_fullNames;
    int m_neighbours;
    int m_rest;
    int m_free;
};

enum {
    MAX_DISTANCE = 0x7cff,
    MAX_LEVEL_DISTANCE = 0x7cfd,
    NO_ROUTE_LINE = 4879,
    NO_ROUTE_LINE_2 = 4749,
    INTERNAL_ERROR_LINE = 4797,
    CUTOFF_LINE = 4848,
    LOWER_PARTS = 0x7000000
};

enum ECorridorSize {
    CORRIDOR_MINIMAL,
    CORRIDOR_WITH_MINIMUM,
    CORRIDOR_WITH_NEIGHBOURS = 4,
    CORRIDOR_NORMAL,
    CORRIDOR_WITH_CENTERS,
    CORRIDOR_COMPLETE,
    CORRIDOR_FULL,
    CORRIDOR_ALL_DATA
};

int xacGetCorridorKind(int group) __asm__("FUN_08ea49f8");
SCorridorSizes *getCorridorSizes() __asm__("FUN_08ea5f30");
void setCutoffLevel(short level) __asm__("FUN_08ea5a4c");
int freeCorridorNames() __asm__("FUN_08ea557c");
int freeUnusedChunks(int isSingle) __asm__("FUN_08ea5658");
int freeForCorridor(int level, int distance) __asm__("FUN_08ea5e64");
int freeOffRoute(int level) __asm__("FUN_08ea6bf8");
int removeLowerVectors() __asm__("FUN_08eaf908");
int removeGroups(unsigned int parts) __asm__("FUN_08eb5a9c");
void waitForMemory() __asm__("FUN_08eb4a34");
void printMemoryStatus(const char *text) __asm__("FUN_08eb7dbc");
void prepareCorridorLoading() __asm__("FUN_08ea73f8");

extern SRouteTable *corridorRoute __asm__("d_09d225ac");
extern short corridorSize __asm__("d_09d225b0");

extern const char noRouteInfoText[] __asm__("s_098820b0");
extern const char dBMCutoffLevel2InternalText[] __asm__("s_098821a8");
extern const char dBMCutoffLevel2CorridorText[] __asm__("s_09882120");
extern const char availableMemoryByteText[] __asm__("s_09882094");
extern const char usedForMinKorrByteText[] __asm__("s_0988222c");
extern const char usedForNeighbourFesByteText[] __asm__("s_0988224c");
extern const char usedForNormKorrByteText[] __asm__("s_09882270");
extern const char usedForZENKorriByteText[] __asm__("s_09882290");
extern const char usedForCompKorrByteText[] __asm__("s_098822b0");
extern const char usedForFullKorrByteText[] __asm__("s_098822d0");
extern const char usedForAllDataByteText[] __asm__("s_098822f0");
extern const char resultText[] __asm__("s_09882310");
extern const char afterPrepareLoadingOfCorridorText[] __asm__("s_0988231c");

inline int xacGetMinimumSize(int chunk)
{
    return xacChunks[chunk].m_sizes[0].m_minimum;
}

inline short getLastLevel(SRouteTable *route)
{
    if (!route) {
        navTrace(xacTraceChannel, noRouteInfoText, -1, NO_ROUTE_LINE);
        return -1;
    }
    short chunk;
    short layer;
    int index = 0;
    int lastChunk = -1;
    int level = 1;
    for (; getRouteChunk(route, index, &chunk, &layer) >= 0; index++) {
        if (chunk != lastChunk) {
            lastChunk = chunk;
            int distance = getRouteNumber(route, chunk);
            if (level < distance) {
                if (distance > MAX_DISTANCE)
                    break;
                lastChunk = chunk;
                level = distance;
            }
        }
    }
    return level - 1;
}

inline void setLastLevel()
{
    short level = getLastLevel(corridorRoute);
    if (level <= 0 || level > MAX_LEVEL_DISTANCE)
        setCutoffLevel(-1);
    else
        setCutoffLevel(level);
}

inline void findCutoffLevel(int size)
{
    SRouteTable *route = corridorRoute;
    int index;
    int minimum = 0;
    int rest = 0;
    unsigned int largest = 0;
    if (!route) {
        navTrace(xacTraceChannel, noRouteInfoText, -1, NO_ROUTE_LINE_2);
        setCutoffLevel(-1);
        return;
    }
    short chunk;
    short layer;
    index = 0;
    int lastChunk = -1;
    int level = 1;
    int distance;
    for (; getRouteChunk(route, index, &chunk, &layer) >= 0; index++) {
        if (chunk != lastChunk) {
            lastChunk = chunk;
            distance = getRouteNumber(route, chunk);
            if (level < distance) {
                if (distance > MAX_DISTANCE)
                    break;
                SXacChunk *entry = &xacChunks[chunk];
                minimum += entry->m_sizes[0].m_minimum;
                rest += entry->m_partRanges[0].m_size;
                switch (xacGetCorridorKind(chunk)) {
                case 6:
                case 7:
                case 8:
                    if ((unsigned int)entry->m_sizes[0].m_minimum > largest)
                        largest = entry->m_sizes[0].m_minimum;
                    break;
                case 0:
                case 5:
                    navTrace(xacTraceChannel, dBMCutoffLevel2InternalText, -1, INTERNAL_ERROR_LINE);
                    break;
                case 1:
                case 2:
                case 3:
                case 4:
                    break;
                }
                lastChunk = chunk;
                level = distance;
            }
        }
    }
    size -= rest;
    size = size * 5 - minimum - largest * 4;
    size /= 4;
    index = 0;
    lastChunk = -1;
    level = 1;
    for (; getRouteChunk(route, index, &chunk, &layer) >= 0; index++) {
        if (chunk != lastChunk) {
            lastChunk = chunk;
            distance = getRouteNumber(route, chunk);
            if (level < distance) {
                SXacChunk *entry = &xacChunks[chunk];
                size -= entry->m_sizes[0].m_minimum;
                if (size <= 0)
                    break;
                if (distance > MAX_DISTANCE) {
                    navTrace(xacTraceChannel, dBMCutoffLevel2CorridorText, -1, CUTOFF_LINE);
                    break;
                }
                lastChunk = chunk;
                level = distance;
            }
        }
    }
    setCutoffLevel(level - 1);
}

void prepareCorridorLoading()
{
    SCorridorSizes *sizes = getCorridorSizes();
    int available = sizes->m_free;
    for (int i = 0; i < 15; i++)
        available += sizes->m_records[i];
    navTrace(navInfo, availableMemoryByteText, available);
    int result = CORRIDOR_MINIMAL;
    int used = sizes->m_tables + sizes->m_header + sizes->m_kept;
    setLastLevel();
    if (available < used + sizes->m_minimal)
        findCutoffLevel(available - used);
    used += sizes->m_minimal;
    navTrace(navInfo, usedForMinKorrByteText, used);
    if (used <= available)
        result = CORRIDOR_WITH_MINIMUM;
    used += sizes->m_neighbours;
    navTrace(navInfo, usedForNeighbourFesByteText, used);
    if (used <= available)
        result = CORRIDOR_WITH_NEIGHBOURS;
    used += sizes->m_normal;
    navTrace(navInfo, usedForNormKorrByteText, used);
    if (used <= available)
        result = CORRIDOR_NORMAL;
    used += sizes->m_center;
    used += sizes->m_centerNames;
    navTrace(navInfo, usedForZENKorriByteText, used);
    if (used <= available)
        result = CORRIDOR_WITH_CENTERS;
    used += sizes->m_complete;
    navTrace(navInfo, usedForCompKorrByteText, used);
    if (used <= available)
        result = CORRIDOR_COMPLETE;
    used += sizes->m_full;
    used += sizes->m_fullNames;
    navTrace(navInfo, usedForFullKorrByteText, used);
    if (used <= available)
        result = CORRIDOR_FULL;
    used += sizes->m_rest;
    used += sizes->m_64;
    used += sizes->m_68;
    used += sizes->m_recordRest;
    navTrace(navInfo, usedForAllDataByteText, used);
    if (used <= available)
        result = CORRIDOR_ALL_DATA;
    navTrace(navInfo, resultText, result);
    corridorSize = result;
    if (result <= CORRIDOR_FULL) {
        navDatabase->m_flags |= 1;
        freeOffRoute(0);
        removeLowerVectors();
        navDatabase->m_flags |= 2;
        removeGroups(LOWER_PARTS);
    }
    if (result <= CORRIDOR_COMPLETE) {
        navDatabase->m_flags |= 0x18;
        freeCorridorNames();
    }
    if (result <= CORRIDOR_WITH_CENTERS) {
        navDatabase->m_flags |= 0x60;
        freeForCorridor(4, 2);
    }
    if (result <= CORRIDOR_NORMAL)
        navDatabase->m_flags |= 0x200;
    if (result <= CORRIDOR_WITH_NEIGHBOURS) {
        navDatabase->m_flags |= 0x600;
        freeUnusedChunks(1);
    }
    if (result <= CORRIDOR_MINIMAL) {
        navDatabase->m_flags |= 0x180;
        freeForCorridor(2, 2);
    }
    waitForMemory();
    printMemoryStatus(afterPrepareLoadingOfCorridorText);
}
