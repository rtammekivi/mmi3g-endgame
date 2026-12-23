/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin */
#include "navDatabase.h"
#include "dbmRouteTable.h"

struct SCorridorWay {
    int m_values[222];
};

enum {
    STOP_START = 2,
    STOP_LOADING = 8,
    STOP_LONG_CORRIDOR = 0x1000,
    CORRIDOR_LAYER = 3,
    CORRIDOR_COMPLETE = 0x2a8,
    CORRIDOR_ROUTE_LOADED = 0x4000,
    MAX_DISTANCE = 20,
    UNEXPECTED_LINE = 3848
};

int findStreet(int chunk, int part) __asm__("FUN_08ea36f0");
void xacGetGroupBlock(int chunk, int layer, short *first, short *count) __asm__("FUN_08ea4090");
void xacGetGroupRange(unsigned int block, short *chunk, short *layer) __asm__("FUN_08ea4174");
int firstNeighbour(int chunk, int *cursor) __asm__("FUN_08278188");
int nextNeighbour(int *cursor) __asm__("FUN_08278138");
void copyWay(SCorridorWay *way, const SCorridorWay *source) __asm__("FUN_08eccc34");
int getWayPosition(SCorridorWay *way) __asm__("FUN_08eccd7c");
unsigned int navPathNextLink(SCorridorWay *way) __asm__("FUN_08ecd2a8");
void stopLoadingCorridor(int level) __asm__("FUN_08ea628c");
int isCorridorStopped(int bit) __asm__("FUN_08ea63cc");
int loadChunkAsCorridor(int chunk) __asm__("FUN_08ea658c");
int loadAdditionalChunk(int chunk) __asm__("FUN_08ea672c");
int loadCorridorChunks(SRouteTable *route) __asm__("FUN_08ea7924");

extern int corridorLevel __asm__("d_09d22598");
extern SRouteTable *corridorRoute __asm__("d_09d225ac");
extern short isCorridorSplit __asm__("d_09a5beb6");
extern const SCorridorWay *corridorRoot __asm__("d_09a5bdac");
extern const CNavTraceChannel navError __asm__("d_09a5be58");

extern const char dbmLoadCorridorBottlenecksNoText[] __asm__("s_0988264c");
extern const char loadBottleneckFEsPosText[] __asm__("s_09882674");
extern const char dbmLoadCorridorBottlenecksMinimalText[] __asm__("s_09882694");
extern const char dbmLoadCorridorBottlenecksStoppedText[] __asm__("s_098826cc");
extern const char dbmLoadCorridorBottlenecksStoppedText2[] __asm__("s_098826f4");
extern const char debugStoppingLoadKorridorText[] __asm__("s_09882514");
extern const char debugStoppingFailedText[] __asm__("s_09882534");
extern const char loadCollectedCorridorBlocksFeText[] __asm__("s_0988254c");
extern const char debugStoppingLoadKorridorFeText[] __asm__("s_098825a4");
extern const char debugStoppingFailedFeNumText[] __asm__("s_098825fc");
extern const char notExpectedText[] __asm__("s_0988272c");
extern const char loadingOfAdditionalFEsStoppedText[] __asm__("s_09881858");
extern const char loadAdditionalFEsText[] __asm__("s_09882798");

inline int loadBottlenecks(const SCorridorWay *root)
{
    SCorridorWay way;
    short chunk = -1;
    short lastChunk = -1;
    short layer = -1;
    if (!root) {
        navTrace(navError, dbmLoadCorridorBottlenecksNoText);
        return -1;
    }
    copyWay(&way, root);
    navTrace(navInfo, loadBottleneckFEsPosText, getWayPosition(&way));
    if (NAV_BIT(navDatabase->m_flags, 7)) {
        navTrace(navInfo, dbmLoadCorridorBottlenecksMinimalText);
        return 0;
    }
    unsigned int link;
    do {
        link = navPathNextLink(&way);
        if (link)
            xacGetGroupRange(link >> 16, &chunk, &layer);
        if (layer == 1) {
            if (chunk != lastChunk) {
                lastChunk = chunk;
                int error = loadChunkAsCorridor(chunk);
                if (error) {
                    navTrace(navInfo, dbmLoadCorridorBottlenecksStoppedText);
                    return error;
                }
            }
            if (isCorridorStopped(STOP_LOADING)) {
                navTrace(navInfo, dbmLoadCorridorBottlenecksStoppedText2);
                return 1;
            }
        }
    } while (link);
    return 0;
}

inline bool hasUpperBlock(int chunk)
{
    unsigned short count;
    short first;
    xacGetGroupBlock(chunk, 1, (short *)&count, &first);
    while (count) {
        if (getRouteBlockLayer(corridorRoute, (unsigned short)first) <= 6)
            return 1;
        first++;
        count--;
    }
    return 0;
}

int loadCorridorChunks(SRouteTable *route)
{
    int error;
    short chunk;
    short layer;
    for (int index = 0;; index++) {
        error = getRouteChunk(route, index, &chunk, &layer);
        if (error < 0)
            break;
        if (layer == 1)
            continue;
        if (!findStreet(chunk, 1)) {
            if (isCorridorStopped(STOP_START))
                return 0;
            error = loadChunkAsCorridor(chunk);
            if (error) {
                if (isCorridorStopped(STOP_LONG_CORRIDOR))
                    return 0;
                return error;
            }
            corridorLevel = CORRIDOR_LAYER;
            if (isCorridorStopped(STOP_LOADING))
                return 0;
            if (isCorridorSplit) {
                navTrace(navInfo, debugStoppingLoadKorridorText);
                stopLoadingCorridor(4);
                if (isCorridorStopped(STOP_LOADING))
                    return 0;
                navTrace(navInfo, debugStoppingFailedText);
            }
        } else {
            if (corridorLevel != CORRIDOR_LAYER) {
                navTrace(navInfo, loadCollectedCorridorBlocksFeText, chunk);
                corridorLevel = CORRIDOR_LAYER;
            }
            if (isCorridorStopped(STOP_LOADING))
                return 0;
            if (isCorridorSplit) {
                navTrace(navInfo, debugStoppingLoadKorridorFeText, chunk);
                stopLoadingCorridor(4);
                if (isCorridorStopped(STOP_LOADING))
                    return 0;
                navTrace(navInfo, debugStoppingFailedFeNumText, chunk);
            }
        }
    }
    error = (short)loadBottlenecks(corridorRoot);
    if (error)
        return 0;
    if (NAV_BIT(navDatabase->m_flags, 8))
        return 0;
    navDatabase->m_flags |= CORRIDOR_ROUTE_LOADED;
    for (chunk = 0; chunk < getDatabaseChunkCount(); chunk++) {
        if (!findStreet(chunk, 1) && hasUpperBlock(chunk)) {
            navTrace(xacTraceChannel, notExpectedText, -1, UNEXPECTED_LINE);
            error = loadChunkAsCorridor(chunk);
            if (error) {
                navTrace(navInfo, loadingOfAdditionalFEsStoppedText);
                return 0;
            }
        }
    }
    navTrace(navInfo, loadAdditionalFEsText);
    navDatabase->m_flags |= CORRIDOR_COMPLETE;
    for (short distance = 0; distance < MAX_DISTANCE; distance++) {
        for (chunk = 0; chunk < getDatabaseChunkCount(); chunk++) {
            if (getRouteNumber(corridorRoute, chunk) == distance + 2) {
                int cursor;
                for (int next = firstNeighbour(chunk, &cursor); next != -1; next = nextNeighbour(&cursor)) {
                    error = loadAdditionalChunk(next);
                    if (error)
                        return 0;
                }
            }
        }
    }
    for (chunk = 0; chunk < getDatabaseChunkCount(); chunk++) {
        error = loadAdditionalChunk(chunk);
        if (error)
            return 0;
    }
    return 0;
}
