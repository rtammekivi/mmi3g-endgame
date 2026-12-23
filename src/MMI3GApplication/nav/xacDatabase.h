#ifndef XACDATABASE_H
#define XACDATABASE_H

#include "CNavTrace.h"

struct SXacRecord {
    int m_data;
    int m_memory;
    int m_size;
    int m_12[3];
    char m_24;
    unsigned char m_kind;
    short m_id;
    short m_part;
    short m_30;
};

struct SMemoryBlock {
    char *m_data;
    char *m_memory;
    int m_size;
    SMemoryBlock *m_previous;
    SMemoryBlock *m_next;
    int m_checksum;
    unsigned char m_state;
    unsigned char m_kind;
    short m_id;
    short m_part;
    short m_30;
};

enum EXacRecord {
    XAC_STREET,
    XAC_NAME,
    XAC_PAGE,
    XAC_CENTER,
    XAC_CITY_CENTER,
    XAC_HOUSE_NUMBER,
    XAC_POI_CATEGORY,
    XAC_POI
};

struct SXacLayerBlock {
    short m_block;
    short m_count;
};

struct SXacLayerContent {
    unsigned int m_hasStreets : 1;
    unsigned int m_hasNames : 1;
    unsigned int m_hasPages : 1;
};

struct SXacLayerRange {
    short m_first;
    short m_count;
    union {
        int m_flags;
        SXacLayerContent m_content;
    };
};

struct SXacLayerSize {
    int m_minimum;
    int m_normal;
};

struct SXacPartRange {
    int m_offset;
    int m_size;
};

struct SXacChunk {
    int m_0;
    SXacLayerSize m_sizes[3];
    int m_28;
    int m_firstLayerSize;
    SXacPartRange m_partRanges[6];
    int m_left;
    int m_top;
    int m_right;
    int m_bottom;
    unsigned int m_kind : 2;
    unsigned int m_isSecondLoaded : 1;
    SXacRecord m_records[8];
    SXacLayerRange m_ranges[5];
};

struct SXacPlaces {
    SXacRecord m_place;
    SXacRecord m_poi;
    SXacRecord m_zipCode;
};

struct SXacGroupState {
    short m_isThirdLoaded;
    short m_isFourthLoaded;
};

struct SXacHeader {
    char m_0[132];
    char m_name[24];
    short m_chunkCount;
    unsigned short m_blockCount;
    char m_160[76];
    SXacRecord m_layers[4];
    char m_364[36];
    SMemoryBlock m_header;
    char m_432[132];
    int m_letters;
    char m_568[60];
    int m_categories;
    char m_632[28];
    int m_groups;
    char m_664[28];
    int m_groupInfos;
    char m_696[28];
    int m_724;
    char m_728[156];
    SMemoryBlock m_overviews[4];
    SMemoryBlock m_centers[4];
    int m_1140;
    char m_1144[60];
    SXacPlaces m_places[1];
    char m_1300[12192];
    SXacGroupState m_groupStates[128];
    short m_isFourthLayerLoaded;
    short m_corridorCount;
    short m_firstLibrary;
    short m_secondLibrary;
};

struct SXacBlock {
    int m_data;
    unsigned short m_id;
    unsigned short m_6;
};

extern SXacHeader *xacHeader __asm__("d_09a5beb0");
extern SXacChunk *xacChunks __asm__("d_09a5bea8");
extern SXacBlock *xacBlocks __asm__("d_09a5beac");
extern short isXacLoaded __asm__("d_09a5bea4");
extern const CNavTraceChannel xacTraceChannel __asm__("d_09a5b6a4");

#define XAC_TRACE(...) \
    do { \
        navTrace(xacTraceChannel, __VA_ARGS__); \
    } while (0)

#define XAC_INFO(...) \
    do { \
        navTrace(navInfo, __VA_ARGS__); \
    } while (0)

int navCoreLock() __asm__("FUN_08e88dc8");
int navCoreUnlock() __asm__("FUN_08e88de0");
void navAssert(int condition, const char *file, int line) __asm__("FUN_08e8ba78");
int isXacBlockLoaded(unsigned short id) __asm__("FUN_08ead3c4");

#endif
