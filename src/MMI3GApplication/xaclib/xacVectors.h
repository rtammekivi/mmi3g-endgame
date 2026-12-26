#ifndef XACVECTORS_H
#define XACVECTORS_H

#include "xacEndian.h"
#include "xacTypes.h"

typedef struct {
    char m_tag[2];
    char m_reserved2[0x10 - 2];
    unsigned m_size;
    unsigned short m_version;
    unsigned short m_layer;
    int m_right;
    int m_top;
    int m_left;
    int m_bottom;
    int m_originX;
    int m_originY;
    unsigned short m_vectors;
    unsigned short m_elements;
    unsigned short m_number;
    unsigned short m_firstNumber;
    char m_reserved38[0x40 - 0x38];
    unsigned short m_firstOffset;
    char m_reserved42[0x50 - 0x42];
    unsigned m_offset50;
    unsigned m_offset54;
    char m_reserved58[0x60 - 0x58];
    unsigned m_offset60;
    char m_reserved64[0x6c - 0x64];
    unsigned m_index;
    unsigned short m_indexCount;
    unsigned short m_indexVersion;
    char m_reserved74[0x7c - 0x74];
    unsigned m_end;
} SXacVectorBlock;

typedef struct {
    int m_words[3];
} SXacVectorHead;

typedef struct {
    unsigned m_id;
    SXacVectorHead m_head;
    int m_words[10];
} SXacVector;

typedef struct {
    SXacVectorHead m_head;
    SXacVector m_vector;
    short m_count;
    SXacVector m_next[10];
} SXacVectorInfo;

SXacVectorBlock *xacGetVectorBlock(unsigned number) __asm__("FUN_08eb3bb0");

static inline int xacGetBlockIndex(const char *block, const short **offsets, unsigned *count)
{
    if (XAC_BE16(((SXacVectorBlock *)block)->m_version) > 4) {
        unsigned version = XAC_BE16(((SXacVectorBlock *)block)->m_indexVersion);
        if (version == 1) {
            unsigned offset = XAC_BE32(((SXacVectorBlock *)block)->m_index);
            if (!offset)
                return -1;
            *offsets = (const short *)(block + offset);
            *count = XAC_BE16(((SXacVectorBlock *)block)->m_indexCount);
            return 0;
        }
        if (version != 0)
            return -1;
    }
    *offsets = 0;
    *count = 0;
    return 0;
}

typedef struct {
    const short *m_offsets;
    unsigned m_count;
} SXacBlockIndex;

static inline int xacFindBlockIndex(const char *block, SXacBlockIndex *index)
{
    return xacGetBlockIndex(block, &index->m_offsets, &index->m_count);
}

#endif
