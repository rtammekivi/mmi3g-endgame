/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin */
/* asmtree-syms: memcmp=0x0804b44c memset=0x0804b7cc */
#include "dbmMemory.h"

enum { MAX_TABLES = 100, MAX_OVERVIEWS = 4, FORMAT_ERROR = 3, FULL_CHUNK = 82, MAX_GROUPS = 128 };

struct STableMemory {
    int m_0[11];
    SMemoryBlock m_locations[MAX_TABLES];
    SMemoryBlock m_positions[MAX_TABLES];
    SMemoryBlock m_borders[MAX_TABLES];
};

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

struct SProcessCache {
    int m_version;
    int m_4[3];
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
extern "C" int memcmp(const void *left, const void *right, unsigned int size);
extern "C" void *memset(void *target, int value, unsigned int size);

extern const CNavTraceChannel navWarning __asm__("d_09a5be48");
extern const char locationsLock[] __asm__("d_09891008");
extern const char positionsLock[] __asm__("d_09891020");
extern const char bordersLock[] __asm__("d_09891038");
extern const char headerLock[] __asm__("d_09891054");
extern const char distributeLock[] __asm__("d_09891090");

extern const char acdbmGetFreeMemoryBlockText[] __asm__("s_098854c4");
extern const char dbmIsGlobalChunkLoadedText[] __asm__("s_098854f4");
extern const char invalidFileFormatText[] __asm__("s_09890438");
extern const char distTMCLOCCcLtnAlreadyText[] __asm__("s_09890744");
extern const char tltNoMemoryBlockAvailableText[] __asm__("s_09890770");
extern const char distTMCXYCcLtnAlreadyText[] __asm__("s_098907f8");
extern const char tltXyNoMemoryBlockText[] __asm__("s_09890824");
extern const char distTMCBRCcLtnAlreadyText[] __asm__("s_098908ac");
extern const char tltBrNoMemoryBlockText[] __asm__("s_098908d8");
extern const char overviewTltNoMemoryBlockText[] __asm__("s_09890960");
extern const char tltCaNoMemoryBlockText[] __asm__("s_098909f0");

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
