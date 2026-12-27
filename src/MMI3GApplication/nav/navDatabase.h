#ifndef NAVDATABASE_H
#define NAVDATABASE_H

#include "navLists.h"
#include "xacDatabase.h"

enum { MAX_RESOURCES = 16 };

struct SNavResource {
    const char *m_data;
    int m_4[5];
    short m_24;
    short m_number;
    int m_28;
};

struct SExternalPoi {
    char m_id[24];
    char m_indexFile[20];
    char m_blockFile[20];
    SMemoryBlock m_index;
    SMemoryBlock m_block;
    unsigned int m_offset;
    unsigned int m_size;
};

struct SMemoryChain {
    int m_0[3];
    SMemoryBlock m_head;
    SMemoryBlock m_tail;
};

struct SNavDatabase {
    int m_0[2];
    short m_isValid;
    short m_10;
    short m_status;
    short m_14;
    char m_language[4];
    SChunkList m_kept;
    SChunkList m_visited;
    int m_96;
    unsigned int m_flags;
    unsigned int m_removed;
    char m_108[14096];
    SMemoryChain m_memory;
    SMemoryBlock m_restart;
    SMemoryBlock m_37e8;
    SMemoryBlock m_3808;
    SMemoryBlock m_3828;
    SMemoryBlock m_transfer;
    SMemoryBlock m_3868;
    SMemoryBlock m_3888;
    SMemoryBlock m_38a8;
    SMemoryBlock m_38c8;
    SMemoryBlock m_mount;
    SMemoryBlock m_fallback;
    SNavResource m_resources[16];
    SExternalPoi m_poi;
};

struct SDatabasePosition {
    int m_longitude;
    int m_latitude;
    int m_height;
};

struct SScoutParameters {
    int m_0[21];
};

struct SDatabaseJob {
    int m_kind;
    int m_isAsynchronous;
    short m_group;
    SChunkList m_request;
    short m_layer;
    SDatabasePosition m_position;
    int m_64;
    unsigned int m_sections;
    unsigned int m_options;
    int m_from;
    int m_to;
    char m_name[32];
    int m_offset;
    int m_size;
    unsigned int m_minimum;
    int m_mode;
    SScoutParameters m_scout;
    int m_startTime;
    int m_endTime;
};

struct SNavJob : public SDatabaseJob {
    unsigned int m_status;
    int m_error;
    int m_232;
    short m_hasNavCd;
    int m_navCd;
    short m_chunk;
    SChunkList m_chunks;
    int m_time;
    SDatabasePosition m_start;
    int m_heading;
    SDatabasePosition m_destination;
    int m_destinationId;
    short m_destinationChunk;
    SChunkList m_destinations;
    int m_destinationTime;
    short m_364;
    short m_366;
    int m_version;
    int m_part;
};

#define NAV_BIT(value, bit) (((unsigned int)(value) >> (bit)) & 1)

extern SNavDatabase *navDatabase __asm__("d_09a5be94");
extern SNavJob navJob __asm__("d_09d22aa4");
extern int isNavJobActive __asm__("d_09d2360c");
extern const CNavTraceChannel navInfo __asm__("d_09a5be28");

inline int getDatabaseChunkCount()
{
    return xacHeader->m_chunkCount;
}

inline int getStartChunk()
{
    return navJob.m_chunk;
}

#endif
