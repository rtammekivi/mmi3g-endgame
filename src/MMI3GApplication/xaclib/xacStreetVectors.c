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
int xacGetVectorKind(const SXacVectorBlock *block, unsigned offset) __asm__("FUN_082732c0");
int xacReadVectorAt(SXacGlobals *state, const SXacVectorBlock *block, unsigned number, unsigned offset, int direction,
                    SXacVectorInfo *info, int mode) __asm__("FUN_08272ef4");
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

int xacScanStreetVectors(SXacGlobals *state, SXacStreetReader *reader, SXacVectorInfo *info, SXacStreetChunk *chunk)
{
    const SXacVectorBlock *block;
    int isWanted;
    const signed char *codes = (const signed char *)chunk->m_blocks + reader->m_blockOffset;
    const char *data = chunk->m_vectors + reader->m_offset;
    const char *end = chunk->m_vectors + reader->m_end;
    int index = reader->m_index;
    signed char code;
    unsigned short offset;

    for (;;) {
        if (data >= end + reader->m_length) {
            if (reader->m_length & 3)
                data += 4 - reader->m_length % 4;
            reader->m_block = *data++ << 8;
            reader->m_block |= (unsigned char)*data++;
            if (reader->m_block == 0xffff)
                return -1;
            data += 2;
            reader->m_block += reader->m_firstBlock;
            reader->m_length = (unsigned char)*data++ << 8;
            reader->m_length = (reader->m_length | (unsigned char)*data++) << 8;
            reader->m_length = (reader->m_length | (unsigned char)*data++) << 8;
            reader->m_length |= (unsigned char)*data++;
            end = data;
            block = 0;
            if (reader->m_block == reader->m_wanted)
                block = xacGetVectorBlock(reader->m_block);
            if ((reader->m_block == reader->m_wanted && !block) || reader->m_block > reader->m_wanted) {
                if (*codes >= 0)
                    return -1;
                reader->m_wanted = *codes & 127;
                if (reader->m_wanted <= 125)
                    codes++;
                else if (reader->m_wanted == 126)
                    codes += 2;
                else if (reader->m_wanted == 127)
                    codes += 3;
                xacReadBlockCode((const char *)codes, &reader->m_wanted);
                reader->m_wanted += reader->m_firstBlock;
            }
            if (reader->m_block < reader->m_wanted)
                data += reader->m_length;
            continue;
        }
        code = *data;
        if (code < 0) {
            if (reader->m_count > 0x8000) {
                data++;
                index = ((unsigned char)code & 127) << 8;
                index |= (unsigned char)*data++;
                index = index << 8;
                index |= (unsigned char)*data++;
            } else {
                data++;
                index = ((unsigned char)code & 127) << 8;
                index |= (unsigned char)*data++;
            }
            reader->m_index = index;
            continue;
        }
        if (reader->m_block != reader->m_wanted || index != xacNameIndex(reader->m_name)) {
            data += 2;
            continue;
        }
        offset = *data++ << 8;
        offset |= (unsigned char)*data++;
        block = xacGetVectorBlock(reader->m_block);
        if (!block) {
            xacTrace(s_noBlock, index, offset);
            return -1;
        }
        isWanted = 1;
        if (reader->m_lowest >= 0 || reader->m_highest >= 0) {
            int kind = xacGetVectorKind(block, offset);
            if (reader->m_lowest >= 0)
                if (reader->m_lowest > kind)
                    isWanted = 0;
            if (reader->m_highest >= 0)
                if (reader->m_highest < kind)
                    isWanted = 0;
            if (!isWanted)
                continue;
        }
        reader->m_vector = reader->m_block << 16 | (offset & 0x7ffe);
        if (!xacReadVectorAt(state, block, reader->m_block, offset, 1, info, 0)) {
            reader->m_blockOffset = (const char *)codes - chunk->m_blocks;
            reader->m_end = end - chunk->m_vectors;
            reader->m_offset = data - chunk->m_vectors;
            return 0;
        }
    }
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
