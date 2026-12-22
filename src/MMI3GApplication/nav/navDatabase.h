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

struct SNavExternalData {
    int m_0[3];
    const char *m_data;
    int m_16[7];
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
    char m_104[14528];
    SNavResource m_resources[16];
    char m_poiFile[84];
    SNavExternalData m_poiData;
};

struct SNavJob {
    int m_kind;
    char m_4[220];
    unsigned int m_status;
    char m_228[16];
    short m_chunk;
    SChunkList m_chunks;
};

#define NAV_BIT(value, bit) (((unsigned int)(value) >> (bit)) & 1)

extern SNavDatabase *navDatabase __asm__("d_09a5be94");
extern SNavJob navJob __asm__("d_09d22aa4");
extern int isNavJobActive __asm__("d_09d2360c");
extern const CNavTraceChannel navInfo __asm__("d_09a5be28");

#endif
