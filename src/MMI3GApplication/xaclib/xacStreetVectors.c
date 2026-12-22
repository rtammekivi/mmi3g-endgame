/* cflags: -std=gnu99 -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-optimize-sibling-calls */

#include "xacTrace.h"
#include "xacVectors.h"

#define XAC_NO_NAME 0x3ffff

extern const char s_noCenter[] __asm__("s_09432758");
extern const char s_noTables[] __asm__("s_09432794");
extern const char s_badIndex[] __asm__("s_094327d8");
extern const char s_noReference[] __asm__("s_09432818");
extern const char s_notDecoded[] __asm__("s_09432850");
extern const char s_noStreetVector[] __asm__("s_09432884");
extern const char s_noBlock[] __asm__("s_0943271c");

typedef struct {
    unsigned char m_type;
    signed char m_flags;
} SXacStreetEntry;

typedef struct {
    char m_pad0[16];
    short m_firstBlock;
    char m_pad18[32 - 18];
    const SXacStreetEntry *m_entries;
    char m_pad36[56 - 36];
    const char *m_blocks;
    char m_pad60[4];
    int m_count;
    char m_pad68[80 - 68];
    const char *m_vectors;
    char m_pad84[200 - 84];
} SXacStreetChunk;

typedef struct {
    int m_0;
    int m_4;
    int m_8;
    char m_pad12[3916 - 12];
    const char *m_blocks[16];
} SXacStreetNames;

typedef struct SXacStreetReader {
    int m_0;
    int (*m_next)(SXacGlobals *state, struct SXacStreetReader *reader, SXacVectorInfo *info);
    int m_8;
    short m_lowest;
    short m_highest;
    unsigned m_vector;
    unsigned m_name;
    int m_24;
    int m_blockOffset;
    int m_offset;
    int m_36;
    int m_end;
    int m_length;
    short m_firstBlock;
    unsigned short m_wanted;
    unsigned short m_block;
    int m_count;
    int m_index;
} SXacStreetReader;

int xacReadStreetChunk(SXacGlobals *state, unsigned name, int parts, SXacStreetChunk *chunk) __asm__("FUN_08278740");
SXacStreetNames *xacReadStreetNames(SXacGlobals *state, SXacStreetChunk *chunk, unsigned name,
                                    int parts) __asm__("FUN_08279190");
int xacNameIndex(unsigned name) __asm__("FUN_08282844");
int xacNextStreetVector(SXacGlobals *state, SXacStreetReader *reader, SXacVectorInfo *info) __asm__("FUN_08271bcc");
int xacScanStreetVectors(SXacGlobals *state, SXacStreetReader *reader, SXacVectorInfo *info,
                         SXacStreetChunk *chunk) __asm__("FUN_08271914");
int xacFirstStreetVector(SXacGlobals *state, SXacStreetReader *reader, SXacVectorInfo *info) __asm__("FUN_08271c18");

static inline void xacReadBlockCode(const char *data, unsigned short *value)
{
    *value = *data & 127;
    if (*value == 126) {
        *value = (unsigned char)data[1] + 126;
    } else if (*value == 127) {
        *value = (data[1] & 127) << 8;
        *value |= (unsigned char)data[2];
    }
}

static inline const SXacStreetEntry *xacGetEntry(const SXacStreetChunk *chunk, int index)
{
    const SXacStreetEntry *entry = chunk->m_entries;
    entry += index;
    return entry;
}

int xacFirstStreetVector(SXacGlobals *state, SXacStreetReader *reader, SXacVectorInfo *info)
{
    SXacStreetChunk chunk;
    unsigned name = reader->m_name;
    SXacStreetNames *names;
    const char *data;
    int index;

    if ((name & 0xf0000000) != 0x80000000) {
        xacTrace(s_noCenter, name);
        return -1;
    }
    if (xacReadStreetChunk(state, name, 3, &chunk)) {
        xacTrace(s_noTables, name);
        return -1;
    }
    index = xacNameIndex(name);
    if (index >= chunk.m_count) {
        xacTrace(s_badIndex, chunk.m_count, name);
        return -1;
    }
    if (xacGetEntry(&chunk, index)->m_flags >= 0) {
        xacTrace(s_noReference, name);
        return -1;
    }
    names = xacReadStreetNames(state, &chunk, name, 66);
    if (!names) {
        xacTrace(s_notDecoded, name);
        return -1;
    }
    if (!names->m_blocks[name & 15]) {
        xacTrace(s_noStreetVector, name);
        return -1;
    }
    reader->m_next = xacNextStreetVector;
    data = names->m_blocks[name & 15];
    reader->m_24 = names->m_8;
    reader->m_lowest = -1;
    reader->m_highest = -1;
    reader->m_firstBlock = chunk.m_firstBlock;
    reader->m_vector = 0;
    reader->m_length = 0;
    xacReadBlockCode(data, &reader->m_wanted);
    reader->m_wanted += reader->m_firstBlock;
    reader->m_block = 0;
    reader->m_count = chunk.m_count;
    reader->m_index = XAC_NO_NAME;
    reader->m_blockOffset = data - chunk.m_blocks;
    reader->m_end = 0;
    reader->m_offset = 0;
    return xacScanStreetVectors(state, reader, info, &chunk);
}
