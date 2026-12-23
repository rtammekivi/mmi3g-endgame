/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin */
#include "navDatabase.h"

enum EGroupType { GROUP_BLOCKS };

enum { FILE_NAME_SIZE = 24, START_PARTS = 88, ALL_PARTS = 0x13d8, LOAD_CANCELED = -1, LOAD_STOPPED = -2, FULL_CHUNK = 82, TASK_RUNNING = 2 };

int printText(char *text, int size, const char *format, ...) __asm__("FUN_08e85840");
int xacGetBlockCount(int chunk) __asm__("FUN_08ea4918");
int xacGetGroupNumber(int index) __asm__("FUN_0827d9d0");
int getGroupCount() __asm__("FUN_08ec1b6c");
int isGroupLoaded(int group) __asm__("FUN_08ec92d0");
int findFile(const char *name) __asm__("FUN_08ebfc84");
int loadLayerLibrary(const char *file, int layer) __asm__("FUN_08eaf658");
int loadSecondLayer(int type, int chunk) __asm__("FUN_08eafa38");
int loadLayers(int chunk, int part, int required, int optional) __asm__("FUN_08eb6678");
int getLoadError(int error) __asm__("FUN_08ebdc9c");
int startBinaryScout(const SChunkList *start, const SChunkList *destination) __asm__("FUN_08ec89e4");
const char *getChunkName(int chunk) __asm__("FUN_08eb5ba4");
int findLibrary(int type, const char *name) __asm__("FUN_08eaf9c8");
short firstNeighbour(int region, int *iterator) __asm__("FUN_08278188");
short nextNeighbour(int *iterator) __asm__("FUN_08278138");
int findStreetPart(int chunk, int part) __asm__("FUN_08ea3760");
int isLayerInMemory(int chunk, int layer) __asm__("FUN_08235bd4");
int checkChunk(int chunk) __asm__("FUN_08eb5bf4");
int isDiscSet() __asm__("FUN_08eb3b9c");
int getLoadedLayers(int group, int chunk, int layer) __asm__("FUN_08ebd3ec");
int getCorridorParts(int chunk) __asm__("FUN_08ec3488");
int loadLayerFile(int parts, const char *name, int group, int chunk, int layer) __asm__("FUN_08ec15e0");
int getMissingLayers(int chunk, int layer, int parts, const CNavTraceChannel *channel) __asm__("FUN_08eaf808");
void setLibraryState(int type, int state) __asm__("FUN_08eaf574");
int loadLayerGroup(int chunk, short layer, int type) __asm__("FUN_08eafea4");
int loadBinaryScout(const SChunkList *start, const SChunkList *destination) __asm__("FUN_08eb3e6c");

extern short isScoutStopped __asm__("d_09a5beb4");

extern const char acdbmFetStrippedMinFeText[] __asm__("s_09889eac");
extern const char aCDBMFETMINKORRIDORFeText[] __asm__("s_09889f1c");
extern const char loadLayer2FeNemText[] __asm__("s_09889c78");
extern const char text2Text[] __asm__("s_09889d00");
extern const char loadLayer2GroupFromText[] __asm__("s_09889d1c");
extern const char bLKText[] __asm__("s_09889d10");
extern const char l1VText[] __asm__("s_09889d14");
extern const char errText[] __asm__("s_09889d18");
extern const char loadLayer2FeFailedText[] __asm__("s_09889d48");
extern const char loadLayer2FeNeighbourtabText[] __asm__("s_09889dcc");
extern const char neighbourAlreadyLoadedAsLayerText[] __asm__("s_09889e5c");
extern const char neighbourAlreadyLoadedAsLayerText2[] __asm__("s_09889e84");
extern const char neighbourAlreadyLoadedAsKorridorText[] __asm__("s_09889ef0");
extern const char neighbourAlreadyLoadedAsKorridorText2[] __asm__("s_09889f60");
extern const char text2XacText[] __asm__("s_09889f8c");
extern const char feHasNoNeighboursText[] __asm__("s_09889f9c");
extern const char loadLayer2FeCanceledText[] __asm__("s_09889fbc");
extern const char illegalLayerNumText[] __asm__("s_09889fdc");
extern const char noFenumText[] __asm__("s_0988a058");
extern const char bText[] __asm__("s_0988a0c8");
extern const char text4BText[] __asm__("s_0988a0d4");
extern const char text4BText2[] __asm__("s_0988a0e0");
extern const char illegalLayerText[] __asm__("s_0988a0e8");
extern const char vText[] __asm__("s_0988a160");
extern const char vText2[] __asm__("s_0988a168");
extern const char acdbmLoadBinaryScoutStartText[] __asm__("s_0988ce7c");
extern const char acdbmLoadBinaryScoutZielText[] __asm__("s_0988cea8");
extern const char acdbmLoadBinaryScoutStartText2[] __asm__("s_0988ced4");
extern const char loadingFeInSurroundingFailedText[] __asm__("s_0988cf0c");

inline short hasStrippedChunk(short chunk)
{
    if (checkChunk(chunk))
        return -1;
    if (!isDiscSet())
        return 0;
    if (getStartChunk() != chunk && !isChunkListed(&navDatabase->m_kept, chunk))
        return 0;
    if ((getLoadedLayers(-1, chunk, 1) & FULL_CHUNK) != FULL_CHUNK)
        return 0;
    navTrace(navInfo, acdbmFetStrippedMinFeText, FULL_CHUNK, chunk, getLoadedLayers(-1, chunk, 1), 1);
    return 1;
}

inline short hasCorridorChunk(int chunk)
{
    if (checkChunk(chunk))
        return -1;
    if (NAV_BIT(getCorridorParts(chunk), 1)) {
        navTrace(navInfo, aCDBMFETMINKORRIDORFeText, 2, chunk, getCorridorParts(chunk), 1);
        return 1;
    }
    return 0;
}

inline int loadSecondFile(int parts, const char *name, int chunk)
{
    return loadLayerFile(parts, name, -1, chunk, 2);
}

int loadSecondLayer(int type, int chunk)
{
    char library[FILE_NAME_SIZE];
    char name[FILE_NAME_SIZE];
    int iterator;
    int neighbours;
    int kind = 'B';
    if (type)
        kind = 'V';
    int result = -1;
    if (!(__builtin_expect(!isXacLoaded || chunk < 0, 0) || xacHeader->m_chunkCount <= chunk))
        result = 0;
    if (result) {
        XAC_TRACE(loadLayer2FeNemText, result, 487, chunk);
        return result;
    }
    printText(library, sizeof(library), text2Text, xacHeader->m_name, getChunkName(chunk), kind);
    if (findLibrary(type, library) > 0)
        return loadLayerLibrary(library, 2);
    int error = 0;
    neighbours = 0;
    navTrace(navInfo, loadLayer2GroupFromText, type == 0 ? bLKText : type == 1 ? l1VText : errText, chunk);
    do {
        if (__builtin_expect(!isXacLoaded || chunk < 0, 0))
            error = -1;
        if (xacHeader->m_chunkCount <= chunk)
            error = -2;
        if (error) {
            XAC_TRACE(loadLayer2FeFailedText, error, 538, name);
            break;
        }
        if (!type) {
            if (!xacHeader->m_724)
                error = -3;
            if (error) {
                navTrace(xacTraceChannel, loadLayer2FeNeighbourtabText, error, 554);
                break;
            }
            for (short neighbour = firstNeighbour(chunk, &iterator); neighbour != -1; neighbour = nextNeighbour(&iterator)) {
                if (findStreetPart(neighbour, 1) && isLayerInMemory(neighbour, 1)) {
                    navTrace(navInfo, neighbourAlreadyLoadedAsLayerText, neighbour);
                } else if (findStreetPart(neighbour, 2) && isLayerInMemory(neighbour, 2)) {
                    navTrace(navInfo, neighbourAlreadyLoadedAsLayerText2, neighbour);
                } else if (hasStrippedChunk(neighbour) > 0) {
                    navTrace(navInfo, neighbourAlreadyLoadedAsKorridorText, neighbour);
                } else if (hasCorridorChunk(neighbour) > 0) {
                    navTrace(navInfo, neighbourAlreadyLoadedAsKorridorText2, neighbour);
                } else {
                    printText(name, sizeof(name), text2XacText, xacHeader->m_name, getChunkName(neighbour));
                    error = loadSecondFile(72, name, neighbour);
                    if (error)
                        break;
                    if (getMissingLayers(neighbour, 2, 72, &navInfo)) {
                        error = -13;
                        break;
                    }
                    setLibraryState(0, 0);
                }
                neighbours++;
            }
            if (!neighbours && xacHeader->m_chunkCount > 1)
                navTrace(navInfo, feHasNoNeighboursText, getChunkName(chunk), chunk);
        } else {
            error = -5;
            if (type == 1) {
                printText(name, sizeof(name), text2XacText, xacHeader->m_name, getChunkName(chunk));
                error = loadSecondFile(32, name, chunk);
                if (!error) {
                    if (getMissingLayers(chunk, 2, 32, &navInfo)) {
                        error = -13;
                    } else {
                        setLibraryState(1, 0);
                    }
                }
            }
        }
        if (error) {
            if (getLoadError(0) || navDatabase->m_96 != TASK_RUNNING)
                navTrace(navInfo, loadLayer2FeCanceledText, name);
            else if (error)
                XAC_TRACE(loadLayer2FeFailedText, error, 682, name);
        }
    } while (0);
    return (short)error;
}

inline int isBlockGroup(int type)
{
    if (type == GROUP_BLOCKS)
        return 1;
    return 0;
}

int loadLayerGroup(int chunk, short layer, int type)
{
    char name[FILE_NAME_SIZE];
    int error;
    if (layer < 2 || layer > 4) {
        XAC_TRACE(illegalLayerNumText, -1, 160, layer);
        return -1;
    }
    if (isBlockGroup(type)) {
        if (layer == 2) {
            if (chunk == -1) {
                navTrace(xacTraceChannel, noFenumText, -1, 170);
                return -1;
            }
            if (xacChunks[chunk].m_isSecondLoaded)
                return 0;
            error = loadSecondLayer(GROUP_BLOCKS, chunk);
            if (!error)
                xacChunks[chunk].m_isSecondLoaded = 1;
            return error;
        } else if (layer == 3) {
            int group = xacGetBlockCount(chunk);
            if (xacHeader->m_groupStates[group].m_isThirdLoaded)
                return 0;
            printText(name, sizeof(name), bText, xacHeader->m_name, group, layer);
            error = loadLayerLibrary(name, 3);
            if (!error)
                xacHeader->m_groupStates[group].m_isThirdLoaded = 1;
            return error;
        } else if (layer == 4) {
            int isMissing = 0;
            short i;
            int count = getGroupCount();
            unsigned int skipped = 0;
            error = 0;
            for (i = 0; i < count; i++) {
                int group = xacGetGroupNumber(i);
                if (!xacHeader->m_groupStates[group].m_isThirdLoaded && !xacHeader->m_groupStates[group].m_isFourthLoaded) {
                    if (isGroupLoaded(group) == 1) {
                        skipped++;
                    } else {
                        printText(name, sizeof(name), text4BText, xacHeader->m_name, group);
                        if (!findFile(name)) {
                            isMissing = 1;
                            break;
                        }
                        error = loadLayerLibrary(name, 4);
                        if (error)
                            break;
                        xacHeader->m_groupStates[group].m_isFourthLoaded = 1;
                    }
                }
            }
            if (isMissing) {
            printText(name, sizeof(name), text4BText2, xacHeader->m_name);
            error = loadLayerLibrary(name, 4);
            if (!error) {
                for (i = 0; i < count; i++) {
                    int group = xacGetGroupNumber(i);
                    if (!xacHeader->m_groupStates[group].m_isThirdLoaded)
                        xacHeader->m_groupStates[group].m_isFourthLoaded = 1;
                }
            }
            }
            if ((error == 0) & (skipped == 0))
                xacHeader->m_isFourthLayerLoaded = 1;
            return error;
        } else {
            navTrace(xacTraceChannel, illegalLayerText, -1, 354);
            return -1;
        }
    }
    if (chunk == -1) {
        printText(name, sizeof(name), vText, xacHeader->m_name, layer);
        return loadLayerLibrary(name, layer);
    }
    if (layer == 2)
        return loadSecondLayer(type, chunk);
    int group = xacGetBlockCount(chunk);
    printText(name, sizeof(name), vText2, xacHeader->m_name, group, layer);
    return loadLayerLibrary(name, layer);
}

int loadBinaryScout(const SChunkList *start, const SChunkList *destination)
{
    int error = 0;
    int chunk;
    if (!start) {
        navTrace(navInfo, acdbmLoadBinaryScoutStartText);
        return -1;
    }
    if (!destination) {
        navTrace(navInfo, acdbmLoadBinaryScoutZielText);
        return -1;
    }
    SListIndex i;
    navTrace(navInfo, acdbmLoadBinaryScoutStartText2, start->m_chunks[0], destination->m_chunks[0]);
    for (i.m_value = 0; i.m_value < start->m_count; i.m_value++) {
        chunk = start->m_chunks[i.m_value];
        error = loadLayers(chunk, 1, START_PARTS, ALL_PARTS);
        if (error) {
            XAC_TRACE(loadingFeInSurroundingFailedText, error, 455, chunk);
            return error;
        }
    }
    for (i.m_value = 0; i.m_value < destination->m_count; i.m_value++) {
        chunk = destination->m_chunks[i.m_value];
        error = loadLayers(chunk, 1, START_PARTS, ALL_PARTS);
        if (error) {
            XAC_TRACE(loadingFeInSurroundingFailedText, error, 467, chunk);
            return error;
        }
    }
    if (getLoadError(0))
        return LOAD_CANCELED;
    for (i.m_value = 0; i.m_value < start->m_count; i.m_value++) {
        error = loadLayerGroup(start->m_chunks[i.m_value], 2, GROUP_BLOCKS);
        if (error)
            return error;
        if (getLoadError(0))
            return LOAD_CANCELED;
        if (isScoutStopped)
            return LOAD_STOPPED;
    }
    for (i.m_value = 0; i.m_value < destination->m_count; i.m_value++) {
        error = loadLayerGroup(destination->m_chunks[i.m_value], 2, GROUP_BLOCKS);
        if (error)
            return error;
        if (getLoadError(0))
            return LOAD_CANCELED;
        if (isScoutStopped)
            return LOAD_STOPPED;
    }
    for (i.m_value = 0; i.m_value < start->m_count; i.m_value++) {
        error = loadLayerGroup(start->m_chunks[i.m_value], 3, GROUP_BLOCKS);
        if (error)
            return error;
        if (getLoadError(0))
            return LOAD_CANCELED;
        if (isScoutStopped)
            return LOAD_STOPPED;
    }
    for (i.m_value = 0; i.m_value < destination->m_count; i.m_value++) {
        error = loadLayerGroup(destination->m_chunks[i.m_value], 3, GROUP_BLOCKS);
        if (error)
            return error;
        if (getLoadError(0))
            return LOAD_CANCELED;
        if (isScoutStopped)
            return LOAD_STOPPED;
    }
    error = startBinaryScout(start, destination);
    if (error)
        return error;
    if (getLoadError(0))
        return LOAD_CANCELED;
    if (isScoutStopped)
        return LOAD_STOPPED;
    return 0;
}
