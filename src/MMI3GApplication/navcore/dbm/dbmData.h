#ifndef DBMDATA_H
#define DBMDATA_H

#include "../kdv/kdvAreas.h"
#include "dbmBlockMemory.h"

enum {
    DBM_OK = 0,
    DBM_ERROR = -1,
    DBM_LOAD_FAILED = -15,
    DBM_DISC_ERROR = -101,
    INSTALLED = 2,
    REDUCED = 3,
    SECTOR_COUNT = 8,
    NO_SECTOR = -1
};

struct SAreaIterator {
    short m_index;
};

enum { UNICODE_BLOCK_COUNT = 4, LAYER_COUNT = 4, TMC_BLOCK_COUNT = 4, FONT_COUNT = 128 };

struct SFontBlocks {
    SMemoryBlock m_index;
    SMemoryBlock m_table;
    SMemoryBlock m_data;
};

struct SGroupLayers {
    short m_layer3;
    short m_layer4;
};

struct SEntrySizes {
    short m_format;
    char m_sizes[12];
};

struct SDbmHeader {
    char m_unknown0[100];
    char m_version[16];
    char m_date[16];
    char m_name[24];
    short m_feCount;
    short m_groupCount;
    SEntrySizes m_sizes;
    SMemoryBlock m_unknown176;
    SMemoryBlock m_unknown208;
    SMemoryBlock m_layerBlocks[LAYER_COUNT];
    SMemoryBlock m_unknown368;
    SMemoryBlock m_unknown400;
    SMemoryBlock m_unicodeBlocks[UNICODE_BLOCK_COUNT];
    int m_unicodeHandle;
    SMemoryBlock m_unknown564;
    SMemoryBlock m_unknown596;
    SMemoryBlock m_unknown628;
    SMemoryBlock m_unknown660;
    SMemoryBlock m_unknown692;
    SMemoryBlock m_unknown724;
    SMemoryBlock m_unknown756;
    SMemoryBlock m_unknown788;
    SMemoryBlock m_unknown820;
    SMemoryBlock m_unknown852;
    SMemoryBlock m_tmcTables[TMC_BLOCK_COUNT];
    SMemoryBlock m_tmcRows[TMC_BLOCK_COUNT];
    SMemoryBlock m_unknown1140;
    SMemoryBlock m_unknown1172;
    SFontBlocks m_fonts[FONT_COUNT];
    SGroupLayers m_groupLayers[FONT_COUNT];
    short m_layer4State;
    short m_unknown14006;
    int m_unknown14008;
    SMemoryBlock m_unknown14012;
    SMemoryBlock m_unknown14044;
    SMemoryBlock m_unknown14076;
};

struct SCachedSector {
    int m_number;
    char m_data[2560];
};

struct SDbmState {
    short m_isValid;
};

struct SDbmData {
    int m_unknown0;
    int m_generation;
    short m_isValid;
    short m_unknown10;
    short m_status;
    short m_unknown14;
    char m_language[4];
    SAreaList m_targetFes;
    SAreaList m_otherFes;
    int m_state;
    int m_unknown100;
    unsigned m_flags;
    SDbmHeader m_header;
    SMemoryBlock m_firstBlock;
    SMemoryBlock m_lastBlock;
    SMemoryBlock m_layerBlock;
    SMemoryBlock m_feBlock;
    SMemoryBlock m_unknown14344[2];
    SMemoryBlock m_temporaryBlock;
    SMemoryBlock m_walkBlock;
    SMemoryBlock m_unknown14472[21];
    SMemoryBlock m_poiBlock;
    SMemoryBlock m_unknown15176[3];
    char m_unknown15272[8];
    short m_nextSector;
    SCachedSector m_sectors[SECTOR_COUNT];
};

struct SDbmFe {
    unsigned m_offsets[4];
    int m_unknown16[3];
    unsigned m_wayOffset;
    int m_waySize;
    unsigned m_nameOffset;
    int m_nameSize;
    unsigned m_lastOffset;
    int m_lastSize;
    int m_unknown52[8];
    int m_minX;
    int m_minY;
    int m_maxX;
    int m_maxY;
    unsigned m_flags;
    char m_unknown104[28];
    short m_corridorType;
    char m_unknown134[266];
};

extern SDbmData *s_dbmData __asm__("d_09a5be94");
extern short s_isDbmValid __asm__("d_09a5bea4");
extern SDbmFe *s_dbmFes __asm__("d_09a5bea8");
extern SDbmHeader *s_dbmHeader __asm__("d_09a5beb0");

int enterNav() __asm__("FUN_08e88dc8");
int leaveNav() __asm__("FUN_08e88de0");
short jobError(int error) __asm__("FUN_08ebdc9c");
int isPowerDown() __asm__("FUN_08ea64d8");
int isExternalDiscInserted() __asm__("FUN_08eb16e0");
int loadedParts(int group, int fe, int layer) __asm__("FUN_08ebd3ec");
int isFeLoaded(int fe, int layer) __asm__("FUN_08ea36f0");
void clearDbmStatus(short flags) __asm__("FUN_08ec0ad8");
void setDbmStatus(short flags) __asm__("FUN_08ec1018");

static inline int isEither(int first, int second)
{
    return first | second;
}

static inline int areBoth(int first, int second)
{
    return first & second;
}

#endif
