/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin */
#include "cdmRingBuffer.h"

int createRing(SRingBuffer *ring, unsigned int count, unsigned int itemSize, unsigned int *lengths, int *tags, char *data,
    int first, int second, TRingCallback callback)
{
    if (!ring)
        return RING_INVALID_PARAMETER;
    ring->m_read = 0;
    ring->m_tags = tags;
    ring->m_count = 0;
    ring->m_0 = first;
    ring->m_data = 0;
    ring->m_4 = second;
    ring->m_write = 0;
    ring->m_itemSize = itemSize;
    ring->m_lengths = lengths;
    ring->m_callback = callback;
    if (!data || !count) {
        if (callback)
            callback(ring, RING_CREATE, RING_INVALID_SIZE, 0, 0, 0);
        return RING_INVALID_SIZE;
    }
    ring->m_data = data;
    ring->m_count = count;
    int result = RING_OK;
    if (callback)
        callback(ring, RING_CREATE, result, 0, 0, 0);
    return result;
}
