#ifndef XACHOUSE_H
#define XACHOUSE_H

#include "xacEndian.h"
#include "xacTrace.h"
#include "xacVectors.h"

typedef struct {
    unsigned m_name;
    short m_version;
    const char *m_base;
    int m_12;
    int m_count;
    const char *m_index;
    int m_24;
    int m_size;
    int m_mark;
    short m_firstBlock;
    const char *m_next;
    int m_nextOffset;
    const char *m_end;
    int m_endOffset;
    unsigned char m_leftKind;
    unsigned char m_rightKind;
    unsigned char m_extra;
    int m_leftFirst;
    int m_leftLast;
    int m_rightFirst;
    int m_rightLast;
    short m_block;
    short m_offset;
    short m_nextBlock;
    short m_nextVectorOffset;
    short m_vectorBlock;
    short m_vectorOffset;
    const char *m_vectors;
    int m_vectorsOffset;
    const char *m_vector;
    int m_vectorPosition;
} SXacHouse;

extern const char s_houseSource[] __asm__("s_09929b14");
#define XAC_SOURCE_FILE s_houseSource

unsigned xacReadLong(const char *data) __asm__("FUN_08277f0a");
int xacRefreshHouse(SXacHouse *house) __asm__("FUN_0827f9c4");
int xacParseHouse(SXacHouse *house) __asm__("FUN_08f498fc");
int xacGetNextHouse(SXacHouse *house) __asm__("FUN_08f49ec0");
int xacGetFirstHouse(SXacHouse *house, unsigned name) __asm__("FUN_08f49f9c");
int xacHasHouseNumber(const SXacHouse *house, int number) __asm__("FUN_08f4a1b4");
int xacReadHouseVector(SXacHouse *house, unsigned *vector) __asm__("FUN_08f4a374");
int xacGetNextHouseVector(SXacHouse *house, unsigned *vector) __asm__("FUN_08f4a564");
int xacGetFirstHouseVector(SXacHouse *house, unsigned *vector) __asm__("FUN_08f4a6c8");

#endif
