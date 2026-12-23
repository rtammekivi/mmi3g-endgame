/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin */
/* asmtree-syms: strcpy=0x08048cd0 strcat=0x0804a8ec strncmp=0x0804b0cc memcpy=0x08049910 */
#include "navDatabase.h"

enum { TASK_RUNNING = 2, TASK_GENERAL_SCOUT = 4, MAX_STEPS = 126, CENTER_PARTS = 136, CORRIDOR_PARTS = 66, CORRIDOR_CHUNK = 5, ALL_PARTS = 0x13d8, KEEP_LAYERS = 0x1380, GRID_PART = 128, HEADER_ID_SIZE = 16 };

struct STargetList;

int xacAreNeighbours(int chunk, int other) __asm__("FUN_08278248");
int firstNeighbour(int region, int *iterator) __asm__("FUN_08278188");
int nextNeighbour(int *iterator) __asm__("FUN_08278138");
int xacGetCorridorKind(int group) __asm__("FUN_08ea49f8");
int isChunkInDestinations(const SDestinationList *list, short chunk, int count) __asm__("FUN_08ea9904");
int isListEmpty(const SChunkList *list) __asm__("FUN_08ea91d0");
int reduceChunk(int chunk, int level) __asm__("FUN_08ea5abc");
int unloadChunk(int chunk, int layer, int parts) __asm__("FUN_08ec4430");
int isNeighbourLoaded(short chunk) __asm__("FUN_08ec33d4");
int hasFreeMemory(int size, int *total, int isCurrent) __asm__("FUN_08eb4ae8");
int getFreeMemory(int *total) __asm__("FUN_08ebe7b4");
void collectGarbage(int size) __asm__("FUN_08eb4a08");
void waitForMemory() __asm__("FUN_08eb4a34");
int getLoadError(int error) __asm__("FUN_08ebdc9c");
int lockGeneralScout() __asm__("FUN_08eac4b4");
int getScoutKind() __asm__("FUN_08eac484");
int loadScoutChunks(SDestinationList *list, int error, int kind) __asm__("FUN_08ec4e0c");
int prepareStartChunk() __asm__("FUN_08eac30c");
void updateStartChunk() __asm__("FUN_08ec144c");
void startFullScout() __asm__("FUN_08ec92f4");
int loadDestinationChunks() __asm__("FUN_08ec1388");
int loadUpperLayers(int layers) __asm__("FUN_08ec8c24");
const char *loadGlobalData(const char *text, const char *name, int offset, int size) __asm__("FUN_08ec00b8");
int waitForXac() __asm__("FUN_08ec6834");
int isStandardNavInserted() __asm__("FUN_08eb16e0");
void updateDatabase() __asm__("FUN_08eac390");
int prepareStartChunks() __asm__("FUN_08eac2f0");
void resetCheckedChunk() __asm__("FUN_08eb3180");
void endFullScout() __asm__("FUN_08eb319c");
int isScoutChunk(int chunk) __asm__("FUN_08eb4c78");
int checkChunk(int chunk) __asm__("FUN_08eb5bf4");
int getLoadedLayers(int parts, int chunk, int layer) __asm__("FUN_08ebd3ec");
int getCorridorParts(int chunk) __asm__("FUN_08ec3488");
int lockPartNumber() __asm__("FUN_08ead8e4");
void releasePartNumber() __asm__("FUN_08ead938");
int loadChunkPart(int chunk, int layer, int file, int parts, int offset, int size) __asm__("FUN_08ec4448");
void setDatabaseEvent(int event) __asm__("FUN_08ec0ad8");
int loadNeighbours() __asm__("FUN_08eb33c0");
int requestMemory(int size) __asm__("FUN_08eb31c8");
int checkFullScout(int error) __asm__("FUN_08eb334c");
int loadRasterHeader(int offset, int size, void *buffer) __asm__("FUN_08eb36b4");
int getLayerMemory(int layer) __asm__("FUN_08eb37e8");
const char *getChunkData(int chunk, unsigned int kind) __asm__("FUN_08eb3d0c");
const char *getChunkCenter(int chunk) __asm__("FUN_08eb3bfc");
const char *getChunkMmiCenter(int chunk) __asm__("FUN_08eb3c10");
const char *getChunkCity(int chunk) __asm__("FUN_08eb3c24");
const char *getChunkNumbers(int chunk) __asm__("FUN_08eb3c38");
const char *getChunkCategories(int chunk) __asm__("FUN_08eb3c48");
const char *getChunkCityPoi(int chunk) __asm__("FUN_08eb3c5c");
const char *getChunkRoadPoi(int chunk) __asm__("FUN_08eb3c70");
int removeUnusedChunks(const SDestinationList *list, short count) __asm__("FUN_08eb3d94");
void initDestinationList(SDestinationList *list, const STargetList *targets) __asm__("FUN_08ea987c");
void printDestinationList(const SDestinationList *list, char *text, int size, const char *caller) __asm__("FUN_08ea997c");
int getCurrentTarget() __asm__("FUN_08ed5fd8");
void getTargetChunks(int target, SChunkList *chunks) __asm__("FUN_08ecbbf0");
void initChunkList(SChunkList *list, int chunk) __asm__("FUN_08ea9080");
void addChunk(SChunkList *list, short chunk) __asm__("FUN_08ea9118");
int getGroupCount() __asm__("FUN_08ec1b6c");
int xacGetBlockCount(int chunk) __asm__("FUN_08ea4918");
int xacGetGroupNumber(int index) __asm__("FUN_0827d9d0");
const char *getChunkName(int chunk) __asm__("FUN_08eb5ba4");
int isGroupSkipped(int group, const SChunkList *starts, const SChunkList *targets) __asm__("FUN_08ec9248");
int unloadCorridor() __asm__("FUN_08eb5868");
int removeExternalPoi(SExternalPoi *poi) __asm__("FUN_08eb6f90");
void extendDestinations(SDestinationList *list, const STargetList *targets, int mode) __asm__("FUN_08ec9302");
int getMaximumSteps() __asm__("FUN_08ec8544");
int getSingleChunk(const SChunkList *list) __asm__("FUN_08ea9308");
int getChunkSteps(int chunk, int target, int limit) __asm__("FUN_08ec8824");
int countChunkSteps(int chunk, int target) __asm__("FUN_08ec86d8");
int freeChunkPages() __asm__("FUN_08eaf88c");
int loadBinaryScout(const SChunkList *start, const SChunkList *destination) __asm__("FUN_08eb3e6c");
int prepareGeneralScout(const STargetList *targets) __asm__("FUN_08eb41d8");
int loadGeneralScout(int error, int state) __asm__("FUN_08eb411c");
void unloadDestinations(int size) __asm__("FUN_08eb454c");
int createFreeMemory(int size, int *total, int isCurrent, int isForced) __asm__("FUN_08eb4a54");
int prepareFullScout() __asm__("FUN_08eb4b00");
extern "C" char *strcpy(char *target, const char *source);
extern "C" char *strcat(char *target, const char *source);
extern "C" int strncmp(const char *left, const char *right, unsigned int size);
extern "C" void *memcpy(void *target, const void *source, unsigned int size);

extern int isFullScoutEnabled __asm__("d_09a5be04");
extern short checkedChunk __asm__("d_09a5be08");
extern short checkedState __asm__("d_09a5be0a");
extern int savedState __asm__("d_09d22d68");
extern short isScoutStopped __asm__("d_09a5beb4");
extern short usedDestinations __asm__("d_09a5be0c");
extern SDestinationList scoutDestinations __asm__("d_09d22d6c");
extern const CNavTraceChannel navError __asm__("d_09a5be58");

extern const char requestMemoryFullSoModeText[] __asm__("s_0988c930");
extern const char requestMemoryInternalErrorWhileText[] __asm__("s_0988c958");
extern const char requestMemoryRemoveRemoteFEsText[] __asm__("s_0988c9f4");
extern const char requestMemoryReduceNeighbourFEsText[] __asm__("s_0988ca18");
extern const char noMemoryForPrepareFullText[] __asm__("s_0988ca40");
extern const char acdbmCheckForAbortOfText[] __asm__("s_0988cae8");
extern const char acdbmCheckForAbortOfText2[] __asm__("s_0988cb20");
extern const char acdbmCheckForAbortOfText3[] __asm__("s_0988cb64");
extern const char rasText[] __asm__("s_0988cd84");
extern const char globalGridText[] __asm__("s_0988cd8c");
extern const char dBRASTERINFOSText[] __asm__("s_0988cd98");
extern const char rasterHeaderInvalidFileFormatText[] __asm__("s_0988cdac");
extern const char acdbmRemoveFesUnlessDestinationText[] __asm__("s_0988cdd4");
extern const char acdbmRemoveFesUnlessDestinationText2[] __asm__("s_0988ce18");
extern const char acdbmLoadGeneralScoutFertigText[] __asm__("s_0988cf9c");
extern const char acdbmLoadGeneralScoutFailedText[] __asm__("s_0988cfbc");
extern const char acdbmLoadGeneralScoutFailedText2[] __asm__("s_0988d048");
extern const char prepareFullScoutPrepareStartText[] __asm__("s_0988d714");
extern const char prepareFullScoutStartFeText[] __asm__("s_0988d748");
extern const char prepareFullScoutKeineStartText[] __asm__("s_0988d77c");
extern const char prepareFullScoutKeineZielText[] __asm__("s_0988d7a8");
extern const char prepareFullScoutKannZielText[] __asm__("s_0988d7d8");
extern const char prepareFullScoutLoadLayerText[] __asm__("s_0988d810");
extern const char prepareFullScoutCanceledWithText[] __asm__("s_0988d844");
extern const char errorInPrepareFullScoutText[] __asm__("s_0988d870");
extern const char dbmFullSoLoadOneText[] __asm__("s_0988cca8");
extern const char dbmFullSoLoadOneText2[] __asm__("s_0988ccd4");
extern const char dbmFullSoLoadOneText3[] __asm__("s_0988cd20");
extern const char actuallyLoadingFeTeileText[] __asm__("s_0988cd5c");
extern const char acdbmPrepareFullStartFeText[] __asm__("s_0988cba8");
extern const char idleJobCanceledDueToText[] __asm__("s_0988cbc4");
extern const char idleJobCanceledDueToText2[] __asm__("s_0988cbf8");
extern const char idleJobAlreadyDoneForText[] __asm__("s_0988cc1c");
extern const char idleModePrepareFullSOText[] __asm__("s_0988cc44");
extern const char idleModeFakingFullSoText[] __asm__("s_0988cc74");
extern const char layer1WalkFromStartText[] __asm__("s_0988d0b8");
extern const char noLayer1WalkFromText[] __asm__("s_0988d0f8");
extern const char acdbmLoadGeneralScoutAufgerufenText[] __asm__("s_0988d150");
extern const char acdbmLoadGeneralScout1Text[] __asm__("s_0988d178");
extern const char acdbmLoadGeneralScoutNonText[] __asm__("s_0988d1bc");
extern const char acdbmLoadGeneralScoutUsingText[] __asm__("s_0988d204");
extern const char longDistanceCorridorFESText[] __asm__("s_0988d128");
extern const char reserveStrategieFakesUnusedFEText[] __asm__("s_0988d238");
extern const char reserveStrategieRemovesUnusedFEText[] __asm__("s_0988d260");
extern const char acdbmLoadGeneralScout2Text[] __asm__("s_0988d28c");
extern const char acdbmPrepareGeneralScoutText[] __asm__("s_0988d068");
extern const char acdbmPrepareGeneralScoutRemoveText[] __asm__("s_0988d084");
extern const char acdbmPrepareGeneralScoutAcdbmText[] __asm__("s_0988d2d0");
extern const char acdbmPrepareGeneralScoutCanceledText[] __asm__("s_0988d318");
extern const char errorInAcdbmPrepareGeneralText[] __asm__("s_0988d34c");
extern const char dbmBinaryFullScoutFlagText[] __asm__("s_0988d9a4");
extern const char feNumErrorNOFEText[] __asm__("s_0988d928");
extern const char feLayer1MissingText[] __asm__("s_0988d940");
extern const char feLayer1LoadedText[] __asm__("s_0988d9e0");
extern const char feLayer2RingMissingText[] __asm__("s_0988d960");
extern const char feLayer2RingLoadedText[] __asm__("s_0988da00");
extern const char l3GroupLayer3MissingText[] __asm__("s_0988d984");
extern const char l3GroupLayer3LoadedText[] __asm__("s_0988da24");
extern const char l3GroupLayer4NotText[] __asm__("s_0988da44");
extern const char l3GroupLayer4LoadedText[] __asm__("s_0988da68");
extern const char l3GroupLayer4MissingText[] __asm__("s_0988da88");
extern const char dbmDynamicFullScoutFlagText[] __asm__("s_0988d8f4");
extern const char dbmDynamicFullScoutFlagText2[] __asm__("s_0988daa8");

int requestMemory(int size)
{
    int total;
    int neighbours;
    short chunk;
    if (!isFullScoutEnabled) {
        navTrace(*(const CNavTraceChannel *)0, requestMemoryFullSoModeText);
        return -1;
    }
    if (navDatabase->m_96 != TASK_RUNNING) {
        navTrace(xacTraceChannel, requestMemoryInternalErrorWhileText, -1, 504);
        return -1;
    }
    if (!size)
        return 0;
    navTrace(navInfo, requestMemoryRemoveRemoteFEsText);
    for (chunk = 0; chunk < xacHeader->m_chunkCount; chunk++) {
        if (isNeighbourLoaded(chunk) <= 0)
            continue;
        if (navJob.m_chunk == chunk)
            continue;
        if (isChunkListed(&navDatabase->m_kept, chunk) || xacAreNeighbours(chunk, navJob.m_chunk))
            continue;
        unloadChunk(chunk, 1, ALL_PARTS);
    }
    if (hasFreeMemory(size, &total, 0))
        return 0;
    navTrace(navInfo, requestMemoryReduceNeighbourFEsText);
    for (int neighbour = firstNeighbour(navJob.m_chunk, &neighbours); neighbour != -1; neighbour = nextNeighbour(&neighbours)) {
        reduceChunk(neighbour, 2);
        unloadChunk(chunk, 1, GRID_PART);
    }
    if (hasFreeMemory(size, &total, 0))
        return 0;
    navTrace(xacTraceChannel, noMemoryForPrepareFullText, -1, 578);
    return 0;
}

int checkFullScout(int error)
{
    if (error) {
        navTrace(*(const CNavTraceChannel *)0, acdbmCheckForAbortOfText, error);
        return error;
    }
    error = getLoadError(0);
    if (error) {
        navTrace(*(const CNavTraceChannel *)0, acdbmCheckForAbortOfText2, error);
        return error;
    }
    if (navJob.m_status == 1) {
        navTrace(navInfo, acdbmCheckForAbortOfText3);
        return -1;
    }
    return 0;
}

int loadRasterHeader(int offset, int size, void *buffer)
{
    char name[24];
    if (!isXacLoaded)
        return -1;
    strcpy(name, xacHeader->m_name);
    strcat(name, rasText);
    const char *data = loadGlobalData(globalGridText, name, offset, size);
    if (!data)
        return -1;
    if (!offset && strncmp(data, dBRASTERINFOSText, HEADER_ID_SIZE)) {
        navTrace(navError, rasterHeaderInvalidFileFormatText, 1);
        return -1;
    }
    if (buffer)
        memcpy(buffer, data, size);
    return 0;
}

int getLayerMemory(int layer)
{
    if (!isXacLoaded && !waitForXac())
        return 0;
    if ((short)layer < 1 || (short)layer > 4)
        return 0;
    return xacHeader->m_layers[layer - 1].m_memory;
}

const char *getChunkData(int chunk, unsigned int kind)
{
    switch (kind) {
    case 0:
        return getChunkCenter(chunk);
    case 1:
        return getChunkMmiCenter(chunk);
    case 2:
        return getChunkCity(chunk);
    case 3:
        return getChunkCityPoi(chunk);
    case 4:
        return getChunkRoadPoi(chunk);
    case 5:
        return getChunkNumbers(chunk);
    case 6:
        return getChunkCategories(chunk);
    case 7:
        return 0;
    }
    return 0;
}

int removeUnusedChunks(const SDestinationList *list, short count)
{
    int removed = 0;
    if (!list) {
        navTrace(navInfo, acdbmRemoveFesUnlessDestinationText);
        return 0;
    }
    if (count <= 0 || list->m_count < count) {
        navTrace(navInfo, acdbmRemoveFesUnlessDestinationText2, count, list->m_count);
        return 0;
    }
    for (short chunk = 0; chunk < xacHeader->m_chunkCount; chunk++) {
        if (xacGetCorridorKind(chunk) == CORRIDOR_CHUNK && !isChunkInDestinations(list, chunk, count)
            && !isChunkListed(&navJob.m_chunks, chunk)) {
            unloadChunk(chunk, 1, ALL_PARTS);
            removed++;
        }
    }
    return removed;
}

int loadGeneralScout(int error, int state)
{
    int previous = lockGeneralScout();
    int result = loadScoutChunks(&scoutDestinations, previous, getScoutKind());
    if (error)
        error = result;
    if (!error) {
        navTrace(navInfo, acdbmLoadGeneralScoutFertigText);
    } else {
        error = getLoadError(error);
        if (navDatabase->m_96 == TASK_RUNNING) {
            if (error)
                navTrace(xacTraceChannel, acdbmLoadGeneralScoutFailedText, error, 558);
        } else {
            navTrace(navInfo, acdbmLoadGeneralScoutFailedText2);
        }
    }
    navDatabase->m_96 = state;
    return error;
}

inline int getUsedCount()
{
    return scoutDestinations.m_count;
}

inline int getListedCount(int index)
{
    return scoutDestinations.m_lists[index].m_count;
}

int prepareFullScout()
{
    char text[40];
    int error;
    do {
        error = prepareStartChunk();
        if (error) {
            navTrace(navInfo, prepareFullScoutPrepareStartText, error);
            break;
        }
        short start = navJob.m_chunk;
        updateStartChunk();
        navTrace(navInfo, prepareFullScoutStartFeText, start, getChunkListText(&navDatabase->m_kept, text, 40));
        if (start < 0) {
            navTrace(navInfo, prepareFullScoutKeineStartText);
            error = -1;
            break;
        }
        if (isListEmpty(&navDatabase->m_kept)) {
            navTrace(navInfo, prepareFullScoutKeineZielText);
            error = -1;
            break;
        }
        if (getLoadError(0))
            return getLoadError(-1);
        startFullScout();
        error = loadDestinationChunks();
        if (error) {
            navTrace(navInfo, prepareFullScoutKannZielText, error);
            break;
        }
        if (getLoadError(0))
            return getLoadError(-1);
        error = loadUpperLayers(4);
        if (error) {
            navTrace(navInfo, prepareFullScoutLoadLayerText, error);
            break;
        }
        if (getLoadError(0))
            return getLoadError(-1);
        return getLoadError(0);
    } while (0);
    if (getLoadError(0)) {
        navTrace(navInfo, prepareFullScoutCanceledWithText, error);
        return getLoadError(-1);
    }
    navTrace(xacTraceChannel, errorInPrepareFullScoutText, -1, 183);
    return getLoadError(error);
}

inline int isNeighbourMissing(int chunk)
{
    int neighbours;
    if (checkChunk(chunk))
        return -1;
    if (checkedChunk == chunk)
        return checkedState;
    int isMissing = 0;
    if (~getLoadedLayers(-1, chunk, 1) & CENTER_PARTS)
        isMissing = 1;
    for (int neighbour = firstNeighbour(navJob.m_chunk, &neighbours); neighbour != -1; neighbour = nextNeighbour(&neighbours)) {
        if (~getCorridorParts(neighbour) & CORRIDOR_PARTS) {
            isMissing = 1;
            break;
        }
    }
    checkedChunk = chunk;
    checkedState = isMissing;
    return isMissing;
}

inline void startScout()
{
    savedState = navDatabase->m_96;
    navDatabase->m_96 = TASK_RUNNING;
    isFullScoutEnabled = 1;
}

inline int loadNeighbour(int chunk)
{
    navTrace(*(const CNavTraceChannel *)0, dbmFullSoLoadOneText, chunk);
    int error = checkFullScout(checkChunk(chunk));
    if (error)
        return error;
    if (!xacHeader->m_corridorCount) {
        navTrace(*(const CNavTraceChannel *)0, dbmFullSoLoadOneText2);
        return 0;
    }
    int missing = ~getCorridorParts(chunk);
    int parts = missing & CORRIDOR_PARTS;
    if (!parts) {
        navTrace(*(const CNavTraceChannel *)0, dbmFullSoLoadOneText3);
        return 0;
    }
    navTrace(*(const CNavTraceChannel *)0, actuallyLoadingFeTeileText, chunk, parts);
    const SXacChunk *data = &xacChunks[(short)chunk];
    if (!data->m_isSecondLoaded)
        setDatabaseEvent(1);
    int offset = data->m_partRanges[0].m_offset;
    int size = data->m_partRanges[0].m_size;
    lockPartNumber();
    int file = loadChunkPart(chunk, 1, -1, missing & 64, offset, size);
    file = loadChunkPart(chunk, 1, file, missing & 2, data->m_28, data->m_sizes[0].m_minimum);
    file = loadChunkPart(chunk, 1, file, 0, -1, 1);
    if (file == -2)
        error = -1;
    releasePartNumber();
    return error;
}

int loadNeighbours()
{
    int neighbours;
    navTrace(*(const CNavTraceChannel *)0, acdbmPrepareFullStartFeText);
    if (!isStandardNavInserted()) {
        navTrace(*(const CNavTraceChannel *)0, idleJobCanceledDueToText);
        return 0;
    }
    updateDatabase();
    int chunk = navJob.m_chunk;
    if (chunk < 0) {
        navTrace(*(const CNavTraceChannel *)0, idleJobCanceledDueToText2, chunk);
        return -1;
    }
    if (!(short)isNeighbourMissing(chunk)) {
        navTrace(*(const CNavTraceChannel *)0, idleJobAlreadyDoneForText, navJob.m_chunk);
        return 0;
    }
    navTrace(navInfo, idleModePrepareFullSOText, navJob.m_chunk);
    setDatabaseEvent(258);
    resetCheckedChunk();
    startScout();
    int error = checkFullScout(prepareStartChunks());
    if (error) {
        endFullScout();
        return error;
    }
    if (isScoutChunk(navJob.m_chunk) > 0) {
        navTrace(navInfo, idleModeFakingFullSoText, navJob.m_chunk);
        checkedChunk = navJob.m_chunk;
        checkedState = error;
        endFullScout();
        return 0;
    }
    for (int neighbour = firstNeighbour(navJob.m_chunk, &neighbours); neighbour != -1; neighbour = nextNeighbour(&neighbours)) {
        error = checkFullScout((short)loadNeighbour(neighbour));
        if (error)
            break;
    }
    endFullScout();
    return error;
}

inline int isDestinationFar()
{
    int limit = getMaximumSteps();
    int start = getSingleChunk(&scoutDestinations.m_lists[0]);
    int target = getSingleChunk(&scoutDestinations.m_lists[1]);
    if (__builtin_expect(start == -1 || target == -1, 0))
        return 0;
    if (limit < getChunkSteps(start, target, limit))
        return 1;
    return 0;
}

inline int isWalkMissing()
{
    int start = getSingleChunk(&scoutDestinations.m_lists[0]);
    int target = getSingleChunk(&scoutDestinations.m_lists[1]);
    if (__builtin_expect(start == -1 || target == -1, 0))
        return 0;
    int steps = countChunkSteps(start, target);
    if (steps <= MAX_STEPS) {
        navTrace(navInfo, layer1WalkFromStartText, start, target, steps);
        return 0;
    }
    navTrace(navInfo, noLayer1WalkFromText, start, target);
    return 1;
}

inline int loadGeneralScoutChunks()
{
    int error = 0;
    short i = 0;
    SDestinationList *list = &scoutDestinations;
    prepareStartChunk();
    navTrace(navInfo, acdbmLoadGeneralScoutAufgerufenText);
    int state = navDatabase->m_96;
    navDatabase->m_96 = TASK_GENERAL_SCOUT;
    isScoutStopped = 0;
    for (i = 0; i < list->m_count - 1; i++) {
        navTrace(navInfo, acdbmLoadGeneralScout1Text, i, i + 1);
        usedDestinations = i + 1;
        error = loadBinaryScout(&list->m_lists[i], &list->m_lists[i + 1]);
        if (error) {
            navTrace(navInfo, acdbmLoadGeneralScoutNonText, i, i + 1);
            break;
        }
    }
    if (!error && !isScoutStopped)
        return loadGeneralScout(0, state);
    if (!getLoadError(0)) {
        navTrace(navInfo, acdbmLoadGeneralScoutUsingText);
        int removed = removeUnusedChunks(list, list->m_count);
        navTrace(navInfo, longDistanceCorridorFESText, removed);
        if (isScoutStopped) {
            if (!removed) {
            removed = 1;
            navTrace(navInfo, reserveStrategieFakesUnusedFEText, removed);
            }
        }
        if (removed > 0) {
            navTrace(navInfo, reserveStrategieRemovesUnusedFEText, removed);
            freeChunkPages();
            isScoutStopped = 0;
            for (i = 0; i < list->m_count - 1; i++) {
                navTrace(navInfo, acdbmLoadGeneralScout2Text, i, i + 1);
                usedDestinations = i + 1;
                error = loadBinaryScout(&list->m_lists[i], &list->m_lists[i + 1]);
                if (error) {
                    navTrace(navInfo, acdbmLoadGeneralScoutNonText, i, i + 1);
                    break;
                }
            }
            if (getLoadError(error == 0))
                return loadGeneralScout(error, state);
        }
    }
    if (!error)
        error = -1;
    return loadGeneralScout(error, state);
}

int prepareGeneralScout(const STargetList *targets)
{
    char text[40];
    int error;
    initDestinationList(&scoutDestinations, targets);
    printDestinationList(&scoutDestinations, text, 40, acdbmPrepareGeneralScoutText);
    do {
        error = unloadCorridor();
        if (error || getLoadError(0))
            break;
        navTrace(navInfo, acdbmPrepareGeneralScoutRemoveText);
        removeExternalPoi(&navDatabase->m_poi);
        extendDestinations(&scoutDestinations, targets, 0);
        if (isDestinationFar() && isWalkMissing())
            navTrace(navInfo, longDistanceCorridorFESText, removeUnusedChunks(&scoutDestinations, scoutDestinations.m_count));
        error = (short)loadGeneralScoutChunks();
        if (error) {
            navTrace(navInfo, acdbmPrepareGeneralScoutAcdbmText, error);
            break;
        }
        if (getLoadError(0))
            return getLoadError(-1);
        return getLoadError(0);
    } while (0);
    if (getLoadError(0)) {
        navTrace(navInfo, acdbmPrepareGeneralScoutCanceledText, error);
        return getLoadError(-1);
    }
    navTrace(xacTraceChannel, errorInAcdbmPrepareGeneralText, -1, 144);
    return getLoadError(error);
}

inline int getSign(short value)
{
    if (value > 0)
        return 1;
    if (value == 0)
        return 0;
    return -1;
}

inline void getScoutTargets(int chunk, SChunkList *starts, SChunkList *targets)
{
    initChunkList(starts, chunk);
    initChunkList(targets);
    if (getCurrentTarget() >= 0)
        getTargetChunks(-2, targets);
    else
        initChunkList(targets, chunk);
}

inline short isScoutLoaded(const SChunkList *starts, const SChunkList *targets)
{
    SChunkList chunks;
    char startText[40];
    char targetText[40];
    short isLoaded;
    SListIndex i;
    int groups = getGroupCount();
    isLoaded = 1;
    const char *start = getChunkListText(starts, startText, 40);
    const char *target = getChunkListText(targets, targetText, 40);
    navTrace(*(const CNavTraceChannel *)0, dbmBinaryFullScoutFlagText, start, target);
    if (isListEmpty(starts))
        isLoaded = -1;
    if (isListEmpty(targets))
        isLoaded = -1;
    copyChunkList(&chunks, starts);
    for (i.m_value = 0; i.m_value < targets->m_count; i.m_value++) {
        int current = targets->m_chunks[i.m_value];
        if (!isChunkListed(&chunks, current))
            addChunk(&chunks, current);
    }
    for (i.m_value = 0; i.m_value < chunks.m_count; i.m_value++) {
        int number = chunks.m_chunks[i.m_value];
        if (isLoaded <= 0)
            break;
        if (number < 0) {
            navTrace(*(const CNavTraceChannel *)0, feNumErrorNOFEText, number);
            isLoaded = -1;
            break;
        }
        int hasStreets = NAV_BIT(getLoadedLayers(-1, number, 1), 3);
        if (!hasStreets) {
            navTrace(*(const CNavTraceChannel *)0, feLayer1MissingText, getChunkName(number), number);
            isLoaded = 0;
            break;
        }
        navTrace(*(const CNavTraceChannel *)0, feLayer1LoadedText, getChunkName(number), number);
        if (!xacChunks[number].m_isSecondLoaded) {
            navTrace(*(const CNavTraceChannel *)0, feLayer2RingMissingText, getChunkName(number), number);
            isLoaded = 0;
            break;
        }
        navTrace(*(const CNavTraceChannel *)0, feLayer2RingLoadedText, getChunkName(number), number);
        number = xacGetBlockCount(number);
        if (!xacHeader->m_groupStates[number].m_isThirdLoaded) {
            navTrace(*(const CNavTraceChannel *)0, l3GroupLayer3MissingText, number);
            isLoaded = 0;
            break;
        }
        navTrace(*(const CNavTraceChannel *)0, l3GroupLayer3LoadedText, number);
    }
    for (short j = 0; j < groups; j++) {
        if (isLoaded <= 0)
            break;
        int group = xacGetGroupNumber(j);
        if (isGroupSkipped(group, starts, targets) == 1) {
            navTrace(*(const CNavTraceChannel *)0, l3GroupLayer4NotText, group);
        } else if (xacHeader->m_groupStates[group].m_isFourthLoaded) {
            navTrace(*(const CNavTraceChannel *)0, l3GroupLayer4LoadedText, group);
        } else if (xacHeader->m_groupStates[group].m_isThirdLoaded) {
            navTrace(*(const CNavTraceChannel *)0, l3GroupLayer3LoadedText, group);
        } else {
            navTrace(*(const CNavTraceChannel *)0, l3GroupLayer4MissingText, group);
            isLoaded = 0;
            break;
        }
    }
    return isLoaded;
}

int isScoutChunk(int chunk)
{
    SChunkList starts;
    SChunkList targets;
    navTrace(*(const CNavTraceChannel *)0, dbmDynamicFullScoutFlagText, chunk);
    getScoutTargets(chunk, &starts, &targets);
    int result = getSign(isScoutLoaded(&starts, &targets));
    navTrace(*(const CNavTraceChannel *)0, dbmDynamicFullScoutFlagText2, chunk, result);
    return (short)result;
}
