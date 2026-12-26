/* cflags: -std=gnu99 -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-optimize-sibling-calls */
#include "xacLanes.h"
#include "xacTrace.h"
#include "xacVectors.h"

enum { WAY_OFFSET = 0x7ffe, NO_CHUNK = 0xffff };

#define XAC_SWAP32(value) \
    __asm__("swap.b %0, %0" : "=r"(value) : "0"(value)); \
    __asm__("swap.w %0, %0" : "=r"(value) : "0"(value)); \
    __asm__("swap.b %0, %0" : "=r"(value) : "0"(value))
#define XAC_SWAP(value) __asm__("swap.b %0, %0" : "=r"(value) : "0"(value))

typedef struct {
    unsigned char m_flags;
    char m_1;
    signed char m_extra;
    char m_3;
} SXacVectorKind;

typedef struct {
    char m_header[28];
    SXacVectorKind m_kinds[2048];
} SXacVectorKinds;

const SXacVectorKinds *xacVectorKinds(void) __asm__("FUN_08eb3874");

extern char g_laneMutex[] __asm__("d_09929a5c");

int xacGetLaneRecord(unsigned way, SXacLaneRecord *record) __asm__("FUN_08f490b4");

static inline unsigned short xacReadShort(const char *data, unsigned offset)
{
    short value = *(const short *)(data + offset);
    XAC_SWAP(value);
    return value;
}

static inline int xacFindLaneIndex(const char *block, unsigned version, const short **offsets, unsigned *count)
{
    if (version > 4) {
        unsigned indexVersion = XAC_BE16(((SXacVectorBlock *)block)->m_indexVersion);
        if (indexVersion == 1) {
            unsigned offset = XAC_BE32(((SXacVectorBlock *)block)->m_index);
            if (!offset)
                return -1;
            *offsets = (const short *)(block + offset);
            *count = XAC_BE16(((SXacVectorBlock *)block)->m_indexCount);
            return 0;
        }
        if (indexVersion != 0)
            return -1;
    }
    *offsets = 0;
    *count = 0;
    return 0;
}

static inline int xacGetLaneIndex(const char *block, unsigned version, SXacBlockIndex *index)
{
    return xacFindLaneIndex(block, version, &index->m_offsets, &index->m_count);
}

static inline short xacReadLaneRecord(unsigned id, SXacLaneRecord *record)
{
    const char *block;
    SXacBlockIndex index;
    unsigned position, version, layer, i;
    unsigned value;
    int laneSets, offset;
    unsigned kind, count, more;
    unsigned number;
    const char *entry;

    record->m_count = 0;
    record->m_way = 0;
    record->m_linkOffset = 0;
    record->m_chunk = NO_CHUNK;
    record->m_hasLinks = 0;
    number = id >> 16;
    block = (const char *)xacGetVectorBlock(number);
    if (!block)
        return -1;
    position = id;
    position &= WAY_OFFSET;
    version = XAC_BE16(((SXacVectorBlock *)block)->m_version);
    if (version < 4)
        return 0;
    layer = *(unsigned *)(block + 104);
    XAC_SWAP32(layer);
    record->m_level = layer;
    if (xacGetLaneIndex(block, version, &index))
        return -1;
    if (index.m_offsets) {
        unsigned slot = position >> 1;
        if (!slot || slot >= index.m_count)
            return -1;
        position = index.m_offsets[slot];
        XAC_SWAP(position);
        position = (unsigned short)position * 2;
    }
    unsigned char flags;
    unsigned char tag = block[position++];
    position++;
    tag &= 0xc0;
    if (tag != 0xc0)
        return -1;
    flags = block[position++];
    unsigned char second = block[position++];
    more = flags >> 6 & 1;
    if (more)
        position += 2;
    if ((flags >> 3 ^ 1) & 1) {
        kind = (flags & 7) << 8 | second;
        entry = (const char *)xacVectorKinds();
        if (!entry)
            return -1;
        entry += 28;
        entry += kind * 4;
        flags = entry[0];
        if (flags & 0x80) {
            flags = block[position];
            position += 2;
        }
        if (entry[2] & 0x80)
            position += 2;
        if ((flags >> 3 ^ 1) & 1)
            return 0;
        if (flags >> 6 & 1)
            position += 4;
        if (flags >> 4 & 1)
            position += 4;
        if (flags >> 5 & 1) {
            flags = block[position];
            position += 2;
            while (flags >> 6 & 1) {
                flags = block[position];
                position += 2;
            }
        }
    } else {
        unsigned saved = position;
        if (more)
            position -= 2;
        position -= 2;
        position -= ((flags & 7) << 8 | second) * 2;
        value = xacReadShort(block, position);
        position += 2;
        if (value >> 14 & 1)
            position += 2;
        kind = value & 0x7ff;
        entry = (const char *)xacVectorKinds();
        if (!entry)
            return -1;
        entry += 28;
        kind *= 4;
        unsigned char flags = entry[kind];
        if (flags & 0x80)
            flags = block[position];
        if ((flags >> 3 ^ 1) & 1)
            return 0;
        position = saved;
    }
    value = xacReadShort(block, position);
    position += 2;
    count = value >> 10 & 15;
    if (!count)
        return -1;
    laneSets = *(unsigned *)(block + 92);
    XAC_SWAP32(laneSets);
    if ((int)count > laneSets)
        return -1;
    record->m_count = count;
    offset = *(unsigned *)(block + 96);
    XAC_SWAP32(offset);
    {
        unsigned size = *(unsigned *)(block + offset + count * 4 - 4);
        XAC_SWAP32(size);
        offset += size;
    }

    offset += laneSets * 4;
    offset += (value & 0x3ff) * count * 4;
    for (i = 0; i < record->m_count; i++) {
        unsigned lanes = *(unsigned *)(block + offset);
        XAC_SWAP32(lanes);
        offset += 4;
        *(record->m_lanes + i) = lanes;
        if (!layer)
            *(record->m_lanes + i) = (lanes & 0x3c0000) << 10 | (lanes & 0x38000) << 9 | (lanes & 0x7000) << 8 | (lanes & 3) << 18
                | (lanes & 0xffc) >> 2;
    }
    record->m_way = id;
    record->m_chunk = number;
    record->m_linkOffset = position;
    if (value >> 14 & 1)
        record->m_hasLinks = 1;
    return 0;
}

int xacGetLaneRecord(unsigned way, SXacLaneRecord *record)
{
    int mark;
    int result = -1;

    if ((((unsigned short)way & WAY_OFFSET) == 0) | (record == 0))
        return -1;
    xacLock(g_laneMutex);
    mark = xacCheckMark();
    if (mark < 0)
        goto failed;
    result = xacReadLaneRecord(way, record);
    if (mark != xacCheckMark())
        goto failed;
    xacUnlock(g_laneMutex, 375);
    return result;
failed:
    xacUnlock(g_laneMutex, 380);
    return -1;
}
