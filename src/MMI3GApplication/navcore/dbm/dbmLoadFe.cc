/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer */
#include "dbmCorridor.h"
#include "dbmLoading.h"
#include "dbmTrace.h"

enum { PARTS_LEVEL_2 = 0x42, PARTS_LEVEL_4 = 0xc4, PARTS_LEVEL_5 = 0xc8, PARTS_OF_LAYER_1 = 0x138c, PARTS_UNLOAD = 5080 };
enum { NO_FILE = -1, FILE_ABORTED = -2, STATUS_LOADING = 1 };

extern const char s_loadFe[] __asm__("s_09898da4");
extern const char s_alreadyLoaded[] __asm__("s_09898dc8");
extern const char s_actuallyLoading[] __asm__("s_09898dec");
extern const char s_loadedFe[] __asm__("s_09898e14");
extern const char s_namesMissing[] __asm__("s_09898e34");
extern const char s_unloadLayer[] __asm__("s_09898e50");

int loadFePart(int fe, int layer, int file, int parts, unsigned offset, int size) __asm__("FUN_08ec4448");
int isMapDisc(int fe, int disc) __asm__("FUN_08f4a8fc");

static inline int isBitSet(unsigned value, int bit)
{
    return value >> bit & 1;
}

static inline int isBitClear(unsigned value, int bit)
{
    return (value >> bit ^ 1) & 1;
}

short loadCorridorFe(int fe, int level, SCorridorLoader *loader)
{
    short result = 0;
    dbmTrace(0, s_loadFe, fe, level);
    if (checkAbort(loader, 2))
        return 0;
    if (!isLoaderActive(loader))
        return 0;
    if (!isLegalFe(fe))
        return -1;
    unsigned parts;
    switch (level) {
    case LEVEL_NEIGHBOUR:
        parts = PARTS_LEVEL_2;
        break;
    case LEVEL_ROUTE:
        parts = PARTS_LEVEL_4;
        break;
    case LEVEL_END:
        parts = PARTS_LEVEL_5;
        break;
    default:
        parts = 0;
        break;
    }
    parts &= ~loadedCorridorParts(fe);
    if (!parts) {
        dbmTrace(0, s_alreadyLoaded);
        return 0;
    }
    dbmTrace(0, s_loadFe, fe, level);
    dbmTrace(0, s_actuallyLoading, fe, parts);
    const SDbmFe *entry = &s_dbmFes[(short)fe];
    startLoading(loader);
    if (!areBoth(entry->m_flags, 4))
        clearDbmStatus(STATUS_LOADING);
    int file = NO_FILE;
    unsigned wayOffset = entry->m_wayOffset;
    int waySize = entry->m_waySize;
    unsigned nameOffset = entry->m_nameOffset;
    int nameSize = entry->m_nameSize;
    int disc = discNumber();
    if (nameOffset <= wayOffset)
        file = loadFePart(fe, 1, NO_FILE, parts & 0x40, nameOffset, nameSize);
    if (isMapDisc(fe, disc) > 0) {
        parts &= ~PARTS_OF_LAYER_1;
        if (isBitClear(parts, 1)) {
            parts |= 2;
            parts &= ~loadedCorridorParts(fe);
        }
    }
    if (isBitSet(parts, 1) || isBitClear(parts, 2))
        file = loadFePart(fe, 1, file, parts & 2, entry->m_wayOffset, entry->m_offsets[1]);
    file = loadFePart(fe, 1, file, parts & 4, entry->m_wayOffset, entry->m_offsets[2]);
    file = loadFePart(fe, 1, file, parts & 8, wayOffset, waySize);
    if (wayOffset < nameOffset)
        file = loadFePart(fe, 1, file, parts & 0x40, nameOffset, nameSize);
    int last = loadFePart(fe, 1, file, parts & 0x80, entry->m_lastOffset, entry->m_lastSize);
    file = loadFePart(fe, 1, last, 0, NO_FILE, 1);
    dbmTrace(0, s_loadedFe, fe, loadedCorridorParts(fe));
    if (file == FILE_ABORTED) {
        unsigned loaded = loadedCorridorParts(fe);
        setLoaderActivity(loader, 0);
        result = -1;
        if (isBitClear(loaded, 6) && (loaded >> 1 & 1) && wayOffset < nameOffset) {
            dbmTrace(&traceDbm, s_namesMissing, fe);
            dbmTrace(&traceDbm, s_unloadLayer, fe);
            unloadParts(fe, 1, PARTS_UNLOAD);
        }
    }
    if (parts & loadedCorridorParts(fe))
        setLoaderState(loader, CORRIDOR_LOADED);
    checkAbort(loader, 8);
    closeDisc();
    return result;
}
