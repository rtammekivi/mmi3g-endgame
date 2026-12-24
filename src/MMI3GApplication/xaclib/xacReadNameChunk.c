/* cflags: -std=gnu99 -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-optimize-sibling-calls */
/* asmtree-syms: memcpy=0x08049910 */

typedef struct {
    unsigned m_parts;
    char m_reserved4[196];
} SXacNameChunk;

typedef struct {
    SXacNameChunk m_chunk;
    unsigned m_parts;
    short m_number;
} SXacChunkSlot;

typedef struct {
    SXacNameChunk m_chunk;
    unsigned m_parts;
    short m_number;
    short m_part;
} SXacStreetSlot;

typedef struct {
    SXacNameChunk m_chunk;
    unsigned m_parts;
    short m_number;
    unsigned m_kind;
} SXacPoiSlot;

typedef struct {
    int m_reserved0[2];
    SXacChunkSlot m_zips;
    SXacChunkSlot m_areas;
    SXacChunkSlot m_centers;
    SXacStreetSlot m_streets;
    SXacPoiSlot m_pois;
    int m_mark;
} SXacChunkCache;

extern char g_areaTrace[] __asm__("d_09a32c18");
extern char g_zipTrace[] __asm__("d_09a32c1c");
extern char g_poiTrace[] __asm__("d_09a32c20");
extern const char s_noParts[] __asm__("s_09433a10");
extern const char s_locked[] __asm__("s_09433a44");
extern const char s_noAreas[] __asm__("s_09433a70");
extern const char s_noZips[] __asm__("s_09433a98");
extern const char s_noPois[] __asm__("s_09433ac0");
extern const char s_badKind[] __asm__("s_09433ae8");

void *memcpy(void *to, const void *from, unsigned size);
void xacTrace(const char *format, ...) __asm__("FUN_08e830f0");
void xacTraceLevel(const void *level, const char *format, ...) __asm__("FUN_082785b0");
SXacChunkCache *xacGlobals(void) __asm__("FUN_0827d720");
int xacCheckMark(void) __asm__("FUN_08235cbc");
int navCoreLock(void) __asm__("FUN_08e88dc8");
int navCoreUnlock(void) __asm__("FUN_08e88de0");
int xacGetNumber(unsigned name) __asm__("FUN_082827ec");
int xacGetZipTables(int number, unsigned parts, SXacNameChunk *chunk) __asm__("FUN_0827ef9c");
int xacRefreshZipTables(SXacNameChunk *chunk) __asm__("FUN_0827f034");
int xacGetAreaTables(int number, unsigned parts, SXacNameChunk *chunk) __asm__("FUN_0827f0b0");
int xacRefreshAreaTables(SXacNameChunk *chunk) __asm__("FUN_0827f148");
int xacGetStreetTables(unsigned kind, int number, short part, unsigned parts, SXacNameChunk *chunk) __asm__("FUN_0827f1d0");
int xacRefreshStreetTables(SXacNameChunk *chunk) __asm__("FUN_0827f2ec");
int xacGetCenterTables(int number, unsigned parts, SXacNameChunk *chunk) __asm__("FUN_0827f3bc");
int xacRefreshCenterTables(SXacNameChunk *chunk) __asm__("FUN_0827f45c");
int xacGetPoiTables(unsigned kind, int number, short part, unsigned parts, SXacNameChunk *chunk) __asm__("FUN_0827f53c");
int xacRefreshPoiTables(SXacNameChunk *chunk) __asm__("FUN_0827f660");

int xacReadNameChunk(SXacChunkCache *cache, unsigned name, unsigned parts, SXacNameChunk *chunk) __asm__("FUN_08278740");

static inline SXacChunkCache *xacState(void)
{
    SXacChunkCache *cache = xacGlobals();
    if (!cache)
        return 0;
    return cache;
}

int xacReadNameChunk(SXacChunkCache *cache, unsigned name, unsigned parts, SXacNameChunk *chunk)
{
    int mark;
    unsigned kind;
    int number;

    if (!chunk)
        return -1;
    if (!parts) {
        xacTrace(s_noParts);
        return -1;
    }
    if (!cache) {
        SXacChunkCache *globals = xacGlobals();
        if (globals)
            cache = globals;
        if (!cache)
            return -1;
    }
    mark = xacCheckMark();
    if (mark < 0) {
        xacTrace(s_locked, name);
        return -1;
    }
    if (mark != cache->m_mark) {
        navCoreLock();
        if (mark != cache->m_mark) {
            cache->m_zips.m_number = -1;
            cache->m_areas.m_number = -1;
            cache->m_centers.m_number = -1;
            cache->m_streets.m_number = -1;
            cache->m_streets.m_part = -1;
            cache->m_pois.m_number = -1;
            cache->m_pois.m_kind = -1;
            cache->m_zips.m_parts = 0;
            cache->m_areas.m_parts = 0;
            cache->m_streets.m_parts = 0;
            cache->m_centers.m_parts = 0;
            cache->m_pois.m_parts = 0;
            cache->m_mark = mark;
        }
        navCoreUnlock();
    }
    kind = name & 0xf0000000;
    if (kind == 0x50000000 || kind == 0x60000000 || kind == 0x70000000 || kind == 0x40000000) {
        short part = (name & 0x30000000) ? (name & 0x30000000) >> 28 : 4;
        number = (name & 0xfff0000) >> 16;
        if (number != cache->m_streets.m_number || cache->m_streets.m_part != part) {
            cache->m_streets.m_number = -1;
            cache->m_streets.m_part = -1;
            cache->m_streets.m_parts = 0;
        }
        if ((parts & cache->m_streets.m_parts) != parts) {
            if (xacGetStreetTables(name & 0xf0000000, number, part, parts & ~cache->m_streets.m_parts,
                                   &cache->m_streets.m_chunk)) {
                cache->m_streets.m_number = -1;
                cache->m_streets.m_part = -1;
                cache->m_streets.m_parts = 0;
                return -1;
            }
            cache->m_streets.m_number = number;
            cache->m_streets.m_part = part;
            cache->m_streets.m_parts |= parts;
        } else {
            cache->m_streets.m_chunk.m_parts = parts;
            if (xacRefreshStreetTables(&cache->m_streets.m_chunk)) {
                cache->m_streets.m_number = -1;
                cache->m_streets.m_part = -1;
                cache->m_streets.m_parts = 0;
                return -1;
            }
        }
        memcpy(chunk, &cache->m_streets.m_chunk, sizeof(*chunk));
        chunk->m_parts = cache->m_streets.m_parts;
        return 0;
    }
    number = xacGetNumber(name);
    if (kind == 0) {
        if (number != cache->m_areas.m_number) {
            cache->m_areas.m_number = -1;
            cache->m_areas.m_parts = 0;
        }
        if ((parts & cache->m_areas.m_parts) != parts) {
            if (xacGetAreaTables(number, parts & ~cache->m_areas.m_parts, &cache->m_areas.m_chunk)) {
                cache->m_areas.m_number = -1;
                cache->m_areas.m_parts = 0;
                xacTraceLevel(g_areaTrace, s_noAreas, name);
                return -1;
            }
            cache->m_areas.m_number = number;
            cache->m_areas.m_parts |= parts;
        } else {
            cache->m_areas.m_chunk.m_parts = parts;
            if (xacRefreshAreaTables(&cache->m_areas.m_chunk)) {
                cache->m_areas.m_number = -1;
                cache->m_areas.m_parts = 0;
                xacTraceLevel(g_areaTrace, s_noAreas, name);
                return -1;
            }
        }
        memcpy(chunk, &cache->m_areas.m_chunk, sizeof(*chunk));
        chunk->m_parts = cache->m_areas.m_parts;
        return 0;
    }
    if (kind == 0x10000000) {
        if (number != cache->m_zips.m_number) {
            cache->m_zips.m_number = -1;
            cache->m_zips.m_parts = 0;
        }
        if ((parts & cache->m_zips.m_parts) != parts) {
            if (xacGetZipTables(number, parts & ~cache->m_zips.m_parts, &cache->m_zips.m_chunk)) {
                cache->m_zips.m_number = -1;
                cache->m_zips.m_parts = 0;
                xacTraceLevel(g_zipTrace, s_noZips, name);
                return -1;
            }
            cache->m_zips.m_number = number;
            cache->m_zips.m_parts |= parts;
        } else {
            cache->m_zips.m_chunk.m_parts = parts;
            if (xacRefreshZipTables(&cache->m_zips.m_chunk)) {
                cache->m_zips.m_number = -1;
                cache->m_zips.m_parts = 0;
                xacTraceLevel(g_zipTrace, s_noZips, name);
                return -1;
            }
        }
        memcpy(chunk, &cache->m_zips.m_chunk, sizeof(*chunk));
        chunk->m_parts = cache->m_zips.m_parts;
        return 0;
    }
    if (kind == 0x80000000) {
        if (number != cache->m_centers.m_number) {
            cache->m_centers.m_number = -1;
            cache->m_centers.m_parts = 0;
        }
        if ((parts & cache->m_centers.m_parts) != parts) {
            if (xacGetCenterTables(number, parts & ~cache->m_centers.m_parts, &cache->m_centers.m_chunk)) {
                cache->m_centers.m_parts = 0;
                cache->m_centers.m_number = -1;
                return -1;
            }
            cache->m_centers.m_number = number;
            cache->m_centers.m_parts |= parts;
        } else {
            cache->m_centers.m_chunk.m_parts = parts;
            if (xacRefreshCenterTables(&cache->m_centers.m_chunk)) {
                cache->m_centers.m_parts = 0;
                cache->m_centers.m_number = -1;
                return -1;
            }
        }
        memcpy(chunk, &cache->m_centers.m_chunk, sizeof(*chunk));
        chunk->m_parts = cache->m_centers.m_parts;
        return 0;
    }
    if (kind == 0xc0000000 || kind == 0xd0000000 || kind == 0xe0000000) {
        unsigned type = (name & 0x30000000) >> 28;
        if (number != cache->m_pois.m_number || type != cache->m_pois.m_kind) {
            cache->m_pois.m_number = -1;
            cache->m_pois.m_kind = -1;
            cache->m_pois.m_parts = 0;
        }
        if ((parts & cache->m_pois.m_parts) != parts) {
            if (xacGetPoiTables(name & 0xf0000000, number, type, parts & ~cache->m_pois.m_parts,
                                &cache->m_pois.m_chunk)) {
                cache->m_pois.m_number = -1;
                cache->m_pois.m_kind = -1;
                cache->m_pois.m_parts = 0;
                xacTraceLevel(g_poiTrace, s_noPois, name);
                return -1;
            }
            cache->m_pois.m_kind = type;
            cache->m_pois.m_number = number;
            cache->m_pois.m_parts |= parts;
        } else {
            cache->m_pois.m_chunk.m_parts = parts;
            if (xacRefreshPoiTables(&cache->m_pois.m_chunk)) {
                cache->m_pois.m_number = -1;
                cache->m_pois.m_kind = -1;
                cache->m_pois.m_parts = 0;
                xacTraceLevel(g_poiTrace, s_noPois, name);
                return -1;
            }
        }
        memcpy(chunk, &cache->m_pois.m_chunk, sizeof(*chunk));
        chunk->m_parts = cache->m_pois.m_parts;
        return 0;
    }
    xacTrace(s_badKind, name);
    return -1;
}
