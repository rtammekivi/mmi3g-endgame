/* cflags: -std=gnu99 -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-optimize-sibling-calls */
#include "xacHouse.h"

extern const char s_noVector[] __asm__("s_09929c7c");
extern const char s_noBlock[] __asm__("s_09929cbc");
extern const char s_nextStale[] __asm__("s_09929d08");
extern const char s_nextChanged[] __asm__("s_09929d3c");
extern const char s_firstStale[] __asm__("s_09929d6c");
extern const char s_firstChanged[] __asm__("s_09929da0");
extern char g_nextVectorMutex[] __asm__("d_09929e30");
extern char g_firstVectorMutex[] __asm__("d_09929e58");

static inline const char *xacSkipVector(const char *data)
{
    unsigned char flags = *data;
    return (flags >> 6) & 1 ? (data[2] < 0 ? data + 4 : data + 3) : ((flags >> 5) & 1 ? data + 2 : data + 1);
}

int xacReadHouseVector(SXacHouse *house, unsigned *vector)
{
    const char *data;
    unsigned char flags;
    unsigned part;
    unsigned short block, offset;

    XAC_ASSERT(vector, 999);
    if (!house) {
        xacAssertFailed(0, XAC_SOURCE_FILE, 1000);
        return -1;
    }
    if (!vector)
        return -1;
again:
    if (house->m_version <= 2) {
        block = (house->m_vector[0] & 127) << 8;
        block |= (unsigned char)house->m_vector[1];
        block += house->m_firstBlock;
        if (!xacGetVectorBlock(block)) {
            if (*house->m_vector >= 0) {
                xacTrace(s_noVector, house->m_name);
                goto failed;
            }
            house->m_vector += 4;
            xacTrace(s_noBlock, house->m_name);
            goto again;
        }
        data = house->m_vector + 2;
        offset = (*data++ & 127) << 8;
        offset |= *data & 254;
    } else {
    data = house->m_vector;
    flags = *data;
    if ((flags >> 6) & 1) {
        offset = (flags & 63) << 8;
        offset |= (unsigned char)data[1];
        offset <<= 1;
        part = (unsigned char)data[2];
        if (data[2] < 0) {
            block = (part & 127) << 8;
            block |= (unsigned char)data[3];
        } else {
            block = part & 127;
        }
    } else {
        if (house->m_vectorBlock == -1 || house->m_vectorOffset == -1)
            goto failed;
        block = house->m_vectorBlock;
        if ((flags >> 5) & 1) {
            offset = (flags & 31) << 8;
            offset |= (unsigned char)data[1];
            offset -= 4096;
        } else {
            offset = (flags & 31) - 16;
        }
        offset <<= 1;
        offset += house->m_vectorOffset;
    }
    house->m_vectorBlock = block;
    house->m_vectorOffset = offset;
    block += house->m_firstBlock;
    if (!xacGetVectorBlock(block)) {
    if (*house->m_vector >= 0) {
        xacTrace(s_noVector, house->m_name);
        goto failed;
    }
    house->m_vector = xacSkipVector(house->m_vector);
    xacTrace(s_noBlock, house->m_name);
    goto again;
    }
    }
    *vector = block << 16 | (offset & 0x7ffe);
    return 0;
failed:
    *vector = 0;
    return -1;
}

int xacGetNextHouseVector(SXacHouse *house, unsigned *vector)
{
    const char *data;

    XAC_ASSERT(vector, 1141);
    if (!house) {
        xacAssertFailed(0, XAC_SOURCE_FILE, 1142);
        return -1;
    }
    if (!vector)
        return -1;
    *vector = 0;
    xacLock(g_nextVectorMutex);
    if (house->m_mark != xacCheckMark()) {
        xacTrace(s_nextStale, house->m_name);
        goto failed;
    }
    if (xacRefreshHouse(house))
        goto failed;
    house->m_next = house->m_base + house->m_nextOffset;
    house->m_end = house->m_base + house->m_endOffset;
    house->m_vectors = house->m_base + house->m_vectorsOffset;
    house->m_vector = house->m_base + house->m_vectorPosition;
    data = house->m_vector;
    if (house->m_version <= 2) {
        if (*data >= 0)
            goto failed;
        house->m_vector = data + 4;
    } else {
        if (*data >= 0)
            goto failed;
        house->m_vector = xacSkipVector(data);
    }
    if (xacReadHouseVector(house, vector))
        goto failed;
    house->m_vectorsOffset = house->m_vectors - house->m_base;
    house->m_vectorPosition = house->m_vector - house->m_base;
    if (house->m_mark != xacCheckMark()) {
        xacTrace(s_nextChanged, house->m_name);
        goto failed;
    }
    xacUnlock(g_nextVectorMutex, 1199);
    return 0;
failed:
    xacUnlock(g_nextVectorMutex, 1204);
    return -1;
}

int xacGetFirstHouseVector(SXacHouse *house, unsigned *vector)
{
    XAC_ASSERT(vector, 1218);
    if (!house) {
        xacAssertFailed(0, XAC_SOURCE_FILE, 1219);
        return -1;
    }
    if (!vector)
        return -1;
    *vector = 0;
    xacLock(g_firstVectorMutex);
    if (house->m_mark != xacCheckMark()) {
        xacTrace(s_firstStale, house->m_name);
        goto failed;
    }
    if (xacRefreshHouse(house))
        goto failed;
    house->m_next = house->m_base + house->m_nextOffset;
    house->m_end = house->m_base + house->m_endOffset;
    house->m_vectors = house->m_base + house->m_vectorsOffset;
    house->m_vector = house->m_vectors;
    house->m_vectorBlock = house->m_block;
    house->m_vectorOffset = house->m_offset;
    if (xacReadHouseVector(house, vector))
        goto failed;
    house->m_vectorsOffset = house->m_vectors - house->m_base;
    house->m_vectorPosition = house->m_vector - house->m_base;
    if (house->m_mark != xacCheckMark()) {
        xacTrace(s_firstChanged, house->m_name);
        goto failed;
    }
    xacUnlock(g_firstVectorMutex, 1262);
    return 0;
failed:
    xacUnlock(g_firstVectorMutex, 1267);
    return -1;
}
