#ifndef NAVDATABASE_H
#define NAVDATABASE_H

#include "navLists.h"
#include "xacDatabase.h"

enum { MAX_RESOURCES = 16, NAV_JOB_SIZE = 224 };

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

struct SNavDatabase {
    int m_0[4];
    char m_language[4];
    SChunkList m_kept;
    SChunkList m_visited;
    int m_96;
    unsigned int m_flags;
    char m_104[14176];
    SMemoryBlock m_restart;
    SMemoryBlock m_37e8;
    SMemoryBlock m_3808;
    SMemoryBlock m_3828;
    SMemoryBlock m_transfer;
    SMemoryBlock m_3868;
    char m_3888[160];
    SNavResource m_resources[16];
    SExternalPoi m_poi;
};

struct SNavJob {
    int m_kind;
    char m_4[6];
    SChunkList m_request;
    char m_48[20];
    unsigned int m_sections;
    unsigned int m_options;
    char m_76[148];
    unsigned int m_status;
    int m_error;
    char m_232[4];
    short m_hasListener;
    void *m_listener;
    short m_chunk;
    SChunkList m_chunks;
    char m_284[88];
    void *m_result;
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
