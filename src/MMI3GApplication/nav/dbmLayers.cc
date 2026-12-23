/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin */
#include "navDatabase.h"

enum { LAYER_BLOCK = 44, LAYERS_BLOCK = 45, NO_CHUNK = -1, NO_GROUP = -1, MAX_GROUPS = 128, LOAD_CHUNKS_JOB = 17 };

enum EChunkPart {
    PART_FIRST_STREETS = 2,
    PART_LOWER_STREETS = 6,
    PART_STREETS = 14,
    PART_LAYER_STREETS = 8,
    PART_POIS = 16,
    PART_PAGES = 32,
    PART_NAMES = 64,
    PART_CENTERS = 128,
    PART_CITY_CENTERS = 256,
    PART_HOUSE_NUMBERS = 512,
    PART_POI_CATEGORIES = 4096,
    PART_HEADER = 0x800000,
    PART_GLOBAL_PLACES = 0x1000000,
    PART_GLOBAL_POIS = 0x2000000,
    PART_GLOBAL_ZIP_CODES = 0x4000000,
    REQUIRED_PARTS = PART_LAYER_STREETS | PART_POIS | PART_NAMES
};

int findStreet(int chunk, int part) __asm__("FUN_08ea36f0");
int findNamePage(int chunk, int part) __asm__("FUN_08ea37c4");
int findPage(int chunk, int part) __asm__("FUN_08ea3820");
int findCenter(int chunk) __asm__("FUN_08ea387c");
int findCityCenter(int chunk) __asm__("FUN_08ea38bc");
int findHouseNumber(int chunk) __asm__("FUN_08ea38fc");
int findPoiCategory(int chunk) __asm__("FUN_08ea393c");
int findPoi(int chunk) __asm__("FUN_08ea397c");
int findGlobalPlace(int group) __asm__("FUN_08ea39bc");
int findGlobalPoi(int group) __asm__("FUN_08ea39e0");
int findGlobalZipCode(int group) __asm__("FUN_08ea3a04");
void initDatabaseJob(SDatabaseJob *job) __asm__("FUN_08eb01d4");
int startNavJob(const SDatabaseJob *job) __asm__("FUN_08eb03a4");
int isJobVirtual() __asm__("FUN_08ebce4c");
void addChunk(SChunkList *list, short chunk) __asm__("FUN_08ea9118");
void xacGetGroupRange(unsigned int block, short *chunk, short *layer) __asm__("FUN_08ea4174");
int getLoadedLayers(int group, int chunk, short layer) __asm__("FUN_08ebd3ec");
int requestChunksOfIds(int count, const unsigned int *ids) __asm__("FUN_08ebd820");

extern const char illegalFeNumText[] __asm__("s_09893144");
extern const char illegalLayerNumText[] __asm__("s_098931b8");
extern const char illegalFegruppeText[] __asm__("s_09893230");
extern const char acdbmJobLoadFesAtText[] __asm__("s_098932e4");
extern const char acdbmJobLoadFesAtText2[] __asm__("s_0989337c");
extern const char twidBlocknumFeNumLayerText[] __asm__("s_098933b0");
extern const char acdbmJobLoadFesAtText3[] __asm__("s_0989343c");
extern const char acdbmJobLoadFesAtText4[] __asm__("s_09893474");
extern const char acdbmJobLoadFesAtText5[] __asm__("s_098934b0");

int getLoadedLayers(int group, int chunk, short layer)
{
    if (!isXacLoaded)
        return 0;
    unsigned int parts = 0;
    if (chunk != NO_CHUNK) {
        if (chunk < 0 || getDatabaseChunkCount() <= chunk) {
            XAC_TRACE(illegalFeNumText, -1, 1807, chunk);
        } else if (layer < 1 || layer > 4) {
            XAC_TRACE(illegalLayerNumText, -1, 1813, layer);
        } else {
            const SXacLayerRange *range = &xacChunks[chunk].m_ranges[layer];
            if (!range->m_content.m_hasNames || findNamePage(chunk, layer))
                parts = PART_NAMES;
            if (layer == 1) {
                const SXacChunk *entry = &xacChunks[(short)chunk];
                if (findCenter(chunk) || !entry->m_partRanges[1].m_size)
                    parts |= PART_CENTERS;
                if (findCityCenter(chunk) || !entry->m_partRanges[2].m_size)
                    parts |= PART_CITY_CENTERS;
                if (findHouseNumber(chunk) || !entry->m_partRanges[3].m_size)
                    parts |= PART_HOUSE_NUMBERS;
                if (findPoiCategory(chunk) || !entry->m_partRanges[4].m_size)
                    parts |= PART_POI_CATEGORIES;
                if (findPoi(chunk) || !entry->m_partRanges[5].m_size)
                    parts |= PART_POIS;
                if (!range->m_content.m_hasStreets) {
                    parts |= PART_STREETS;
                } else if (entry->m_records[XAC_STREET].m_data) {
                    if (entry->m_records[XAC_STREET].m_kind == LAYER_BLOCK) {
                        if (entry->m_records[XAC_STREET].m_part == 1)
                            parts |= PART_STREETS;
                    } else if (entry->m_records[XAC_STREET].m_kind == LAYERS_BLOCK) {
                        if (entry->m_records[XAC_STREET].m_part > 2)
                            parts |= PART_LOWER_STREETS;
                        else if (entry->m_records[XAC_STREET].m_part > 0)
                            parts |= PART_FIRST_STREETS;
                    }
                }
            } else {
                if (!range->m_content.m_hasStreets || findStreet(chunk, layer))
                    parts |= PART_LAYER_STREETS;
                if (!range->m_content.m_hasPages || findPage(chunk, layer))
                    parts |= PART_PAGES;
            }
        }
    }
    if (group != NO_GROUP) {
        if ((unsigned int)group >= MAX_GROUPS) {
            XAC_TRACE(illegalFegruppeText, -1, 1922, group);
        } else {
            if (findGlobalPlace(group))
                parts |= PART_GLOBAL_PLACES;
            if (findGlobalPoi(group))
                parts |= PART_GLOBAL_POIS;
            if (findGlobalZipCode(group))
                parts |= PART_GLOBAL_ZIP_CODES;
        }
    }
    return parts | PART_HEADER;
}

int requestChunksOfIds(int count, const unsigned int *ids)
{
    SDatabaseJob job;
    SChunkList list;
    short layer;
    short chunk;
    int isLoaded = 1;
    if (!ids) {
        navTrace(xacTraceChannel, acdbmJobLoadFesAtText, -1, 995);
        return -1;
    }
    navTrace(*(const CNavTraceChannel *)0, acdbmJobLoadFesAtText2, count);
    initDatabaseJob(&job);
    initChunkList(&list);
    for (int i = 0; i < count; i++) {
        unsigned int id = ids[i];
        unsigned int block = id >> 16;
        xacGetGroupRange(block, &chunk, &layer);
        if (layer != 1) {
            XAC_TRACE(twidBlocknumFeNumLayerText, -1, 1020, id, block, chunk, layer);
        } else if (isChunkListed(&list, chunk)) {
            navTrace(*(const CNavTraceChannel *)0, acdbmJobLoadFesAtText3, id, chunk);
        } else {
            navTrace(*(const CNavTraceChannel *)0, acdbmJobLoadFesAtText4, id, chunk);
            addChunk(&list, chunk);
            if (~getLoadedLayers(-1, chunk, layer) & REQUIRED_PARTS)
                isLoaded = 0;
        }
    }
    if (isLoaded == 1 && isJobVirtual() == 1) {
        navTrace(*(const CNavTraceChannel *)0, acdbmJobLoadFesAtText5);
        return 0;
    }
    copyChunkList(&job.m_request, &list);
    job.m_kind = LOAD_CHUNKS_JOB;
    job.m_sections = REQUIRED_PARTS;
    job.m_isAsynchronous = 1;
    job.m_options = PART_CENTERS;
    job.m_minimum = 1;
    return startNavJob(&job);
}
