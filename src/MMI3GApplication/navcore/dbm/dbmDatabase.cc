/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -fno-defer-pop */
/* asmtree-syms: memset=0x0804b7cc strncpy=0x0804b1ac */
#include "dbmDatabase.h"
#include "dbmTrace.h"

enum { UNLOCKED_BLOCK = 9, INITIAL_STATUS = 0x13, MAX_COORDINATE = 0x7fffffff, MIN_COORDINATE = -MAX_COORDINATE - 1 };

struct SDatabaseInfo {
    char m_version[16];
    char m_date[16];
    char m_name[24];
    short m_feCount;
    short m_groupCount;
    short m_secondLayer;
    short m_firstLayer;
    short m_unknown64;
    short m_loadedFeCount;
    int m_unknown68;
    int m_unknown72;
    int m_unknown76;
    int m_unknown80;
    int m_unknown84;
    int m_unknown88;
    int m_unknown92;
    int m_unknown96;
    int m_minX;
    int m_minY;
    int m_maxX;
    int m_maxY;
};

struct SLayerHeader {
    char m_unknown0[26];
    signed char m_high;
    unsigned char m_low;
};

struct SCrcConfiguration {
    char m_isDisabled;
};

extern SCrcConfiguration *const s_crcConfiguration __asm__("d_09874968");
extern const char s_crcDisabled[] __asm__("s_09896a3c");
extern const char s_defaultLanguage[] __asm__("s_09896aa8");
extern const char s_noInfo[] __asm__("s_09896acc");
extern const char s_closeDatabase[] __asm__("s_09896aac");
extern const char s_databaseLock[] __asm__("d_098975f0");

extern "C" void *memset(void *to, int value, unsigned size);
extern "C" char *strncpy(char *to, const char *from, unsigned size);

void copyLanguage(char *to, const char *from) __asm__("FUN_08e84684");
void initMemory(SDbmHeader *header) __asm__("FUN_08ec6590");
void setMemoryState(int state) __asm__("FUN_08ec6578");
int firstLayer(SLayerHeader **header) __asm__("FUN_08ea3f00");
int secondLayer(SLayerHeader **header) __asm__("FUN_08ea3ecc");
int getDatabaseInfo(SDatabaseInfo *info) __asm__("FUN_08ec0e5c");
void stopLoading() __asm__("FUN_08eb1958");
int closeNames() __asm__("FUN_08281364");
void stopWatch() __asm__("FUN_08ebe370");
int closeDatabase(int level) __asm__("FUN_08ec0c44");

void updateCrcs()
{
    if (s_crcConfiguration->m_isDisabled) {
        dbmTrace(&traceDbm, s_crcDisabled);
        return;
    }
    SBlockIterator iterator;
    initBlockIterator(&iterator, 1, 0, 0);
    SMemoryBlock *block;
    while ((block = nextBlock(&iterator)) != 0) {
        if (block->m_type != UNLOCKED_BLOCK && block->m_address)
            updateBlockCrc(block);
    }
    if (s_dbmData->m_feBlock.m_address)
        updateBlockCrc(&s_dbmData->m_feBlock);
}

static inline void resetState()
{
    s_currentState = &s_noState;
    s_dbmData->m_isValid = 0;
    setUnknown10(0);
}

static inline void resetTargets()
{
    clearAreas(&s_dbmData->m_targetFes);
    clearAreas(&s_dbmData->m_otherFes);
    s_dbmData->m_state = INSTALLED;
    s_dbmData->m_unknown100 = 0;
    s_dbmData->m_flags = 0;
}

void initDatabase()
{
    resetState();
    s_dbmData->m_status = 0;
    s_dbmData->m_unknown14 = 0;
    copyLanguage(s_dbmData->m_language, s_defaultLanguage);
    resetTargets();
    s_dbmHeader = &s_dbmData->m_header;
    stopListeners();
    validateDatabase(0);
    clearDbmStatus(INITIAL_STATUS);
    initMemory(s_dbmHeader);
    setMemoryState(1);
    s_loadedLayers = 0;
    s_dbmFes = 0;
    s_dbmData->m_nextSector = 0;
    for (short i = 0; i < SECTOR_COUNT; i++)
        s_dbmData->m_sectors[i].m_number = NO_SECTOR;
}

int getDatabaseInfo(SDatabaseInfo *info)
{
    SLayerHeader *header;
    if (!info) {
        dbmTrace(&traceNavError, s_noInfo, -1, 1799);
        return 0;
    }
    info->m_date[0] = 0;
    info->m_name[0] = 0;
    info->m_version[0] = 0;
    info->m_feCount = 0;
    info->m_groupCount = 0;
    info->m_secondLayer = 0;
    info->m_firstLayer = 0;
    info->m_unknown64 = 0;
    info->m_loadedFeCount = 0;
    info->m_minX = MAX_COORDINATE;
    info->m_minY = MAX_COORDINATE;
    info->m_maxX = MIN_COORDINATE;
    info->m_maxY = MIN_COORDINATE;
    info->m_unknown92 = 0;
    info->m_unknown96 = 0;
    info->m_unknown76 = 0;
    info->m_unknown68 = 0;
    info->m_unknown72 = 0;
    info->m_unknown80 = 0;
    info->m_unknown84 = 0;
    info->m_unknown88 = 0;
    if (!s_isDbmValid)
        return 0;
    strncpy(info->m_date, s_dbmHeader->m_date, 16);
    strncpy(info->m_version, s_dbmHeader->m_version, 16);
    strncpy(info->m_name, s_dbmHeader->m_name, 23);
    info->m_feCount = s_dbmHeader->m_feCount;
    info->m_groupCount = s_dbmHeader->m_groupCount;
    info->m_loadedFeCount = s_dbmHeader->m_feCount;
    if (!firstLayer(&header) && header)
        info->m_firstLayer = header->m_high << 8 | header->m_low;
    if (!secondLayer(&header) && header)
        info->m_secondLayer = header->m_high << 8 | header->m_low;
    for (short i = 0; i < s_dbmHeader->m_feCount; i++) {
        if (s_dbmFes[i].m_minX < info->m_minX)
            info->m_minX = s_dbmFes[i].m_minX;
        if (s_dbmFes[i].m_minY < info->m_minY)
            info->m_minY = s_dbmFes[i].m_minY;
        if (s_dbmFes[i].m_maxX > info->m_maxX)
            info->m_maxX = s_dbmFes[i].m_maxX;
        if (s_dbmFes[i].m_maxY > info->m_maxY)
            info->m_maxY = s_dbmFes[i].m_maxY;
    }
    return 1;
}

int closeDatabase(int level)
{
    dbmTrace(&traceDbm, s_closeDatabase, level);
    if (level <= 1)
        stopLoading();
    if (level == 0) {
        closeNames();
        stopWatch();
        resetWatch();
        return 0;
    }
    resetWatch();
    if (s_isDbmValid) {
        stopListeners();
        signalInvalidArea();
    }
    lockDatabase(s_databaseLock);
    enterNav();
    if (s_isDbmValid) {
        resetState();
        resetTargets();
        s_dbmData->m_generation++;
        SBlockIterator iterator;
        initBlockIterator(&iterator, 1, 0, 0);
        SMemoryBlock *block;
        while ((block = nextBlock(&iterator)) != 0) {
            if (!block->m_address && !block->m_data)
                continue;
            unsigned char type = block->m_type;
            if (isEither(type == 2 || type == 3, type == 0))
                continue;
            if (block->m_type == 8 || block->m_type == 9)
                continue;
            discardBlock(block);
        }
        s_loadedLayers = 0;
        discardBlock(&s_dbmData->m_layerBlock);
        s_dbmFes = 0;
        discardBlock(&s_dbmData->m_feBlock);
        validateDatabase(0);
        memset(s_dbmHeader, 0, sizeof(SDbmHeader));
    }
    initDatabase();
    leaveNav();
    unlockDatabase(s_databaseLock, 1355);
    closeNames();
    updateCrcs();
    checkMemory(0, 0);
    return 0;
}
