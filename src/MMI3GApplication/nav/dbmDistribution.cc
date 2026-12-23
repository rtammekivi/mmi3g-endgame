/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin */
/* asmtree-syms: strncmp=0x0804b0cc memcmp=0x0804b44c memset=0x0804b7cc */
#include "dbmMemory.h"

enum { MAX_OVERVIEWS = 4, FORMAT_ERROR = 3, STREET_RECORD = 44, CORRIDOR_RECORD = 45, NAME_RECORD = 46, HEAD_SIZE = 20, MIN_NAMES = 140, FULL_CHUNK = 82, MAX_GROUPS = 128 };

struct SDistribution {
    short m_chunk;
    short m_layer;
    short m_group;
    short m_6;
    int m_isProtected;
    int m_parts;
    SXacLayerRange *m_range;
    SXacPlaces *m_places;
};

void lockNdl(const char *name) __asm__("FUN_08ea3cac");
void unlockNdl(const char *name, int line) __asm__("FUN_08ea3d14");
void separateHead(SMemoryBlock *block, SMemoryBlock *head, int offset, int size) __asm__("FUN_08eaed40");
void setBlockId(SMemoryBlock *block, int kind, short id, short part) __asm__("FUN_08eae508");
void invalidateTables() __asm__("FUN_08ea476c");
int isLocationTableLoaded(unsigned char country, unsigned char table) __asm__("FUN_08ea4518");
int isPositionTableLoaded(unsigned char country, unsigned char table) __asm__("FUN_08ea4548");
int isBorderTableLoaded(unsigned char country, unsigned char table) __asm__("FUN_08ea4578");
int getMountedPartNumber() __asm__("FUN_08ead7ac");
int hasPartNumber(short chunk, int number) __asm__("FUN_08f4a8fc");
int getLoadedLayers(int parts, int chunk, int layer) __asm__("FUN_08ebd3ec");
int skipBlock(SDistribution *distribution, SMemoryBlock *source, int *size) __asm__("FUN_08eb8778");
int distributeParts(SDistribution *distribution, SMemoryBlock *source, int isLast) __asm__("FUN_08eb9bfc");
int finishDistribution(SDistribution *distribution, SMemoryBlock *source) __asm__("FUN_08eb9e6c");
STableMemory *getTableMemory() __asm__("FUN_08eaa8ec");
SMemoryBlock *getBorderTables() __asm__("FUN_08eaa930");
SMemoryBlock *getBorderTable(int index) __asm__("FUN_08eaa958");
SMemoryBlock *getPositionTables() __asm__("FUN_08eaa99c");
SMemoryBlock *getPositionTable(int index) __asm__("FUN_08eaa9c4");
SMemoryBlock *getLocationTables() __asm__("FUN_08eaaa08");
SMemoryBlock *getLocationTable(int index) __asm__("FUN_08eaaa30");
int findFreeBlock(const SMemoryBlock *blocks, unsigned int count) __asm__("FUN_08eaa40c");
int isOverviewLoaded(const SMemoryBlock *blocks, const SMemoryBlock *source, int size) __asm__("FUN_08eaa450");
int isChunkProtected(short chunk) __asm__("FUN_08eb86e8");
int storeBlock(SMemoryBlock *block, SMemoryBlock *source, int size) __asm__("FUN_08eb87c4");
int distributeRecord(SDistribution *distribution, SMemoryBlock *source, int *size, SMemoryBlock *block, int flags) __asm__("FUN_08eb87f4");
int distributeStreets(SDistribution *distribution, SMemoryBlock *source, int *size) __asm__("FUN_08eb8998");
int distributeNames(SDistribution *distribution, SMemoryBlock *source, int *size) __asm__("FUN_08eb8c80");
void lockStartChunk(int chunk) __asm__("FUN_08eb86b8");
void stopCorridor(SMemoryBlock *block) __asm__("FUN_08ec7908");
void setDatabaseEvent(int event) __asm__("FUN_08ec0ad8");
void installBlocks(int chunk) __asm__("FUN_08eb5e74");
int xacReadLong(const char *data) __asm__("FUN_08277f0a");
int startBlock(SDistribution *distribution, SMemoryBlock *source, int *size) __asm__("FUN_08eb88b0");
int distributePage(SDistribution *distribution, SMemoryBlock *source, int *size) __asm__("FUN_08eb8f78");
int distributeLocations(SDistribution *distribution, SMemoryBlock *source, int *size) __asm__("FUN_08eb9210");
int distributePositions(SDistribution *distribution, SMemoryBlock *source, int *size) __asm__("FUN_08eb9348");
int distributeBorders(SDistribution *distribution, SMemoryBlock *source, int *size) __asm__("FUN_08eb9480");
int distributeOverview(SDistribution *distribution, SMemoryBlock *source, int *size) __asm__("FUN_08eb95ac");
int distributeCenters(SDistribution *distribution, SMemoryBlock *source, int *size) __asm__("FUN_08eb96a0");
int distributeExternalPoi(SDistribution *distribution, SMemoryBlock *source, int *size) __asm__("FUN_08eb97f0");
int distributeHeader(SDistribution *distribution, SMemoryBlock *source, int *size) __asm__("FUN_08eb9930");
int startDistribution(SDistribution *distribution, int parts, short group, short chunk, short layer) __asm__("FUN_08eb9b24");
int distributeBlock(int parts, SMemoryBlock *source, int size, short group, short chunk, short layer) __asm__("FUN_08eb9ec0");
extern "C" int strncmp(const char *left, const char *right, unsigned int size);
extern "C" int memcmp(const void *left, const void *right, unsigned int size);
extern "C" void *memset(void *target, int value, unsigned int size);

extern const CNavTraceChannel navWarning __asm__("d_09a5be48");
extern const char locationsLock[] __asm__("d_09891008");
extern const char positionsLock[] __asm__("d_09891020");
extern const char bordersLock[] __asm__("d_09891038");
extern const char headerLock[] __asm__("d_09891054");
extern const char startChunkLock[] __asm__("d_09890ff0");
extern const char distributeLock[] __asm__("d_09891090");

struct SChunkHandler {
    const char *m_name;
    int (*m_distribute)(SDistribution *distribution, SMemoryBlock *source, int *size);
    int m_parts;
};

typedef int (*DistributionCallback)(int context, short chunk, short layer, int parts);

extern const SChunkHandler chunkHandlers[] __asm__("d_09890d08");
extern const SChunkHandler chunkHandlersEnd[] __asm__("d_09890fa8");
extern int filterContext __asm__("d_09a5be70");
extern DistributionCallback distributionFilter __asm__("d_09a5be74");
extern int listenerContext __asm__("d_09a5be68");
extern DistributionCallback distributionListener __asm__("d_09a5be6c");
extern const CNavTraceChannel navError __asm__("d_09a5be58");

extern const char acdbmGetFreeMemoryBlockText[] __asm__("s_098854c4");
extern const char dbmIsGlobalChunkLoadedText[] __asm__("s_098854f4");
extern const char invalidFileFormatText[] __asm__("s_09890438");
extern const char getSizeOfAllFollowingText[] __asm__("s_098904b8");
extern const char vEKTORBLOCKText[] __asm__("s_0988ff48");
extern const char endNonlocalDbmLockWgText[] __asm__("s_098905d4");
extern const char incompleteBlocksInXACFileText[] __asm__("s_09890550");
extern const char sizeOfZfnInFeText[] __asm__("s_09890618");
extern const char feBlkLayerAndZfnText[] __asm__("s_098906b0");
extern const char distTMCLOCCcLtnAlreadyText[] __asm__("s_09890744");
extern const char tltNoMemoryBlockAvailableText[] __asm__("s_09890770");
extern const char distTMCXYCcLtnAlreadyText[] __asm__("s_098907f8");
extern const char tltXyNoMemoryBlockText[] __asm__("s_09890824");
extern const char distTMCBRCcLtnAlreadyText[] __asm__("s_098908ac");
extern const char tltBrNoMemoryBlockText[] __asm__("s_098908d8");
extern const char overviewTltNoMemoryBlockText[] __asm__("s_09890960");
extern const char tltCaNoMemoryBlockText[] __asm__("s_098909f0");
extern const char fatalErrorDistIsNULLText[] __asm__("s_09890a78");
extern const char fatalErrorXacFileIsText[] __asm__("s_09890af8");
extern const char fatalErrorInFileFormatText[] __asm__("s_09890b7c");
extern const char invalidFileFormatPointerOutText[] __asm__("s_09890c2c");
extern const char invalidFileFormatSizeLONGText[] __asm__("s_09890c00");
extern const char distributeXACFileErrorOnText[] __asm__("s_09890c74");
extern const char distributeXACFileUnbekannterChunkText[] __asm__("s_09890cb8");

int findFreeBlock(const SMemoryBlock *blocks, unsigned int count)
{
    if (!blocks) {
        navTrace(navWarning, acdbmGetFreeMemoryBlockText);
        return -1;
    }
    for (unsigned int i = 0; i < count; i++) {
        if (!blocks[i].m_memory)
            return i;
    }
    return -1;
}

inline int isUsed(const SMemoryBlock *block)
{
    if (block->m_memory)
        return 1;
    return 0;
}

int isOverviewLoaded(const SMemoryBlock *blocks, const SMemoryBlock *source, int size)
{
    int count = 0;
    if (__builtin_expect(!blocks || !source, 0)) {
        navTrace(navWarning, dbmIsGlobalChunkLoadedText, blocks, source);
        return 0;
    }
    const SMemoryBlock *block = blocks;
    while (isUsed(block)) {
        if (block->m_size == size && !memcmp(block->m_memory, source->m_memory, size))
            return 1;
        if (count <= 2) {
            count++;
            block++;
        } else {
            return 0;
        }
    }
    return 0;
}

STableMemory *getTableMemory()
{
    SMemoryArea area;
    STableMemory *tables = 0;
    if (!getMemoryArea(1, &area) && area.m_first && area.m_first->m_data)
        tables = (STableMemory *)navDatabase->m_3808.m_data;
    return tables;
}

SMemoryBlock *getBorderTables()
{
    SMemoryBlock *tables = 0;
    STableMemory *memory = getTableMemory();
    if (memory)
        tables = memory->m_borders;
    return tables;
}

SMemoryBlock *getBorderTable(int index)
{
    SMemoryBlock *table = 0;
    SMemoryBlock *tables = getBorderTables();
    if (__builtin_expect(tables && index >= 0, 1) && index < MAX_TABLES)
        table = &tables[index];
    return table;
}

SMemoryBlock *getPositionTables()
{
    SMemoryBlock *tables = 0;
    STableMemory *memory = getTableMemory();
    if (memory)
        tables = memory->m_positions;
    return tables;
}

SMemoryBlock *getPositionTable(int index)
{
    SMemoryBlock *table = 0;
    SMemoryBlock *tables = getPositionTables();
    if (__builtin_expect(tables && index >= 0, 1) && index < MAX_TABLES)
        table = &tables[index];
    return table;
}

SMemoryBlock *getLocationTables()
{
    SMemoryBlock *tables = 0;
    STableMemory *memory = getTableMemory();
    if (memory)
        tables = memory->m_locations;
    return tables;
}

SMemoryBlock *getLocationTable(int index)
{
    SMemoryBlock *table = 0;
    SMemoryBlock *tables = getLocationTables();
    if (__builtin_expect(tables && index >= 0, 1) && index < MAX_TABLES)
        table = &tables[index];
    return table;
}

int isChunkProtected(short chunk)
{
    if (chunk >= 0 && xacHeader->m_chunkCount > chunk
        && (navJob.m_chunk == chunk || isChunkListed(&navDatabase->m_kept, chunk))) {
        int layers = getLoadedLayers(-1, chunk, 1);
        if (hasPartNumber(chunk, getMountedPartNumber()) > 0 && (layers & FULL_CHUNK) == FULL_CHUNK)
            return 1;
    }
    return 0;
}

int distributeRecord(SDistribution *distribution, SMemoryBlock *source, int *size, SMemoryBlock *block, int flags)
{
    if (NAV_BIT(flags, 0) && distribution->m_layer != 1)
        return 0;
    if (NAV_BIT(flags, 1) && !distribution->m_range) {
        XAC_TRACE(invalidFileFormatText, -1, 366, 6);
        return FORMAT_ERROR;
    }
    if (NAV_BIT(flags, 6) && !distribution->m_places) {
        XAC_TRACE(invalidFileFormatText, -1, 373, 7);
        return FORMAT_ERROR;
    }
    if (NAV_BIT(flags, 7) && distribution->m_isProtected > 1)
        return skipBlock(distribution, source, size);
    return storeBlock(block, source, *size);
}

int startBlock(SDistribution *distribution, SMemoryBlock *source, int *size)
{
    const char *data = source->m_memory;
    distribution->m_range = 0;
    distribution->m_places = 0;
    distribution->m_chunk = data[22] << 8 | (unsigned char)data[23];
    if (*size > 27U) {
        distribution->m_layer = data[24] << 8 | (unsigned char)data[25];
        distribution->m_group = data[26] << 8 | (unsigned char)data[27];
    }
    if (distribution->m_chunk >= 0 && distribution->m_chunk < xacHeader->m_chunkCount && distribution->m_layer > 0
        && distribution->m_layer <= 4)
        distribution->m_range = &xacChunks[distribution->m_chunk].m_ranges[distribution->m_layer];
    if (distribution->m_group >= 0 && distribution->m_group < MAX_GROUPS)
        distribution->m_places = &xacHeader->m_places[distribution->m_group];
    distribution->m_isProtected = isChunkProtected(distribution->m_chunk);
    return skipBlock(distribution, source, size);
}

inline int getPart(const SMemoryBlock *block)
{
    return block->m_part;
}

inline int getVectorSize(const SMemoryBlock *source)
{
    int size = 0;
    const char *data = source->m_memory;
    int total = source->m_size;
    if (!data) {
        XAC_TRACE(getSizeOfAllFollowingText, -1, 259);
        return 0;
    }
    do {
        const char *head = data + size;
        if (strncmp(head, vEKTORBLOCKText, 16))
            break;
        size += xacReadLong(head + 16) + HEAD_SIZE;
        if (size == total)
            break;
        if (size >= total) {
            XAC_TRACE(invalidFileFormatText, -1, 278, 3);
            break;
        }
    } while (1);
    return size;
}

inline void unlockStartChunk(int chunk)
{
    unlockNdl(startChunkLock, 196);
    navTrace(navInfo, endNonlocalDbmLockWgText, chunk);
}

int distributeStreets(SDistribution *distribution, SMemoryBlock *source, int *size)
{
    int isLocked = 0;
    unsigned int vectorSize = getVectorSize(source);
    *size = vectorSize;
    if (!distribution->m_range) {
        XAC_TRACE(invalidFileFormatText, -1, 463, 4);
        return FORMAT_ERROR;
    }
    if (distribution->m_isProtected)
        return skipBlock(distribution, source, size);
    SMemoryBlock *streets = (SMemoryBlock *)&xacChunks[distribution->m_chunk].m_records[XAC_STREET];
    if (streets->m_memory) {
        if (streets->m_kind == CORRIDOR_RECORD) {
            if (distribution->m_layer == 1) {
                if (distribution->m_chunk == navJob.m_chunk) {
                    lockStartChunk(distribution->m_chunk);
                    isLocked = 1;
                }
                releaseBlock(streets);
            } else {
                return skipBlock(distribution, source, size);
            }
        } else if (streets->m_part > distribution->m_layer) {
            if (distribution->m_layer == 1 && vectorSize < (unsigned int)xacChunks[distribution->m_chunk].m_firstLayerSize) {
                if (vectorSize < (unsigned int)xacChunks[distribution->m_chunk].m_sizes[0].m_minimum) {
                    releaseBlock(streets);
                } else {
                    stopCorridor(streets);
                    setDatabaseEvent(1);
                }
            } else {
                stopCorridor(streets);
            }
        } else if (streets->m_part < distribution->m_layer) {
            return skipBlock(distribution, source, size);
        }
    }
    separateHead(source, streets, 0, vectorSize);
    if (distribution->m_layer != 1) {
        setBlockId(streets, STREET_RECORD, distribution->m_chunk, distribution->m_layer);
    } else if (vectorSize >= (unsigned int)xacChunks[distribution->m_chunk].m_firstLayerSize) {
        setBlockId(streets, STREET_RECORD, distribution->m_chunk, 1);
    } else if (vectorSize >= (unsigned int)xacChunks[distribution->m_chunk].m_sizes[0].m_normal) {
        setBlockId(streets, CORRIDOR_RECORD, distribution->m_chunk, 4);
    } else if (vectorSize >= (unsigned int)xacChunks[distribution->m_chunk].m_sizes[0].m_minimum) {
        setBlockId(streets, CORRIDOR_RECORD, distribution->m_chunk, 2);
    } else {
        setBlockId(streets, CORRIDOR_RECORD, distribution->m_chunk, 0);
        XAC_TRACE(incompleteBlocksInXACFileText, -1, 679);
    }
    if (!isLocked && distribution->m_layer == 1 && distribution->m_chunk == navJob.m_chunk) {
        lockStartChunk(distribution->m_chunk);
        isLocked = 1;
    }
    resetData(streets);
    installBlocks(distribution->m_chunk);
    if (isLocked)
        unlockStartChunk(distribution->m_chunk);
    return 1;
}

int distributeNames(SDistribution *distribution, SMemoryBlock *source, int *size)
{
    if (!distribution->m_range) {
        XAC_TRACE(invalidFileFormatText, -1, 736, 5);
        return FORMAT_ERROR;
    }
    if (distribution->m_isProtected)
        return skipBlock(distribution, source, size);
    int flags = xacChunks[distribution->m_chunk].m_ranges[distribution->m_layer].m_flags;
    int hasNames = NAV_BIT(flags, 1);
    if (!hasNames) {
        if (*size > (unsigned int)MIN_NAMES || NAV_BIT(flags, 0))
            XAC_TRACE(sizeOfZfnInFeText, -1, 767, *size, distribution->m_chunk, distribution->m_layer);
        return skipBlock(distribution, source, size);
    }
    SMemoryBlock *names = (SMemoryBlock *)&xacChunks[distribution->m_chunk].m_records[XAC_NAME];
    if (names->m_data) {
        if (distribution->m_layer >= names->m_part
            && xacChunks[distribution->m_chunk].m_records[XAC_STREET].m_kind == STREET_RECORD) {
            if (xacChunks[distribution->m_chunk].m_records[XAC_STREET].m_part != names->m_part)
                XAC_TRACE(feBlkLayerAndZfnText, -1, 803, distribution->m_chunk, xacChunks[distribution->m_chunk].m_records[XAC_STREET].m_part,
                    names->m_part);
            return skipBlock(distribution, source, size);
        }
        if (names->m_part == 1 && xacChunks[distribution->m_chunk].m_records[XAC_STREET].m_kind == CORRIDOR_RECORD)
            return skipBlock(distribution, source, size);
        if (distribution->m_layer != names->m_part)
            releaseBlock(names);
    }
    separateHead(source, names, 0, *size);
    setBlockId(names, NAME_RECORD, distribution->m_chunk, distribution->m_layer);
    resetData(names);
    return 1;
}

int distributePage(SDistribution *distribution, SMemoryBlock *source, int *size)
{
    if (!distribution->m_range) {
        XAC_TRACE(invalidFileFormatText, -1, 950, 12);
        return FORMAT_ERROR;
    }
    SMemoryBlock *page = (SMemoryBlock *)&xacChunks[distribution->m_chunk].m_records[XAC_PAGE];
    if (page->m_data && getPart(page) != distribution->m_layer)
        releaseBlock(page);
    separateHead(source, page, 0, *size);
    setBlockId(page, 53, distribution->m_chunk, distribution->m_layer);
    resetData(page);
    return 1;
}

int distributeLocations(SDistribution *distribution, SMemoryBlock *source, int *size)
{
    if (source && source->m_memory) {
        unsigned char country = source->m_memory[26];
        unsigned char table = source->m_memory[27];
        if (isLocationTableLoaded(country, table)) {
            navTrace(navInfo, distTMCLOCCcLtnAlreadyText, country, table);
            return skipBlock(distribution, source, size);
        }
    }
    int index = findFreeBlock(getLocationTables(), MAX_TABLES);
    if (index < 0) {
        navTrace(xacTraceChannel, tltNoMemoryBlockAvailableText, -1, 1166);
        return skipBlock(distribution, source, size);
    }
    SMemoryBlock *table = getLocationTable(index);
    separateHead(source, table, 0, *size);
    table->m_id = (unsigned char)table->m_memory[26];
    table->m_part = (unsigned char)table->m_memory[27];
    lockNdl(locationsLock);
    resetData(table);
    invalidateTables();
    unlockNdl(locationsLock, 1160);
    return 1;
}

int distributePositions(SDistribution *distribution, SMemoryBlock *source, int *size)
{
    if (source && source->m_memory) {
        unsigned char country = source->m_memory[26];
        unsigned char table = source->m_memory[27];
        if (isPositionTableLoaded(country, table)) {
            navTrace(navInfo, distTMCXYCcLtnAlreadyText, country, table);
            return skipBlock(distribution, source, size);
        }
    }
    int index = findFreeBlock(getPositionTables(), MAX_TABLES);
    if (index < 0) {
        navTrace(xacTraceChannel, tltXyNoMemoryBlockText, -1, 1223);
        return skipBlock(distribution, source, size);
    }
    SMemoryBlock *table = getPositionTable(index);
    separateHead(source, table, 0, *size);
    table->m_id = (unsigned char)table->m_memory[26];
    table->m_part = (unsigned char)table->m_memory[27];
    lockNdl(positionsLock);
    resetData(table);
    invalidateTables();
    unlockNdl(positionsLock, 1217);
    return 1;
}

int distributeBorders(SDistribution *distribution, SMemoryBlock *source, int *size)
{
    if (source && source->m_memory) {
        unsigned char country = source->m_memory[26];
        unsigned char table = source->m_memory[27];
        if (isBorderTableLoaded(country, table)) {
            navTrace(navInfo, distTMCBRCcLtnAlreadyText, country, table);
            return skipBlock(distribution, source, size);
        }
    }
    int index = findFreeBlock(getBorderTables(), MAX_TABLES);
    if (index < 0) {
        navTrace(xacTraceChannel, tltBrNoMemoryBlockText, -1, 1281);
        return skipBlock(distribution, source, size);
    }
    SMemoryBlock *table = getBorderTable(index);
    separateHead(source, table, 0, *size);
    table->m_id = (unsigned char)table->m_memory[26];
    table->m_part = (unsigned char)table->m_memory[27];
    lockNdl(bordersLock);
    resetData(table);
    unlockNdl(bordersLock, 1275);
    return 1;
}

int distributeOverview(SDistribution *distribution, SMemoryBlock *source, int *size)
{
    if (isOverviewLoaded(xacHeader->m_overviews, source, *size))
        return skipBlock(distribution, source, size);
    int index = findFreeBlock(xacHeader->m_overviews, MAX_OVERVIEWS);
    if (index < 0) {
        navTrace(xacTraceChannel, overviewTltNoMemoryBlockText, -1, 1324);
        return skipBlock(distribution, source, size);
    }
    SMemoryBlock *table = &xacHeader->m_overviews[index];
    separateHead(source, table, 0, *size);
    table->m_id = index;
    table->m_part = -1;
    invalidateTables();
    resetData(table);
    return 1;
}

int distributeCenters(SDistribution *distribution, SMemoryBlock *source, int *size)
{
    if (isOverviewLoaded(xacHeader->m_centers, source, *size))
        return skipBlock(distribution, source, size);
    int index = findFreeBlock(xacHeader->m_centers, MAX_OVERVIEWS);
    if (index < 0) {
        navTrace(xacTraceChannel, tltCaNoMemoryBlockText, -1, 1368);
        return skipBlock(distribution, source, size);
    }
    SMemoryBlock *table = &xacHeader->m_centers[index];
    separateHead(source, table, 0, *size);
    table->m_id = index;
    table->m_part = -1;
    invalidateTables();
    resetData(table);
    return 1;
}

int distributeExternalPoi(SDistribution *distribution, SMemoryBlock *source, int *size)
{
    SMemoryBlock *block = &navDatabase->m_poi.m_block;
    navCoreLock();
    separateHead(source, block, 0, *size);
    navDatabase->m_poi.m_size = *size;
    navDatabase->m_poi.m_offset = 0;
    resetData(block);
    navCoreUnlock();
    return 1;
}

int distributeHeader(SDistribution *distribution, SMemoryBlock *source, int *size)
{
    separateHead(source, &xacHeader->m_header, 0, *size);
    lockNdl(headerLock);
    resetData(&xacHeader->m_header);
    unlockNdl(headerLock, 1508);
    return 1;
}

int distributeParts(SDistribution *distribution, SMemoryBlock *source, int isLast)
{
    int size;
    if (!distribution) {
        XAC_TRACE(fatalErrorDistIsNULLText, -1, 1824);
        return -1;
    }
    if (!source) {
        XAC_TRACE(fatalErrorXacFileIsText, -1, 1829);
        return -1;
    }
    const char *last;
    int parts = distribution->m_parts;
    last = 0;
    while (source->m_size > 0) {
        const char *data = source->m_memory;
        if (last == data) {
            XAC_TRACE(fatalErrorInFileFormatText, -1, 1853);
            break;
        }
        last = data;
        if (data < navDatabase->m_memory.m_head.m_data || data > navDatabase->m_memory.m_tail.m_data) {
            navTrace(navError, invalidFileFormatPointerOutText, data, navDatabase->m_memory.m_head.m_data, navDatabase->m_memory.m_tail.m_data);
            return -1;
        }
        if (source->m_size < HEAD_SIZE) {
            if (isLast)
                return 1;
            XAC_TRACE(invalidFileFormatText, -1, 1873, 1);
            break;
        }
        size = xacReadLong(data + 16) + HEAD_SIZE;
        if (size < 0) {
            navTrace(navError, invalidFileFormatSizeLONGText, size);
            break;
        }
        if (size > source->m_size) {
            if (isLast)
                return 1;
            XAC_TRACE(invalidFileFormatText, -1, 1892, 2);
            break;
        }
        const SChunkHandler *handler;
        handler = chunkHandlers;
        do {
            if (!strncmp(data, handler->m_name, 16)) {
                int part = handler->m_parts;
                if (part && !(parts & part)) {
                    skipBlock(distribution, source, &size);
                    handler = 0;
                    break;
                }
                if (distributionFilter
                    && distributionFilter(filterContext, distribution->m_chunk, distribution->m_layer, part) > 0) {
                    skipBlock(distribution, source, &size);
                    handler = 0;
                    break;
                }
                switch (handler->m_distribute(distribution, source, &size)) {
                case FORMAT_ERROR:
                    navTrace(navInfo, distributeXACFileErrorOnText, data, size);
                    skipBlock(distribution, source, &size);
                    handler = 0;
                    break;
                case 1:
                    if (distributionListener)
                        distributionListener(listenerContext, distribution->m_chunk, distribution->m_layer, part);
                    handler = 0;
                    break;
                case 2:
                    handler = 0;
                    break;
                }
                if (!handler)
                    break;
            }
            handler++;
        } while (handler != chunkHandlersEnd);
        if (handler) {
            navTrace(navInfo, distributeXACFileUnbekannterChunkText, data, size);
            skipBlock(distribution, source, &size);
        }
    }
    return source->m_size > 0 ? -1 : 0;
}

int startDistribution(SDistribution *distribution, int parts, short group, short chunk, short layer)
{
    if (!distribution)
        return -1;
    memset(distribution, 0, sizeof(SDistribution));
    distribution->m_chunk = chunk;
    distribution->m_layer = layer;
    distribution->m_group = group;
    distribution->m_parts = parts;
    distribution->m_isProtected = isChunkProtected(chunk);
    if (chunk >= 0 && __builtin_expect(chunk < xacHeader->m_chunkCount && layer > 0, 0) && layer <= 4)
        distribution->m_range = &xacChunks[chunk].m_ranges[layer];
    if (group >= 0 && group < MAX_GROUPS)
        distribution->m_places = &xacHeader->m_places[group];
    dropChecksum(&navDatabase->m_37e8);
    return 0;
}

int distributeBlock(int parts, SMemoryBlock *source, int size, short group, short chunk, short layer)
{
    SDistribution distribution;
    int error = startDistribution(&distribution, parts, group, chunk, layer);
    if (error >= 0) {
        separateHead(source, 0, 0, size);
        lockNdl(distributeLock);
        error = distributeParts(&distribution, source, 0);
        unlockNdl(distributeLock, 2025);
    }
    finishDistribution(&distribution, source);
    return error;
}
