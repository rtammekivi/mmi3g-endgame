/* cflags: -std=gnu99 -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-optimize-sibling-calls */
#include "xacLanes.h"
#include "xacTrace.h"
#include "xacVectors.h"

enum { WAY_OFFSET = 0x7ffe, NO_CHUNK = 0xffff };

#define XAC_SWAP(value) __asm__("swap.b %0, %0;" : "=r"(value) : "0"(value))

extern char g_linkMutex[] __asm__("d_09929a84");

int xacGetLaneLinks(const SXacLaneRecord *record, unsigned lane, unsigned side, SXacLaneLinks *links)
    __asm__("FUN_08f49458");

static inline unsigned xacReadShort(const char *data, unsigned offset)
{
    return XAC_BE16(*(const short *)(data + offset));
}

static inline short xacReadLaneLinks(const SXacLaneRecord *record, unsigned lane, unsigned side, SXacLaneLinks *links)
{
    const char *block;
    SXacBlockIndex index;
    unsigned way, offset, value;
    unsigned short chunk, target;
    int count;

    links->m_side = side;
    links->m_lane = lane;
    links->m_count = 0;
    links->m_way = 0;
    if (!record->m_count)
        return 0;
    if (!record->m_hasLinks)
        return 0;
    if (!(record->m_way & WAY_OFFSET))
        return -1;
    if (record->m_chunk == NO_CHUNK)
        return -1;
    if (!record->m_linkOffset)
        return -1;
    if (record->m_chunk != record->m_way >> 16)
        return -1;
    unsigned short number = record->m_chunk;
    block = (const char *)xacGetVectorBlock(number);
    if (!block)
        return -1;
    way = record->m_way & WAY_OFFSET;
    offset = record->m_linkOffset;
    if (XAC_BE16(((SXacVectorBlock *)block)->m_version) < 4)
        return 0;
    if (xacFindBlockIndex(block, &index))
        return -1;
    if (index.m_offsets) {
        unsigned slot = way >> 1;
        if (!slot || slot >= index.m_count)
            return -1;
        way = index.m_offsets[slot];
        XAC_SWAP(way);
        way = (unsigned short)way * 2;
    }
    if (offset < way)
        return -1;
    value = XAC_BE16(*(const short *)(block + offset - 2));
    if ((value >> 14 & 1) == 0)
        return -1;
    if (record->m_count != (value >> 10 & 15))
        return -1;
    links->m_way = record->m_way;
    target = way;
    chunk = number;
    count = 0;
    do {
        value = xacReadShort(block, offset);
        offset += 2;
        if (value >> 13 & 1) {
            target = xacReadShort(block, offset);
            offset += 2;
            if (target >> 14 & 1) {
                unsigned distance = *(const short *)(block + offset);
                XAC_SWAP(distance);
                chunk = (distance & 0x7fff) + XAC_BE16(((SXacVectorBlock *)block)->m_firstNumber);
                offset += 2;
            }
            target = (target & 0x3fff) * 2;
        }
        if ((value >> 4 & 15) == lane && (value >> 9 & 1) == side) {
            links->m_links[count].m_way = chunk << 16 | (target & WAY_OFFSET);
            links->m_links[count].m_lane = value & 15;
            links->m_links[count].m_side = value >> 8 & 1;
            links->m_links[count].m_isForced = value >> 12 & 1;
            count++;
        }
    } while (value >> 14 & 1);
    links->m_count = count;
    return 0;
}

int xacGetLaneLinks(const SXacLaneRecord *record, unsigned lane, unsigned side, SXacLaneLinks *links)
{
    int mark, result;

    if ((record == 0) | (links == 0))
        return -1;
    if (lane >= XAC_MAX_LANES)
        return -1;
    if (side > 1)
        return -1;
    xacLock(g_linkMutex);
    mark = xacCheckMark();
    if (mark < 0)
        goto failed;
    result = xacReadLaneLinks(record, lane, side, links);
    if (mark != xacCheckMark())
        goto failed;
    xacUnlock(g_linkMutex, 593);
    return result;
failed:
    xacUnlock(g_linkMutex, 598);
    return -1;
}
