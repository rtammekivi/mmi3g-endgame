/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin */
#include "dbmMemory.h"
#include "../xaclib/xacEndian.h"

enum {
    LAYER_BLOCK = 44,
    LAYERS_BLOCK = 45,
    BLOCK_TRAILER = 20,
    START_FAILED = -2,
    FULL_LAYERS = 0x13fe,
    LAYER_COUNT = 4,
    FILE_NAME_SIZE = 24,
    JOB_CONFIRMED = 2
};

enum EChunkPart {
    PART_STREETS = 14,
    PART_POIS = 16,
    PART_PAGES = 32,
    PART_NAMES = 64,
    PART_CENTERS = 128,
    PART_CITY_CENTERS = 256,
    PART_HOUSE_NUMBERS = 512,
    PART_POI_CATEGORIES = 4096
};

struct SBlockHeader {
    char m_0[16];
    unsigned int m_size;
    char m_20[32];
    short m_id;
};

inline unsigned int swapLong(unsigned int value)
{
    unsigned int swapped;
    __asm__("swap.b %0, %0" : "=r"(swapped) : "0"(value));
    __asm__("swap.w %0, %0" : "=r"(swapped) : "0"(swapped));
    __asm__("swap.b %0, %0" : "=r"(swapped) : "0"(swapped));
    return swapped;
}

void lockNdl(const char *name) __asm__("FUN_08ea3cac");
void unlockNdl(const char *name, int line) __asm__("FUN_08ea3d14");
int getScoutKind() __asm__("FUN_08eac484");
int printText(char *text, int size, const char *format, ...) __asm__("FUN_08e85840");
int addViews(unsigned int views, unsigned short *current) __asm__("FUN_08ead4b0");
void xacGetGroupBlock(int chunk, int layer, short *first, short *count) __asm__("FUN_08ea4090");
int traceLevel(int kind) __asm__("FUN_08e854cc");
const char *getChunkName(int chunk) __asm__("FUN_08eb5ba4");
int getRequestedPartNumber() __asm__("FUN_08ead800");
int hasPartNumber(int chunk, int number) __asm__("FUN_08f4a8fc");
char *readFilePart(SMemoryBlock *block, const char *name, int offset, int size) __asm__("FUN_08ec0780");
int getLoadError(int error) __asm__("FUN_08ebdc9c");
int distributeBlock(int parts, SMemoryBlock *block, int size, int group, int chunk, int layer)
    __asm__("FUN_08eb9ec0");
void unloadRecord(int *parts, unsigned int mask, SXacRecord *record, int chunk, short layer) __asm__("FUN_08eb625c");
int loadPart(int chunk, int layer, int start, int isCollecting, int offset, int size) __asm__("FUN_08eb5c5c");
void installBlocks(int chunk) __asm__("FUN_08eb5e74");
int getPartSize(int parts, int mask, const SXacRecord *record) __asm__("FUN_08eb6078");
int getLoadedSize(int chunk, short layer, int parts) __asm__("FUN_08eb609c");
int unloadChunkParts(int chunk, short layer, int parts) __asm__("FUN_08eb631c");

extern int partEnd __asm__("d_09d23068");
extern const char installBlocksLock[] __asm__("d_0988f0b4");

extern const char loadOnePartSomePartsText[] __asm__("s_0988e5a0");
extern const char memblkXacFileIsNotText[] __asm__("s_0988e5e0");
extern const char xacText[] __asm__("s_0988e65c");
extern const char dbmLoadOnePartStrippedText[] __asm__("s_0988e66c");
extern const char xacText2[] __asm__("s_0988e6ac");
extern const char sText[] __asm__("s_0988e6a8");
extern const char loadingPartFromFileCanceledText[] __asm__("s_0988e6c0");
extern const char couldNotLoadPartFromText[] __asm__("s_0988e6f0");
extern const char couldNotLoadPartFromText2[] __asm__("s_0988e77c");
extern const char preemptiveDistributeXacFileFeText[] __asm__("s_0988e7ac");
extern const char illegalBlockNumOutOfText[] __asm__("s_0988e894");
extern const char errorInBlockDataText[] __asm__("s_0988e918");
extern const char konsistenzFehlerFeLayerAdrText[] __asm__("s_0988e98c");
extern const char illegalFeNumText[] __asm__("s_0988ea18");
extern const char illegalLayerNumText[] __asm__("s_0988ea88");
extern const char couldNotDeleteAllPartsText[] __asm__("s_0988ec10");

int loadPart(int chunk, int layer, int start, int isCollecting, int offset, int size)
{
    char name[FILE_NAME_SIZE];
    if (start == START_FAILED) {
        if (offset < 0)
            navTrace(navInfo, loadOnePartSomePartsText);
        return START_FAILED;
    }
    if (isCollecting) {
        if (start < 0)
            start = offset;
        partEnd = offset + size;
        return start;
    }
    if (size <= 0)
        return start;
    if (start >= 0) {
        SMemoryBlock *block = &navDatabase->m_transfer;
        if (block->m_memory) {
            navTrace(xacTraceChannel, memblkXacFileIsNotText, -1, 573);
            unlinkBlock(block);
        }
        printText(name, sizeof(name), xacText, xacHeader->m_name, getChunkName(chunk), layer);
        if (layer == 1) {
            int number = getRequestedPartNumber();
            if (hasPartNumber(chunk, number) > 0) {
                navTrace(navInfo, dbmLoadOnePartStrippedText, getChunkName(chunk), chunk, number);
                printText(name, sizeof(name), xacText2, xacHeader->m_name, getChunkName(chunk), layer, sText);
            }
        }
        char *data = readFilePart(block, name, start, partEnd - start);
        if (!data) {
            if (getLoadError(0))
                navTrace(navInfo, loadingPartFromFileCanceledText, start, partEnd, name);
            else if (navDatabase->m_96 == JOB_CONFIRMED)
                XAC_TRACE(couldNotLoadPartFromText, -1, 603, start, partEnd, name);
            else
                navTrace(navInfo, couldNotLoadPartFromText2, start, partEnd, name);
            return START_FAILED;
        }
        int error = distributeBlock(FULL_LAYERS, block, data - block->m_memory, -1, chunk, layer);
        if (error) {
            XAC_TRACE(preemptiveDistributeXacFileFeText, error, 615, chunk, layer);
            return START_FAILED;
        }
    }
    return -1;
}

void installBlocks(int chunk)
{
    unsigned short count;
    unsigned short first;
    short layer;
    unsigned short id;
    char *end;
    int views = getScoutKind();
    char *block = (char *)xacChunks[chunk].m_records[XAC_STREET].m_data;
    if (block) {
        lockNdl(installBlocksLock);
        dropChecksum(&navDatabase->m_restart);
        end = block + xacChunks[chunk].m_records[XAC_STREET].m_size;
        layer = 1;
        if (xacChunks[chunk].m_records[XAC_STREET].m_kind == LAYER_BLOCK)
            layer = xacChunks[chunk].m_records[XAC_STREET].m_part;
        xacGetGroupBlock(chunk, layer, (short *)&count, (short *)&first);
        while (block < end) {
            const SBlockHeader *header = (const SBlockHeader *)block;
            id = xacSwap16(header->m_id);
            int size = swapLong(header->m_size) + BLOCK_TRAILER;
            if (id < first || id >= first + count) {
                XAC_TRACE(illegalBlockNumOutOfText, -1, 831, id, first, first + count);
            } else {
                xacBlocks[id].m_data = (int)block;
                addViews(views, &xacBlocks[id].m_id);
            }
            block += size;
            if (block > end)
                navTrace(xacTraceChannel, errorInBlockDataText, -1, 845);
        }
        restoreChecksum(&navDatabase->m_restart);
        unlockNdl(installBlocksLock, 850);
    }
    if (traceLevel(6) > 1) {
        block = (char *)xacChunks[chunk].m_records[XAC_STREET].m_data;
        end = 0;
        if (block)
            end = block + xacChunks[chunk].m_records[XAC_STREET].m_size;
        for (layer = 1; layer <= LAYER_COUNT; layer++) {
            xacGetGroupBlock(chunk, layer, (short *)&count, (short *)&first);
            for (id = first; id < first + count; id++) {
                const SXacBlock *entry = (const SXacBlock *)(id * sizeof(SXacBlock) + (unsigned int)xacBlocks);
                if (entry->m_data && ((char *)entry->m_data < block || (char *)entry->m_data >= end))
                    XAC_TRACE(konsistenzFehlerFeLayerAdrText, -1, 882, chunk, layer, entry->m_data);
            }
        }
    }
}

int getPartSize(int parts, int mask, const SXacRecord *record)
{
    if (parts & mask) {
        if (record) {
            if (record->m_memory)
                return record->m_size;
        }
    }
    return 0;
}

int getLoadedSize(int chunk, short layer, int parts)
{
    if (chunk < 0 || getDatabaseChunkCount() <= chunk) {
        XAC_TRACE(illegalFeNumText, -1, 916, chunk);
        return 0;
    }
    if (layer < 1 || layer > LAYER_COUNT) {
        XAC_TRACE(illegalLayerNumText, -1, 921, layer);
        return 0;
    }
    int size;
    if (xacChunks[chunk].m_records[XAC_STREET].m_kind == LAYER_BLOCK && xacChunks[chunk].m_records[XAC_STREET].m_part == layer)
        size = getPartSize(parts, PART_STREETS, &xacChunks[chunk].m_records[XAC_STREET]);
    else if (__builtin_expect(xacChunks[chunk].m_records[XAC_STREET].m_kind == LAYERS_BLOCK && layer == 1, 0))
        size = getPartSize(parts, PART_STREETS, &xacChunks[chunk].m_records[XAC_STREET]);
    else
        size = getPartSize(parts, PART_STREETS, 0);
    if (xacChunks[chunk].m_records[XAC_NAME].m_part == layer)
        size += getPartSize(parts, PART_NAMES, &xacChunks[chunk].m_records[XAC_NAME]);
    else
        size += getPartSize(parts, PART_NAMES, 0);
    if (xacChunks[chunk].m_records[XAC_PAGE].m_part == layer)
        size += getPartSize(parts, PART_PAGES, &xacChunks[chunk].m_records[XAC_PAGE]);
    else
        size += getPartSize(parts, PART_PAGES, 0);
    if (layer == 1) {
        const SXacChunk *entry = &xacChunks[(short)chunk];
        size += getPartSize(parts, PART_CENTERS, &entry->m_records[XAC_CENTER]);
        size += getPartSize(parts, PART_CITY_CENTERS, &entry->m_records[XAC_CITY_CENTER]);
        size += getPartSize(parts, PART_HOUSE_NUMBERS, &entry->m_records[XAC_HOUSE_NUMBER]);
        size += getPartSize(parts, PART_POIS, &entry->m_records[XAC_POI]);
        size += getPartSize(parts, PART_POI_CATEGORIES, &entry->m_records[XAC_POI_CATEGORY]);
    }
    return size;
}

int unloadChunkParts(int chunk, short layer, int parts)
{
    if (chunk < 0 || getDatabaseChunkCount() <= chunk) {
        XAC_TRACE(illegalFeNumText, -1, 1033, chunk);
        return -1;
    }
    if (layer < 1 || layer > LAYER_COUNT) {
        XAC_TRACE(illegalLayerNumText, -1, 1038, layer);
        return -1;
    }
    if (xacChunks[chunk].m_records[XAC_STREET].m_kind == LAYER_BLOCK && xacChunks[chunk].m_records[XAC_STREET].m_part == layer)
        unloadRecord(&parts, PART_STREETS, &xacChunks[chunk].m_records[XAC_STREET], chunk, layer);
    else if (__builtin_expect(xacChunks[chunk].m_records[XAC_STREET].m_kind == LAYERS_BLOCK && layer == 1, 0))
        unloadRecord(&parts, PART_STREETS, &xacChunks[chunk].m_records[XAC_STREET], chunk, layer);
    else
        unloadRecord(&parts, PART_STREETS, 0, chunk, layer);
    if (xacChunks[chunk].m_records[XAC_NAME].m_part == layer)
        unloadRecord(&parts, PART_NAMES, &xacChunks[chunk].m_records[XAC_NAME], chunk, layer);
    else
        unloadRecord(&parts, PART_NAMES, 0, chunk, layer);
    if (xacChunks[chunk].m_records[XAC_PAGE].m_part == layer)
        unloadRecord(&parts, PART_PAGES, &xacChunks[chunk].m_records[XAC_PAGE], chunk, layer);
    else
        unloadRecord(&parts, PART_PAGES, 0, chunk, layer);
    if (layer == 1) {
        unloadRecord(&parts, PART_CENTERS, &xacChunks[(short)chunk].m_records[XAC_CENTER], chunk, layer);
        unloadRecord(&parts, PART_CITY_CENTERS, &xacChunks[(short)chunk].m_records[XAC_CITY_CENTER], chunk, layer);
        unloadRecord(&parts, PART_HOUSE_NUMBERS, &xacChunks[(short)chunk].m_records[XAC_HOUSE_NUMBER], chunk, layer);
        unloadRecord(&parts, PART_POIS, &xacChunks[(short)chunk].m_records[XAC_POI], chunk, layer);
        unloadRecord(&parts, PART_POI_CATEGORIES, &xacChunks[(short)chunk].m_records[XAC_POI_CATEGORY], chunk, layer);
    }
    if (parts) {
        XAC_TRACE(couldNotDeleteAllPartsText, -1, 1100, parts);
        return -1;
    }
    return 0;
}
