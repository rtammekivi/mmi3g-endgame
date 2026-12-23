/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin */
/* asmtree-syms: __movstrSI12_i4=0x0804d180 */
#include "navDatabase.h"
#include "navLists.h"

enum { STREET_PARTS = 72, START_PARTS = 88, ALL_PARTS = 0x13d8, FIRST_LAYER = 1 };

struct SStartState {
    int m_0[14];
    short m_chunk;
    SChunkList m_chunks;
    int m_id;
    SDatabasePosition m_position;
    int m_time;
};

int loadLayers(int chunk, int part, int required, int optional) __asm__("FUN_08eb6678");
void findStartChunk(int isForced, int isTraced) __asm__("FUN_08eabf58");
int prepareStartChunks(const SChunkList *list, int isTraced) __asm__("FUN_08eac1cc");

int xacIsInChunk(int longitude, int latitude, int column, int row, int chunk) __asm__("FUN_08280040");
int isStandardNavInserted() __asm__("FUN_08eb16e0");
int findPoi(int chunk) __asm__("FUN_08ea397c");
int findStart(int *id, SDatabasePosition *position, const char *text, int timeout, int isTraced) __asm__("FUN_08eabb14");
int findChunksOfPosition(SDatabasePosition position, SChunkList *list, int isForced) __asm__("FUN_08eac8fc");
void startChunkChanged(int chunk) __asm__("FUN_08ec1ff0");
int navTime() __asm__("FUN_08e882c4");
void clearPoint(SDatabasePosition *position) __asm__("FUN_0827c2cc");
int categoryOfId(int id) __asm__("FUN_08ea44f4");
void initChunkList(SChunkList *list, int chunk) __asm__("FUN_08ea9080");
int hasSameChunks(const SChunkList *first, const SChunkList *second) __asm__("FUN_08ea9208");
int getChunkOfPosition(SDatabasePosition position, int *error) __asm__("FUN_08eac680");

extern const CNavTraceChannel navWarning __asm__("d_09a5be48");
extern SStartState startState __asm__("d_09d22b60");

extern const char acdbmPrepareStartFeText[] __asm__("s_09886644");
extern const char prepareStartFeKeineStartText[] __asm__("s_09886660");
extern const char loadingFeInSurroundingFailedText[] __asm__("s_09886684");
extern const char calcStartFeListBisherText[] __asm__("s_0988650c");
extern const char calcStartFeNumText[] __asm__("s_0988652c");
extern const char standortTwidFeNumText[] __asm__("s_09886540");
extern const char getFeNummerOfBlocknummerText[] __asm__("s_09886564");
extern const char standortKoordFeListText[] __asm__("s_098865f0");
extern const char standortNotAvailableFeNumText[] __asm__("s_0988661c");
extern const char acdbmGetFeNummerOfText[] __asm__("s_098867dc");
extern const char feRasterTabFeText[] __asm__("s_0988681c");

int prepareStartChunks(const SChunkList *list, int isTraced)
{
    int result = 0;
    const CNavTraceChannel *channel = &navInfo;
    if (!isTraced)
        channel = 0;
    int start;
    navTrace(*channel, acdbmPrepareStartFeText);
    if (list) {
        copyChunkList(&navDatabase->m_visited, list);
        start = -1;
    } else {
        copyChunkList(&navDatabase->m_visited, &startState.m_chunks);
        findStartChunk(1, isTraced);
        start = startState.m_chunk;
        if (start < 0) {
            navTrace(*channel, prepareStartFeKeineStartText);
            result = -1;
        } else {
            result = loadLayers(start, FIRST_LAYER, START_PARTS, ALL_PARTS);
        }
        list = &startState.m_chunks;
    }
    SListIndex i = { 0 };
    for (; i.m_value < list->m_count; i.m_value++) {
        int chunk = list->m_chunks[i.m_value];
        if (chunk != start) {
            int required = START_PARTS;
            if (getChunkCount(list) > 1)
                required = STREET_PARTS;
            int error = loadLayers(chunk, FIRST_LAYER, required, ALL_PARTS);
            if (error)
                XAC_TRACE(loadingFeInSurroundingFailedText, error, 533, chunk);
        }
    }
    initChunkList(&navDatabase->m_visited);
    return result;
}

void findStartChunk(int isForced, int isTraced)
{
    SDatabasePosition position;
    char text[40];
    SChunkList list;
    int id;
    int *start;
    int isRequired = isForced > 0;
    int time;
    const CNavTraceChannel *channel = &navInfo;
    if (!isTraced)
        channel = 0;
    navTrace(*channel, calcStartFeListBisherText, getChunkListText(&startState.m_chunks, text, sizeof(text)));
    start = &id;
    int flags = (short)findStart(start, &position, calcStartFeNumText, 1000, isTraced);
    time = navTime();
    int chunk;
    const CNavTraceChannel *output;
    if (!NAV_BIT(flags, 0))
        id = 0;
    int isUnknown = !NAV_BIT(flags, 1);
    if (isUnknown)
        clearPoint(&position);
    if (NAV_BIT(flags, 0) && (!NAV_BIT(flags, 2) || isUnknown)) {
        chunk = categoryOfId((unsigned int)id >> 16);
        output = isTraced == 1 || startState.m_chunk != chunk ? &navInfo : 0;
        navTrace(*output, standortTwidFeNumText, id, chunk);
        if (chunk >= 0)
            goto found;
        navTrace(xacTraceChannel, getFeNummerOfBlocknummerText, -1, 291);
    }
    if (NAV_BIT(flags, 1)) {
        initChunkList(&list);
        chunk = findChunksOfPosition(position, &list, isRequired);
        output = isTraced == 1 || !hasSameChunks(&list, &startState.m_chunks) ? &navInfo : 0;
        navTrace(*output, standortKoordFeListText,
            position.m_longitude, position.m_latitude, getChunkListText(&list, text, sizeof(text)));
        navCoreLock();
        startState.m_chunk = chunk;
        startState.m_id = id;
        startState.m_position = position;
        startState.m_time = time;
        copyChunkList(&startState.m_chunks, &list);
        navCoreUnlock();
        startChunkChanged(chunk);
        return;
    }
    chunk = -1;
    output = isTraced == 1 || startState.m_chunk != -1 ? &navInfo : 0;
    navTrace(*output, standortNotAvailableFeNumText, -1);
found:
    navCoreLock();
    startState.m_chunk = chunk;
    startState.m_id = id;
    startState.m_position = position;
    startState.m_time = time;
    if (chunk < 0)
        initChunkList(&startState.m_chunks);
    else
        initChunkList(&startState.m_chunks, chunk);
    navCoreUnlock();
    startChunkChanged(chunk);
}

int getChunkOfPosition(SDatabasePosition position, int *error)
{
    int status = 0;
    short index;
    short chunk;
    short row;
    short column;
    short chunks[9];
    if (!isXacLoaded) {
        navTrace(navWarning, acdbmGetFeNummerOfText);
        if (error)
            *error = -1;
        return -1;
    }
    index = 0;
    for (row = -1; row <= 1; row++) {
        for (column = -1; column <= 1; column++) {
            chunks[index] = -1;
            index++;
        }
    }
    for (chunk = 0; chunk < xacHeader->m_chunkCount; chunk++) {
        if (findPoi(chunk)) {
            index = 0;
            for (row = -1; row <= 1; row++) {
                for (column = -1; column <= 1; column++) {
                    if (chunks[index] == -1) {
                        int isInside = xacIsInChunk(position.m_longitude, position.m_latitude, row, column, chunk);
                        navTrace(*(const CNavTraceChannel *)0, feRasterTabFeText, position.m_longitude, position.m_latitude, column, row, chunk, isInside);
                        if (isInside == 1)
                            chunks[index] = chunk;
                    }
                    index++;
                }
            }
        }
    }
    chunk = chunks[4];
    if (chunk == -1) {
        for (index = 0; index <= 8; index++) {
            if (chunks[index] != -1) {
                chunk = chunks[index];
                break;
            }
        }
        if (chunk == -1)
            status = isStandardNavInserted() == 1 ? -1 : -101;
    }
    if (error)
        *error = status;
    return chunk;
}
