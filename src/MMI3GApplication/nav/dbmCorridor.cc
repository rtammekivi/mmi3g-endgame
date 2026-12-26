/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin */
#include "navDatabase.h"
#include "dbmRouteTable.h"

struct SNavWay;

struct SCorridorWay {
    int m_values[222];
};

struct SBlockReader {
    int m_mark;
    short m_mode;
    const char *m_data;
    int m_size;
    unsigned int m_vector;
    char m_20[4];
    short m_block;
};

enum ECorridorPart {
    PART_DATA,
    PART_LOCAL_AREA,
    PART_UNUSED,
    PART_USED_BLOCKS,
    PART_USED_CENTERS,
    PART_USED_POI,
    PART_USED_REST,
    PART_LAYER2,
    PART_LAYER4,
    PART_BLOCKS,
    PART_CENTERS,
    PART_POI,
    PART_REST,
    PART_NEIGHBOUR_LAYER2,
    PART_NEIGHBOUR_LAYER4,
    PART_COUNT
};

struct SCorridorSizes {
    int m_loaded[PART_COUNT];
    int m_available[PART_COUNT];
    int m_free;
};

typedef void (*FExpandChunk)(SRouteTable *route, int chunk, int kind, int options);

enum {
    TEXT_SIZE = 40,
    MODE_LOADING = 2,
    MODE_CORRIDOR = 3,
    STOP_START = 1,
    STOP_LONG_CORRIDOR = 0x1000,
    LAYER_COUNT = 4,
    LAYER_UNUSED = 7,
    VECTOR_MASK = ~0x8001,
    KIND_CORRIDOR = 44,
    GROUP_COUNT = 128,
    MAX_DISTANCE = 0x7cff,
    NEIGHBOUR_DISTANCE = 0x7d01,
    EVENT_STARTED = 2,
    EVENT_LOADED = 0x100,
    VIRTUAL_LAYERS = 30,
    PANIC_SIZE = 100000000,
    PANIC_ERROR = -99,
    ALL_LEVELS = 999
};

int findStreet(int chunk, int part) __asm__("FUN_08ea36f0");
int findStreetPart(int chunk, int part) __asm__("FUN_08ea3760");
void xacGetGroupBlock(int chunk, int layer, unsigned short *count, unsigned short *first) __asm__("FUN_08ea4090");
void xacGetGroupRange(unsigned int block, short *chunk, short *layer) __asm__("FUN_08ea4174");
int xacFirstBlock(SBlockReader *reader, unsigned int mode, unsigned int vector, const char *data, int size,
    unsigned short *block) __asm__("FUN_0827bd54");
int xacNextBlock(SBlockReader *reader, unsigned short *block) __asm__("FUN_0827bb54");
int useFirstLayer(SCorridorWay *cursor, SNavWay *way) __asm__("FUN_08ea59c4");
void setCutoffLevel(short level) __asm__("FUN_08ea5a4c");
void beginCorridor() __asm__("FUN_08ea5a7c");
void endCorridor() __asm__("FUN_08ea5a64");
int freeForCorridor(int level, int distance) __asm__("FUN_08ea5e64");
SCorridorSizes *getCorridorSizes() __asm__("FUN_08ea5f30");
int isCorridorStopped(int bit) __asm__("FUN_08ea63cc");
void expandCorridorChunk(SRouteTable *route, int chunk, int kind, int options) __asm__("FUN_08ea6824");
int storeLowerRoute(SRouteTable *table, SNavWay *way) __asm__("FUN_08ea687c");
int freeOffRoute(int level) __asm__("FUN_08ea6bf8");
void prepareCorridorLoading() __asm__("FUN_08ea73f8");
int loadCorridorChunks(SRouteTable *route) __asm__("FUN_08ea7924");
int loadCorridor() __asm__("FUN_08ea7d68");
void initDestinationList(SDestinationList *list, const SScoutParameters *targets) __asm__("FUN_08ea987c");
int removeLowerVectors() __asm__("FUN_08eaf908");
int loadLayerGroup(int chunk, short layer, int type) __asm__("FUN_08eafea4");
void requestMemory(const char *name, int size) __asm__("FUN_08eb4fa8");
void printMemoryStatus(const char *text) __asm__("FUN_08eb7dbc");
void dumpMemory(const char *text) __asm__("FUN_08eb8650");
void setExpandCallback(FExpandChunk callback, SRouteTable *route) __asm__("FUN_08eb8678");
void resetExpandCallback() __asm__("FUN_08eb8698");
int getLoadError(int error) __asm__("FUN_08ebdc9c");
int getFreeMemory(int *total) __asm__("FUN_08ebe7b4");
void setFallbackRoute(const SCorridorWay *way) __asm__("FUN_08ebe8c8");
void freeFallbackRoute() __asm__("FUN_08ebe934");
void finishRouteVectors(SRouteTable *table) __asm__("FUN_08ebedd8");
void setDatabaseEvent(int event) __asm__("FUN_08ec0ad8");
void setCorridorState(int state) __asm__("FUN_08ec1018");
void updateStartChunk() __asm__("FUN_08ec144c");
int waitForDisc(const char *name) __asm__("FUN_08ec1580");
int findFirstVirtual(const SCorridorWay *way, int layers) __asm__("FUN_08ec46d4");
int preloadCorridor(const SCorridorWay *way) __asm__("FUN_08ec4830");
void clearWay(SNavWay *way, int kind) __asm__("FUN_08ecc294");
int getWayState(const SNavWay *way) __asm__("FUN_08ecc760");
void openWay(SCorridorWay *way, SNavWay *source) __asm__("FUN_08eccb5c");
void copyWay(SCorridorWay *way, const SCorridorWay *source) __asm__("FUN_08eccc34");
void closeWay(SCorridorWay *way) __asm__("FUN_08eccc4c");
int seekWay(SCorridorWay *way, int position) __asm__("FUN_08ecccf4");
void rewindWay(SCorridorWay *way) __asm__("FUN_08eccd10");
int getWayPosition(SCorridorWay *way) __asm__("FUN_08eccd7c");
int getWayIndex(SCorridorWay *way) __asm__("FUN_08eccd98");
unsigned int getCurrentLink(SCorridorWay *way) __asm__("FUN_08ecd214");
unsigned int getNextLink(SCorridorWay *way) __asm__("FUN_08ecd2a8");
unsigned int getPreviousLink(SCorridorWay *way) __asm__("FUN_08ecd33c");
int getWayMode(SCorridorWay *way) __asm__("FUN_08ecd548");
void initWay(SCorridorWay *way) __asm__("FUN_08ecdb84");
unsigned int getWayWarnings(const SCorridorWay *way) __asm__("FUN_08ecf5e4");
int getWayLength(const SCorridorWay *way) __asm__("FUN_08ecfa1c");

extern unsigned int restartLink __asm__("d_09a5bda4");
extern short isCorridorForced __asm__("d_09a5bda8");
extern const SCorridorWay *corridorRoot __asm__("d_09a5bdac");
extern short isPanicForced __asm__("d_09a5beb8");
extern short isLongCorridor __asm__("d_09d22594");
extern int corridorLevel __asm__("d_09d22598");
extern short isLoadStopped __asm__("d_09d2259c");
extern SNavWay *corridorTarget __asm__("d_09d225a0");
extern int corridorPosition __asm__("d_09d225a4");
extern SNavWay *corridorSource __asm__("d_09d225a8");
extern SRouteTable *corridorRoute __asm__("d_09d225ac");
extern SCorridorWay corridorWay __asm__("d_09d225b4");
extern short memoryStatus __asm__("d_09d22c10");
extern const char corridorLock[] __asm__("d_09883350");

extern const char loadKorridorText[] __asm__("s_098827ac");
extern const char noWayText[] __asm__("s_098827bc");
extern const char wayIsInvalidText[] __asm__("s_09882848");
extern const char korridorLadenText[] __asm__("s_098828d0");
extern const char wayChangedText[] __asm__("s_098828e0");
extern const char zielfeBisherText[] __asm__("s_0988296c");
extern const char zielfeJetztText[] __asm__("s_09882980");
extern const char storeLayer2RouteText[] __asm__("s_09882994");
extern const char allocateRouteFailedText[] __asm__("s_098829ac");
extern const char storeVectorFailedText[] __asm__("s_09882a24");
extern const char storeLayer1TablesText[] __asm__("s_09882aa0");
extern const char storeTablesFailedText[] __asm__("s_09882ac4");
extern const char storeL1tStoppedText[] __asm__("s_09882b3c");
extern const char loadLayerGroupCanceledText[] __asm__("s_09882b50");
extern const char loadLayerGroupFailedText[] __asm__("s_09882b6c");
extern const char panicIsForcedText[] __asm__("s_09882be4");
extern const char protectsDestinationBlockText[] __asm__("s_09882c70");
extern const char destinationIsMissingText[] __asm__("s_09882cac");
extern const char firstBlockFailedText[] __asm__("s_09882d54");
extern const char vectorDataIsInvalidText[] __asm__("s_09882df0");
extern const char layerIsInvalidText[] __asm__("s_09882e7c");
extern const char korridorStatistikText[] __asm__("s_09882ef4");
extern const char unusedDataText[] __asm__("s_09882f08");
extern const char usedText[] __asm__("s_09882f34");
extern const char korridorText[] __asm__("s_09882f7c");
extern const char neighbourText[] __asm__("s_09882fe0");
extern const char freeMemoryText[] __asm__("s_09883008");
extern const char coexistenceText[] __asm__("s_0988301c");
extern const char currentPosText[] __asm__("s_0988304c");
extern const char rewindText[] __asm__("s_09883084");
extern const char loadingStoppedText[] __asm__("s_098830b8");
extern const char loadKorridorCanceledText[] __asm__("s_098830e4");
extern const char loadKorridorFailedText[] __asm__("s_09883100");
extern const char vorPanikRoutineText[] __asm__("s_0988317c");
extern const char panikRoutineFreeText[] __asm__("s_09883190");
extern const char panikRoutineKorridorText[] __asm__("s_098831bc");
extern const char nachPanikRoutineText[] __asm__("s_098831d4");
extern const char getRouteVectorFailedText[] __asm__("s_09881924");
extern const char getRouteChunkFailedText[] __asm__("s_098819b8");

inline int storeRoute(SRouteTable *route, SCorridorWay *way)
{
    navTrace(navInfo, storeLayer2RouteText);
    setFallbackRoute(way);
    int error = allocateRoute(route, getWayLength(way));
    freeFallbackRoute();
    if (error) {
        navTrace(xacTraceChannel, allocateRouteFailedText, error, 4300);
        return error;
    }
    storeViaFlags(route, getWayMode(way));
    do {
        short chunk;
        short layer;
        unsigned int link = getNextLink(way);
        if (!link) {
            finishRouteVectors(route);
            return 0;
        }
        xacGetGroupRange(link >> 16, &chunk, &layer);
        setRouteChunkLayer(route, chunk, layer);
        error = storeRouteVector(route, link);
    } while (!error);
    navTrace(xacTraceChannel, storeVectorFailedText, error, 4323);
    return error;
}

inline int loadRouteTables(SRouteTable *route)
{
    int index = 0;
    navTrace(navInfo, storeLayer1TablesText);
    int error = storeRouteTables(route);
    if (error) {
        navTrace(xacTraceChannel, storeTablesFailedText, error, 4380);
        return error;
    }
    for (;; index++) {
        unsigned int id;
        const char *data;
        int size;
        error = getRouteVector(route, index, &id, &data, &size);
        if (error) {
            navTrace(xacTraceChannel, getRouteVectorFailedText, error, 4390);
            return error;
        }
        if (!id) {
            finishRouteTables(route);
            return 0;
        }
        if (size < 0) {
            short chunk;
            short layer;
            xacGetGroupRange(id >> 16, &chunk, &layer);
            setExpandCallback(expandCorridorChunk, route);
            error = loadLayerGroup(chunk, layer, 1);
            resetExpandCallback();
            if (error) {
                if (getLoadError(0) || navDatabase->m_96 != MODE_LOADING)
                    navTrace(navInfo, loadLayerGroupCanceledText);
                else
                    navTrace(xacTraceChannel, loadLayerGroupFailedText, error, 4427);
                return error;
            }
            if (isCorridorStopped(STOP_START)) {
                navTrace(navInfo, storeL1tStoppedText);
                return 0;
            }
            error = storeRouteTables(route);
            if (error) {
                navTrace(xacTraceChannel, storeTablesFailedText, error, 4452);
                return error;
            }
            if (isCorridorStopped(STOP_START)) {
                navTrace(navInfo, storeL1tStoppedText);
                return 0;
            }
            removeLowerVectors();
        }
    }
}

inline void protectDestinations(SRouteTable *route)
{
    SListIndex index;
    const SNavDatabase *database;
    for (index.m_value = 0; index.m_value < (database = navDatabase)->m_kept.m_count; index.m_value++) {
        int chunk = database->m_kept.m_chunks[index.m_value];
        if (findStreetPart(chunk, 1)) {
            unsigned short count;
            unsigned short first;
            database = navDatabase;
            xacGetGroupBlock(chunk, 1, &count, &first);
            for (unsigned short i = 0; i < count; i++) {
                unsigned short block = first + i;
                if (getRouteBlockLayer(route, block)) {
                    navTrace(*(const CNavTraceChannel *)0, protectsDestinationBlockText, block);
                    setRouteBlockLayer(route, block, 0);
                }
            }
        } else {
            navTrace(xacTraceChannel, destinationIsMissingText, -1, 2750, chunk);
        }
    }
}

inline int collectBlocks(SRouteTable *route)
{
    unsigned short block;
    int index;
    SMemoryBlock *vectors = route->m_route;
    dropChecksum(vectors);
    for (block = 0; block < xacHeader->m_blockCount; block++)
        setRouteBlockLayer(route, block, LAYER_UNUSED);
    for (index = 0;; index++) {
        unsigned int id;
        const char *data;
        int size;
        int error = getRouteVector(route, index, &id, &data, &size);
        if (error) {
            navTrace(xacTraceChannel, getRouteVectorFailedText, error, 2608);
            restoreChecksum(vectors);
            return error;
        }
        if (!id) {
            protectDestinations(route);
            restoreChecksum(vectors);
            return 0;
        }
        if (data && size > 0) {
            for (short layer = 1; layer < LAYER_COUNT; layer++) {
                SBlockReader reader;
                int result = xacFirstBlock(&reader, layer, id & VECTOR_MASK, data, size, &block);
                if (result)
                    navTrace(xacTraceChannel, firstBlockFailedText, -1, 2634, layer);
                while (!result) {
                    if (getRouteBlockLayer(route, block) > layer)
                        setRouteBlockLayer(route, block, (char)layer);
                    result = xacNextBlock(&reader, &block);
                }
            }
        } else {
            short chunk;
            short layer;
            unsigned short count;
            unsigned short first;
            if (data || size)
                navTrace(xacTraceChannel, vectorDataIsInvalidText, -1, 2663, data, size);
            error = getRouteChunk(route, index, &chunk, &layer);
            if (error) {
                navTrace(xacTraceChannel, getRouteChunkFailedText, error, 2669);
                restoreChecksum(vectors);
                return error;
            }
            if (layer != 1)
                navTrace(xacTraceChannel, layerIsInvalidText, -1, 2675, layer);
            xacGetGroupBlock(chunk, 1, &count, &first);
            if (getRouteBlockLayer(route, first)) {
                for (unsigned short i = 0; i < count; i++)
                    setRouteBlockLayer(route, first + i, 0);
            }
        }
    }
}

inline void printStatistics(const SRouteTable *route)
{
    SCorridorSizes *sizes = getCorridorSizes();
    for (int i = 0; i < PART_COUNT; i++) {
        sizes->m_loaded[i] = 0;
        sizes->m_available[i] = 0;
    }
    sizes->m_free = 0;
    getFreeMemory(&sizes->m_free);
    for (short index = 0; index < xacHeader->m_chunkCount; index++) {
        const SXacChunk *chunk = &xacChunks[index];
        if (chunk->m_records[0].m_memory && chunk->m_records[0].m_kind == KIND_CORRIDOR && chunk->m_records[0].m_part > 1)
            sizes->m_loaded[PART_LOCAL_AREA] += chunk->m_records[0].m_size;
        if (chunk->m_records[1].m_memory && chunk->m_records[1].m_part > 1)
            sizes->m_loaded[PART_LOCAL_AREA] += chunk->m_records[1].m_size;
        if (chunk->m_records[2].m_memory)
            sizes->m_loaded[PART_LOCAL_AREA] += chunk->m_records[2].m_size;
        unsigned int minimum = chunk->m_sizes[0].m_minimum;
        unsigned int normal = chunk->m_sizes[0].m_normal;
        int layer2 = chunk->m_partRanges[0].m_size + minimum;
        int layer4 = normal - minimum;
        int blocks = chunk->m_firstLayerSize - normal;
        int centers = chunk->m_partRanges[1].m_size + chunk->m_partRanges[5].m_size;
        int rest = chunk->m_partRanges[2].m_size + chunk->m_partRanges[3].m_size + chunk->m_partRanges[4].m_size;
        int loadedLayer2 = 0;
        int loadedLayer4 = 0;
        int loadedBlocks = 0;
        int loadedCenters = 0;
        int loadedRest = 0;
        if (chunk->m_records[0].m_memory && (chunk->m_records[0].m_kind != KIND_CORRIDOR || chunk->m_records[0].m_part == 1)) {
            unsigned int size = chunk->m_records[0].m_size;
            if (size > minimum) {
                loadedLayer2 = minimum;
                loadedLayer4 = size - minimum;
                if (size > normal) {
                    loadedLayer4 = layer4;
                    loadedBlocks = size - normal;
                }
            } else {
                loadedLayer2 = size;
            }
        }
        if (chunk->m_records[1].m_memory && chunk->m_records[1].m_part == 1)
            loadedLayer2 += chunk->m_records[1].m_size;
        if (chunk->m_records[3].m_memory)
            loadedCenters = chunk->m_records[3].m_size;
        if (chunk->m_records[7].m_memory)
            loadedCenters += chunk->m_records[7].m_size;
        if (chunk->m_records[4].m_memory)
            loadedRest = chunk->m_records[4].m_size;
        if (chunk->m_records[5].m_memory)
            loadedRest += chunk->m_records[5].m_size;
        if (chunk->m_records[6].m_memory)
            loadedRest += chunk->m_records[6].m_size;
        short distance = getRouteNumber(route, index);
        if (distance == 1) {
            sizes->m_loaded[PART_USED_BLOCKS] += loadedLayer2;
            sizes->m_available[PART_USED_BLOCKS] += layer2;
            sizes->m_loaded[PART_USED_BLOCKS] += loadedLayer4;
            sizes->m_available[PART_USED_BLOCKS] += layer4;
            sizes->m_loaded[PART_USED_BLOCKS] += loadedBlocks;
            sizes->m_available[PART_USED_BLOCKS] += blocks;
            sizes->m_loaded[PART_USED_CENTERS] += loadedCenters;
            sizes->m_available[PART_USED_CENTERS] += centers;
            sizes->m_loaded[PART_USED_REST] += loadedRest;
            sizes->m_available[PART_USED_REST] += rest;
        } else if (distance > 1 && distance <= MAX_DISTANCE) {
            sizes->m_loaded[PART_LAYER2] += loadedLayer2;
            sizes->m_available[PART_LAYER2] += layer2;
            sizes->m_loaded[PART_LAYER4] += loadedLayer4;
            sizes->m_available[PART_LAYER4] += layer4;
            sizes->m_loaded[PART_BLOCKS] += loadedBlocks;
            sizes->m_available[PART_BLOCKS] += blocks;
            sizes->m_loaded[PART_CENTERS] += loadedCenters;
            sizes->m_available[PART_CENTERS] += centers;
            sizes->m_loaded[PART_REST] += loadedRest;
            sizes->m_available[PART_REST] += rest;
        } else {
            if (distance == NEIGHBOUR_DISTANCE) {
                sizes->m_available[PART_NEIGHBOUR_LAYER2] += layer2;
                sizes->m_loaded[PART_NEIGHBOUR_LAYER2] += loadedLayer2;
                sizes->m_available[PART_NEIGHBOUR_LAYER4] += layer4;
                sizes->m_loaded[PART_NEIGHBOUR_LAYER4] += loadedLayer4;
            } else {
                sizes->m_loaded[PART_UNUSED] += loadedLayer2;
                sizes->m_loaded[PART_UNUSED] += loadedLayer4;
            }
            sizes->m_loaded[PART_UNUSED] += loadedBlocks;
            sizes->m_loaded[PART_UNUSED] += loadedCenters;
            sizes->m_loaded[PART_UNUSED] += loadedRest;
        }
    }
    for (short group = 0; group < GROUP_COUNT; group++) {
        const SXacPlaces *places = &xacHeader->m_places[group];
        if (places->m_place.m_memory)
            sizes->m_loaded[PART_LOCAL_AREA] += places->m_place.m_size;
        if (places->m_poi.m_memory)
            sizes->m_loaded[PART_LOCAL_AREA] += places->m_poi.m_size;
        if (places->m_zipCode.m_memory)
            sizes->m_loaded[PART_LOCAL_AREA] += places->m_zipCode.m_size;
    }
    if (navDatabase->m_transfer.m_memory)
        sizes->m_loaded[PART_DATA] += navDatabase->m_transfer.m_size;
    if (navDatabase->m_3868.m_memory)
        sizes->m_loaded[PART_DATA] += navDatabase->m_3868.m_size;
    if (navDatabase->m_3888.m_memory)
        sizes->m_loaded[PART_DATA] += navDatabase->m_3888.m_size;
    if (navDatabase->m_38a8.m_memory)
        sizes->m_loaded[PART_DATA] += navDatabase->m_38a8.m_size;
    navTrace(navInfo, korridorStatistikText);
    navTrace(navInfo, unusedDataText, sizes->m_loaded[PART_DATA], sizes->m_loaded[PART_LOCAL_AREA],
        sizes->m_loaded[PART_UNUSED]);
    navTrace(navInfo, usedText, sizes->m_loaded[PART_USED_BLOCKS], sizes->m_available[PART_USED_BLOCKS],
        sizes->m_loaded[PART_USED_CENTERS], sizes->m_available[PART_USED_CENTERS], sizes->m_loaded[PART_USED_POI],
        sizes->m_available[PART_USED_POI], sizes->m_loaded[PART_USED_REST], sizes->m_available[PART_USED_REST]);
    navTrace(navInfo, korridorText, sizes->m_loaded[PART_LAYER2], sizes->m_available[PART_LAYER2],
        sizes->m_loaded[PART_LAYER4], sizes->m_available[PART_LAYER4], sizes->m_loaded[PART_BLOCKS],
        sizes->m_available[PART_BLOCKS], sizes->m_loaded[PART_CENTERS], sizes->m_available[PART_CENTERS],
        sizes->m_loaded[PART_POI], sizes->m_available[PART_POI], sizes->m_loaded[PART_REST],
        sizes->m_available[PART_REST]);
    navTrace(navInfo, neighbourText, sizes->m_loaded[PART_NEIGHBOUR_LAYER2], sizes->m_available[PART_NEIGHBOUR_LAYER2],
        sizes->m_loaded[PART_NEIGHBOUR_LAYER4], sizes->m_available[PART_NEIGHBOUR_LAYER4]);
    navTrace(navInfo, freeMemoryText, sizes->m_free);
}

inline void rewindToStreet(SCorridorWay *way, int position)
{
    unsigned int link;
    short chunk;
    short next;
    short layer;
    seekWay(way, position);
    layer = -1;
    navTrace(navInfo, currentPosText, getWayIndex(way));
    link = getCurrentLink(way);
    if (link)
        xacGetGroupRange(link >> 16, &chunk, &layer);
    else
        chunk = -1;
    while (findStreet(chunk, 1) && layer == 1) {
        do {
            link = getPreviousLink(way);
            if (link)
                xacGetGroupRange(link >> 16, &next, &layer);
            else
                next = -1;
        } while (next == chunk);
        chunk = next;
    }
    navTrace(navInfo, rewindText, getWayIndex(way));
}

inline unsigned int findRestartLink(SNavWay *source)
{
    unsigned int link;
    short chunk;
    short next;
    short layer = -1;
    SCorridorWay way;
    if (getWayState(source) != 1)
        return 0;
    openWay(&way, source);
    rewindWay(&way);
    link = getNextLink(&way);
    if (link)
        xacGetGroupRange(link >> 16, &chunk, &layer);
    else
        chunk = -1;
    while (findStreet(chunk, 1) && layer == 1) {
        do {
            link = getNextLink(&way);
            if (link)
                xacGetGroupRange(link >> 16, &next, &layer);
            else
                next = -1;
        } while (next == chunk);
        chunk = next;
    }
    return getPreviousLink(&way);
}

inline int isLoadFailed()
{
    if (getLoadError(0))
        return 1;
    return 0;
}

int loadCorridor()
{
    SCorridorWay way;
    SRouteTable route;
    char text[TEXT_SIZE];
    SNavWay *target;
    unsigned int warnings;
    int isValid;
    int firstVirtual;
    unsigned int current;
    int position;
    int error;
    short result;
    int isComplete;
    navTrace(navInfo, loadKorridorText);
    isLongCorridor = 0;
    setCutoffLevel(-1);
    isCorridorForced = 0;
    navCoreLock();
    setDatabaseEvent(EVENT_STARTED);
    target = corridorTarget;
    if (!corridorSource) {
        initWay(&way);
    } else {
        openWay(&way, corridorSource);
        seekWay(&way, corridorPosition - 1);
    }
    navCoreUnlock();
    if (!target) {
        navTrace(xacTraceChannel, noWayText, -1, 2034);
        closeWay(&way);
        return -1;
    }
    warnings = getWayWarnings(&way);
    isValid = NAV_BIT(warnings, 0);
    if (!isValid) {
        navTrace(xacTraceChannel, wayIsInvalidText, -1, 2043);
        closeWay(&way);
        return -1;
    }
    firstVirtual = findFirstVirtual(&way, VIRTUAL_LAYERS);
    if (!NAV_BIT(warnings, 1) & NAV_BIT(firstVirtual, 31))
        return useFirstLayer(&way, target);
    initRouteTable(&route, &navDatabase->m_3868, &navDatabase->m_3888);
    corridorRoute = 0;
    copyWay(&corridorWay, &way);
    corridorRoot = &corridorWay;
    position = getWayPosition(&way);
    if (isLoadFailed())
        goto failed;
    if (isCorridorStopped(STOP_START))
        goto stopped;
    error = waitForDisc(korridorLadenText);
    if (isLoadFailed())
        goto failed;
    if (isCorridorStopped(STOP_START))
        goto stopped;
    if (error)
        goto failed;
    current = getWayWarnings(&way);
    isValid = NAV_BIT(current, 0);
    if (!isValid || (!NAV_BIT(current, 1) & NAV_BIT(firstVirtual, 31))) {
        navTrace(xacTraceChannel, wayChangedText, -1, 2100);
        goto failed;
    }
    beginCorridor();
    navTrace(navInfo, zielfeBisherText, getChunkListText(&navDatabase->m_kept, text, TEXT_SIZE));
    if (navJob.m_scout.m_0[0]) {
        SDestinationList destinations;
        initDestinationList(&destinations, &navJob.m_scout);
        SChunkList *kept = &navDatabase->m_kept;
        initChunkList(kept);
        copyChunkList(kept, &destinations.m_lists[0]);
    } else {
        updateStartChunk();
    }
    navTrace(navInfo, zielfeJetztText, getChunkListText(&navDatabase->m_kept, text, TEXT_SIZE));
    navDatabase->m_flags = 0;
    navDatabase->m_96 = MODE_CORRIDOR;
    corridorLevel = 1;
    result = storeRoute(&route, &way);
    if (isCorridorStopped(STOP_LONG_CORRIDOR))
        goto stopped;
    if (result || getLoadError(0))
        goto failed;
    if (isCorridorStopped(STOP_START))
        goto stopped;
    corridorRoute = &route;
    preloadCorridor(&way);
    result = loadRouteTables(&route);
    if (isCorridorStopped(STOP_LONG_CORRIDOR))
        goto stopped;
    if (result || getLoadError(0))
        goto failed;
    if (isCorridorStopped(STOP_START))
        goto stopped;
    if (isPanicForced) {
        isPanicForced = 0;
        navTrace(xacTraceChannel, panicIsForcedText, -1, 2188);
        goto failed;
    }
    result = collectBlocks(&route);
    if (result || getLoadError(0))
        goto failed;
    if (isCorridorStopped(STOP_START))
        goto stopped;
    printStatistics(&route);
    if (getLoadError(0))
        goto failed;
    if (isCorridorStopped(STOP_START))
        goto stopped;
    prepareCorridorLoading();
    if (getLoadError(0))
        goto failed;
    if (isCorridorStopped(STOP_START))
        goto stopped;
    corridorLevel = 2;
    if (loadCorridorChunks(&route) || getLoadError(0))
        goto failed;
    if (isCorridorStopped(0))
        goto stopped;
    navTrace(navInfo, coexistenceText);
stopped:
    if (corridorLevel > 2) {
        isComplete = 1;
    } else {
        rewindToStreet(&way, position);
        if (getWayIndex(&way) >= 0)
            isComplete = 1;
        else
            isComplete = 0;
    }
    if (isComplete) {
        if (isCorridorStopped(0) && freeForCorridor(4, 2) <= 0 && freeForCorridor(2, 2) <= 0) {
            freeOffRoute(ALL_LEVELS);
            freeForCorridor(1, 2);
        }
        error = storeLowerRoute(&route, target);
        if (error || getLoadError(0))
            goto failed;
        corridorRoute = (SRouteTable *)error;
        closeRouteTable(&route);
        navDatabase->m_96 = MODE_LOADING;
        if (!isCorridorStopped(0)) {
            setCorridorState(2);
            setDatabaseEvent(EVENT_LOADED);
        }
    } else {
        corridorRoute = 0;
        closeRouteTable(&route);
        navTrace(navInfo, loadingStoppedText);
        clearWay(target, 0);
        navDatabase->m_96 = MODE_LOADING;
    }
    if (NAV_BIT(memoryStatus, 8)) {
        setCorridorState(2);
        if (isComplete)
            restartLink = findRestartLink(target);
    }
    endCorridor();
    closeWay(&way);
    return 0;
failed:
    corridorRoute = 0;
    corridorLevel = 4;
    isLoadStopped = 0;
    if (getLoadError(0))
        navTrace(navInfo, loadKorridorCanceledText);
    else
        navTrace(xacTraceChannel, loadKorridorFailedText, -1, 2461);
    navDatabase->m_96 = MODE_LOADING;
    lockNdl(corridorLock);
    unlinkBlock(&navDatabase->m_3868);
    unlinkBlock(&navDatabase->m_3888);
    unlinkBlock(&navDatabase->m_38a8);
    unlockNdl(corridorLock, 2470);
    endCorridor();
    closeWay(&way);
    int failure = getLoadError(0);
    if (failure)
        return failure;
    dumpMemory(vorPanikRoutineText);
    navTrace(navInfo, panikRoutineFreeText);
    requestMemory(panikRoutineKorridorText, PANIC_SIZE);
    printMemoryStatus(nachPanikRoutineText);
    return getLoadError(PANIC_ERROR);
}
