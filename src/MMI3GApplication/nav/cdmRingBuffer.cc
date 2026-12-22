/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin */
/* asmtree-syms: memcpy=0x08049910 */
#include "cdmRingBuffer.h"

extern "C" void *memcpy(void *to, const void *from, unsigned int size);

static inline void notify(SRingBuffer *ring, int event, int result, int tag, const void *data, unsigned int length)
{
    if (ring && ring->m_callback)
        ring->m_callback(ring, event, result, tag, data, length);
}

static inline unsigned int getNext(const SRingBuffer *ring, unsigned int index)
{
    index++;
    if (index >= ring->m_count)
        index = 0;
    return index;
}

int putRingItem(SRingBuffer *ring, const void *data, unsigned int length, int tag, int timeout, TRingWait wait)
{
    if (!ring)
        return RING_INVALID_PARAMETER;
    if (!data) {
        notify(ring, RING_PUT, RING_INVALID_PARAMETER, tag, data, length);
        return RING_INVALID_PARAMETER;
    }
    if (!ring->m_count) {
        notify(ring, RING_PUT, RING_NOT_INITIALIZED, tag, data, length);
        return RING_NOT_INITIALIZED;
    }
    if (!length || length > ring->m_itemSize) {
        notify(ring, RING_PUT, RING_INVALID_SIZE, tag, data, length);
        return RING_INVALID_SIZE;
    }
    unsigned int write = ring->m_write;
    if (ring->m_count <= write) {
        notify(ring, RING_PUT, RING_CORRUPT, tag, data, length);
        return RING_CORRUPT;
    }
    unsigned int next = getNext(ring, write);
    while (next == ring->m_read) {
        if (!timeout) {
            notify(ring, RING_PUT, RING_TIMEOUT, tag, data, length);
            return RING_TIMEOUT;
        }
        if (wait)
            wait(1);
        if (timeout > 0)
            timeout--;
    }
    if (ring->m_lengths)
        ring->m_lengths[write] = length;
    if (ring->m_tags)
        ring->m_tags[write] = tag;
    write *= ring->m_itemSize;
    memcpy(ring->m_data + write, data, length);
    ring->m_write = next;
    notify(ring, RING_PUT, RING_OK, tag, data, length);
    return RING_OK;
}

int removeRingItem(SRingBuffer *ring)
{
    if (!ring)
        return RING_INVALID_PARAMETER;
    if (!ring->m_count) {
        notify(ring, RING_REMOVE, RING_NOT_INITIALIZED, 0, 0, 0);
        return RING_NOT_INITIALIZED;
    }
    unsigned int read = ring->m_read;
    if (ring->m_count <= read) {
        notify(ring, RING_REMOVE, RING_CORRUPT, 0, 0, 0);
        return RING_CORRUPT;
    }
    if (read == ring->m_write) {
        notify(ring, RING_REMOVE, RING_EMPTY, 0, 0, 0);
        return RING_EMPTY;
    }
    ring->m_read = getNext(ring, read);
    notify(ring, RING_REMOVE, RING_OK, 0, 0, 0);
    return RING_OK;
}

int getRingItem(SRingBuffer *ring, void *data, unsigned int size, unsigned int *length, int *tag, int timeout,
    TRingWait wait)
{
    int result = RING_OK;
    if (!ring)
        return RING_INVALID_PARAMETER;
    if (!data) {
        result = RING_INVALID_PARAMETER;
        notify(ring, RING_GET, result, 0, data, 0);
        return result;
    }
    if (!ring->m_count) {
        notify(ring, RING_GET, RING_NOT_INITIALIZED, 0, 0, 0);
        return RING_NOT_INITIALIZED;
    }
    unsigned int read = ring->m_read;
    if (ring->m_count <= read) {
        notify(ring, RING_GET, RING_CORRUPT, 0, 0, 0);
        return RING_CORRUPT;
    }
    while (read == ring->m_write) {
        if (!timeout) {
            notify(ring, RING_GET, RING_TIMEOUT, 0, 0, 0);
            return RING_TIMEOUT;
        }
        if (wait)
            wait(1);
        if (timeout > 0)
            timeout--;
    }
    unsigned int used = ring->m_lengths ? ring->m_lengths[read] : ring->m_itemSize;
    if (tag) {
        if (ring->m_tags)
            *tag = ring->m_tags[read];
        else
            *tag = 0;
    }
    if (used > size) {
        result = RING_INVALID_SIZE;
        used = size;
    }
    if (length)
        *length = used;
    memcpy(data, ring->m_data + read * ring->m_itemSize, used);
    ring->m_read = getNext(ring, read);
    notify(ring, RING_GET, result, tag ? *tag : 0, data, length ? *length : 0);
    return result;
}

int peekRingItem(SRingBuffer *ring, void *data, unsigned int size, unsigned int *length, int *tag)
{
    if (!ring)
        return RING_INVALID_PARAMETER;
    if (!data) {
        notify(ring, RING_PEEK, RING_INVALID_PARAMETER, 0, data, 0);
        return RING_INVALID_PARAMETER;
    }
    if (!ring->m_count) {
        notify(ring, RING_PEEK, RING_NOT_INITIALIZED, 0, 0, 0);
        return RING_NOT_INITIALIZED;
    }
    unsigned int read = ring->m_read;
    if (ring->m_count <= read) {
        notify(ring, RING_PEEK, RING_CORRUPT, 0, 0, 0);
        return RING_CORRUPT;
    }
    if (read == ring->m_write) {
        notify(ring, RING_PEEK, RING_EMPTY, 0, 0, 0);
        return RING_EMPTY;
    }
    unsigned int used = ring->m_lengths ? ring->m_lengths[read] : ring->m_itemSize;
    if (tag) {
        if (ring->m_tags)
            *tag = ring->m_tags[read];
        else
            *tag = 0;
    }
    if (used > size)
        used = size;
    if (length)
        *length = used;
    if (used)
        memcpy(data, ring->m_data + read * ring->m_itemSize, used);
    notify(ring, RING_PEEK, RING_OK, tag ? *tag : 0, data, length ? *length : 0);
    return RING_OK;
}

int hasRingSpace(const SRingBuffer *ring)
{
    return ring->m_read != getNext(ring, ring->m_write);
}
