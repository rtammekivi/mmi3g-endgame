/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin */
#include "dbmMemory.h"

enum {
    PART_STREETS = 2,
    PART_NAMES = 4,
    PART_PAGES = 8,
    PART_POIS = 16,
    PART_HEAD = 64,
    PART_CENTERS = 128,
    PART_CITY_CENTERS = 256,
    PART_HOUSE_NUMBERS = 512,
    PART_POI_CATEGORIES = 4096,
    PART_FIRST_FILE = 82,
    PART_STANDARD = 0x1380,
    PART_CHUNK = 0x13d8,
    PART_ALL = 0x13fe
};

enum { LAYER_COUNT = 4, FIRST_LAYER = 1, FILE_NAME_SIZE = 24, TRACE_LOADING = 6, MODE_NORMAL = 2 };

int checkLoadRequest(int group, int chunk, int layer, int parts) __asm__("FUN_08ebd674");
int getLoadedLayers(int group, int chunk, int layer) __asm__("FUN_08ebd3ec");
int isDiscSet() __asm__("FUN_08eb3b9c");
int isStandardMounted() __asm__("FUN_08eadcc4");
int isChunkComplete(int chunk) __asm__("FUN_08ead660");
int getPartNumber() __asm__("FUN_08ead768");
int hasPartNumber(int chunk, int number) __asm__("FUN_08f4a8fc");
int selectPartNumber(int chunk) __asm__("FUN_08ead574");
void requestPartNumber(int number) __asm__("FUN_08ead818");
int waitForDisc(const char *name) __asm__("FUN_08ec1580");
int getLoadError(int error) __asm__("FUN_08ebdc9c");
int lockPartNumber() __asm__("FUN_08ead8e4");
void releasePartNumber() __asm__("FUN_08ead938");
int traceLevel(int kind) __asm__("FUN_08e854cc");
const char *getChunkName(int chunk) __asm__("FUN_08eb5ba4") __attribute__((pure));
int printText(char *text, int size, const char *format, ...) __asm__("FUN_08e85840");
void printMemoryStatus(const char *text) __asm__("FUN_08eb7dbc");
int loadXacFile(int parts, const char *file, int group, int chunk, int layer) __asm__("FUN_08ec15e0");
void setDatabaseEvent(int event) __asm__("FUN_08ec0ad8");
int loadPart(int chunk, int layer, int start, unsigned int parts, int offset, int size) __asm__("FUN_08eb5c5c");
int loadLayers(int chunk, int layer, unsigned int required, unsigned int optional) __asm__("FUN_08eb6678");

extern const char text1sXacText[] __asm__("s_0988ee90");
extern const char vorLoad1sText[] __asm__("s_0988eea0");
extern const char nachLoad1sText[] __asm__("s_0988eeac");
extern const char loadLayerFeLayerTeileText[] __asm__("s_0988eca0");
extern const char illegalFeNumText[] __asm__("s_0988ea18");
extern const char illegalLayerNumText[] __asm__("s_0988ea88");
extern const char loadLayerDataAlreadyLoadedText[] __asm__("s_0988ecd4");
extern const char isLoadedFailedText[] __asm__("s_0988ecf8");
extern const char acdbmLoadLayerSetDbText[] __asm__("s_0988ed6c");
extern const char actuallyLoadingFeTeileText[] __asm__("s_0988eda0");
extern const char loadXACFileText[] __asm__("s_0988edc8");
extern const char acdbmLoadLayerWaitForText[] __asm__("s_0988edd8");
extern const char acdbmLoadLayerErrorInText[] __asm__("s_0988ee04");
extern const char unexpectedLayerText[] __asm__("s_0988eebc");
extern const char notAllOptionalPartsLoadedText[] __asm__("s_0988ef2c");
extern const char notAllRequestedPartsLoadedText[] __asm__("s_0988ef78");
extern const char notAllRequestedPartsLoadedText2[] __asm__("s_0988f024");

static inline int loadFirstFile(int chunk, int layer, unsigned int parts)
{
    int level = traceLevel(TRACE_LOADING);
    if (!(~getLoadedLayers(-1, chunk, FIRST_LAYER) & parts & PART_FIRST_FILE))
        return 0;
    char name[FILE_NAME_SIZE];
    printText(name, sizeof(name), text1sXacText, xacHeader->m_name, getChunkName(chunk));
    if (level > 2)
        printMemoryStatus(vorLoad1sText);
    int error = loadXacFile(PART_CHUNK, name, -1, chunk, layer);
    if (level > 2)
        printMemoryStatus(nachLoad1sText);
    return error;
}

int loadLayers(int chunk, int layer, unsigned int required, unsigned int optional)
{
    unsigned int offset;
    int headSize;
    unsigned int requested = required;
    navTrace(*(const CNavTraceChannel *)0, loadLayerFeLayerTeileText, chunk, layer, required, optional);
    if (!isXacLoaded)
        return -1;
    if (chunk < 0 || xacHeader->m_chunkCount <= chunk) {
        XAC_TRACE(illegalFeNumText, -1, 175, chunk);
        return -1;
    }
    if ((unsigned short)(layer - 1) >= LAYER_COUNT) {
        XAC_TRACE(illegalLayerNumText, -1, 180, layer);
        return -1;
    }
    required &= PART_ALL;
    optional &= PART_ALL;
    int isLoaded = checkLoadRequest(-1, chunk, layer, required);
    if (isLoaded > 0) {
        navTrace(*(const CNavTraceChannel *)0, loadLayerDataAlreadyLoadedText);
        return 0;
    }
    if (isLoaded < 0) {
        navTrace(xacTraceChannel, isLoadedFailedText, -1, 202);
        return -1;
    }
    if (isDiscSet() && layer == FIRST_LAYER
        && ((required & PART_STANDARD) || (isStandardMounted() && isChunkComplete(chunk)))) {
        int number = getPartNumber();
        number = hasPartNumber(chunk, number) > 0 ? selectPartNumber(chunk) : number;
        navTrace(navInfo, acdbmLoadLayerSetDbText, number);
        requestPartNumber(number);
    }
    required |= optional;
    required &= ~getLoadedLayers(-1, chunk, layer);
    navTrace(*(const CNavTraceChannel *)0, actuallyLoadingFeTeileText, chunk, required);
    int error = waitForDisc(loadXACFileText);
    if (error) {
        if (getLoadError(0)) {
            navTrace(navInfo, acdbmLoadLayerWaitForText);
            return error;
        }
        navTrace(xacTraceChannel, acdbmLoadLayerErrorInText, error, 331);
        return error;
    }
    int number = lockPartNumber();
    if (layer == FIRST_LAYER && hasPartNumber(chunk, number) > 0) {
        short result = loadFirstFile(chunk, layer, required);
        releasePartNumber();
        return result;
    }
    SXacChunk *entry = (SXacChunk *)((short)chunk * (short)sizeof(SXacChunk) + (char *)xacChunks);
    if (layer == FIRST_LAYER && !entry->m_isSecondLoaded)
        setDatabaseEvent(1);
    int start = -1;
    if (layer != FIRST_LAYER) {
        navTrace(xacTraceChannel, unexpectedLayerText, -1, 401);
        releasePartNumber();
        return -1;
    }
    offset = entry->m_28;
    int firstSize = entry->m_firstLayerSize;
    unsigned int headOffset = entry->m_partRanges[0].m_offset;
    headSize = entry->m_partRanges[0].m_size;
    if (headOffset <= offset)
        start = loadPart(chunk, 1, -1, required & PART_HEAD, headOffset, headSize);
    if (NAV_BIT(required, 1) || !(required & (PART_NAMES | PART_PAGES)))
        start = loadPart(chunk, 1, start, required & PART_STREETS, entry->m_28, entry->m_sizes[0].m_minimum);
    if (NAV_BIT(required, 2) || !NAV_BIT(required, 3))
        start = loadPart(chunk, 1, start, required & PART_NAMES, entry->m_28, entry->m_sizes[0].m_normal);
    start = loadPart(chunk, 1, start, required & PART_PAGES, offset, firstSize);
    if (offset < headOffset)
        start = loadPart(chunk, 1, start, required & PART_HEAD, headOffset, headSize);
    start = loadPart(chunk, 1, start, required & PART_CENTERS, entry->m_partRanges[1].m_offset, entry->m_partRanges[1].m_size);
    start = loadPart(chunk, 1, start, required & PART_CITY_CENTERS, entry->m_partRanges[2].m_offset,
        entry->m_partRanges[2].m_size);
    start = loadPart(chunk, 1, start, required & PART_HOUSE_NUMBERS, entry->m_partRanges[3].m_offset,
        entry->m_partRanges[3].m_size);
    start = loadPart(chunk, 1, start, required & PART_POI_CATEGORIES, entry->m_partRanges[4].m_offset,
        entry->m_partRanges[4].m_size);
    start = loadPart(chunk, 1, start, required & PART_POIS, entry->m_partRanges[5].m_offset, entry->m_partRanges[5].m_size);
    int end = -1;
    loadPart(chunk, 1, start, 0, end, end == -1);
    if (checkLoadRequest(-1, chunk, FIRST_LAYER, required) != 1) {
        int result;
        if (checkLoadRequest(-1, chunk, FIRST_LAYER, requested) == 1) {
            result = 0;
            navTrace(navInfo, notAllOptionalPartsLoadedText, optional, chunk, layer, getLoadedLayers(-1, chunk, FIRST_LAYER));
        } else if (navDatabase->m_96 == MODE_NORMAL && !getLoadError(0)) {
            result = -1;
            XAC_TRACE(notAllRequestedPartsLoadedText, -1, 490, required, chunk, layer, getLoadedLayers(-1, chunk, FIRST_LAYER));
        } else {
            result = -1;
            navTrace(navInfo, notAllRequestedPartsLoadedText2, required, chunk, layer, getLoadedLayers(-1, chunk, FIRST_LAYER));
        }
        releasePartNumber();
        return result;
    }
    releasePartNumber();
    return 0;
}
