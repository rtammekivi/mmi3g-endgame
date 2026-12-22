/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: memcpy=0x08049910 */
#include "navDataQueue.h"


enum {
    EVENT_WRITE = 1,
    EVENT_RELEASE,
    EVENT_PEEK,
    EVENT_READ,
    EVENT_INITIALIZE
};

enum {
    RESULT_OK = 0,
    RESULT_TOO_SMALL = -1,
    RESULT_TIMEOUT = -2,
    RESULT_PARAMETER = -4,
    RESULT_EMPTY = -6,
    RESULT_UNINITIALIZED = -7
};

enum {
    SPACE_NONE,
    SPACE_BEHIND,
    SPACE_FRONT
};

enum {
    FLAG_RESERVED = 1,
    FLAG_WRAPPED = 2
};

enum {
    SIZE_FIELD = 4,
    FOREVER = -1
};

int navQueue_notify(SNavDataQueue *queue, int event, int result, const void *data, unsigned size)
{
    if (queue && queue->m_handler)
        queue->m_handler(queue, event, result, 0, data, data ? size : 0);
    return result;
}

int navQueue_initialize(SNavDataQueue *queue, void *storage, unsigned size, const char *name, int id, NavQueueHandler handler)
{
    if (!queue)
        return RESULT_PARAMETER;
    if (queue->m_isInitialized)
        return RESULT_OK;
    muxInitialize(&queue->m_mutex);
    muxLock(&queue->m_mutex, FOREVER);
    queue->m_storage = (char *)storage;
    queue->m_size = size;
    queue->m_count = 0;
    queue->m_writeOffset = 0;
    queue->m_readOffset = 0;
    queue->m_isInitialized = 1;
    queue->m_flags = 0;
    queue->m_name = name;
    queue->m_id = id;
    queue->m_handler = handler;
    muxUnlock(&queue->m_mutex);
    return navQueue_notify(queue, EVENT_INITIALIZE, RESULT_OK, 0, 0);
}

int navQueue_isValid(SNavDataQueue *const queue)
{
    int isValid = 0;
    if (queue && queue->m_isInitialized)
        isValid = 1;
    return isValid;
}

void *navQueue_reserve(SNavDataQueue *queue, unsigned size)
{
    char *data = 0;
    if (queue && queue->m_isInitialized) {
        muxLock(&queue->m_mutex, FOREVER);
        int isFree = !(queue->m_flags & FLAG_RESERVED);
        if (isFree) {
            unsigned flags = queue->m_flags & ~FLAG_WRAPPED;
            queue->m_flags = flags;
            switch (navQueue_findSpace(queue, alignSize(size) + SIZE_FIELD)) {
            case SPACE_BEHIND:
                data = queue->m_storage + queue->m_writeOffset + SIZE_FIELD;
                queue->m_flags = flags | FLAG_RESERVED;
                break;
            case SPACE_FRONT:
                data = queue->m_storage + SIZE_FIELD;
                queue->m_flags = flags | FLAG_RESERVED | FLAG_WRAPPED;
                break;
            }
        }
        muxUnlock(&queue->m_mutex);
    }
    return data;
}

unsigned navQueue_freeSize(SNavDataQueue *queue)
{
    unsigned size = 0;
    if (queue && queue->m_isInitialized) {
        muxLock(&queue->m_mutex, FOREVER);
        if (queue->m_writeOffset < queue->m_readOffset) {
            size = queue->m_readOffset - queue->m_writeOffset;
        } else {
            size = queue->m_size - queue->m_writeOffset;
            if (size < queue->m_readOffset)
                size = queue->m_readOffset;
        }
        muxUnlock(&queue->m_mutex);
    }
    return size > SIZE_FIELD ? size - SIZE_FIELD : 0;
}

unsigned navQueue_readSize(SNavDataQueue *queue, int isConsumed)
{
    unsigned size = 0;
    if (queue) {
        unsigned offset = queue->m_readOffset;
        if (offset + SIZE_FIELD > queue->m_size)
            offset = 0;
        memcpy(&size, queue->m_storage + offset, SIZE_FIELD);
        if (offset && !size) {
            offset = 0;
            memcpy(&size, queue->m_storage, SIZE_FIELD);
        }
        if (isConsumed)
            queue->m_readOffset = offset + SIZE_FIELD;
    }
    return size;
}

int navQueue_release(SNavDataQueue *queue)
{
    if (!queue)
        return RESULT_PARAMETER;
    if (!queue->m_isInitialized)
        return navQueue_notify(queue, EVENT_RELEASE, RESULT_UNINITIALIZED, 0, 0);
    if (!queue->m_count)
        return navQueue_notify(queue, EVENT_RELEASE, RESULT_EMPTY, 0, 0);
    muxLock(&queue->m_mutex, FOREVER);
    queue->m_readOffset += alignSize(navQueue_readSize(queue, 1));
    --queue->m_count;
    muxUnlock(&queue->m_mutex);
    return navQueue_notify(queue, EVENT_RELEASE, RESULT_OK, 0, 0);
}

void *navQueue_peek(SNavDataQueue *queue, unsigned *size)
{
    char *data = 0;
    if (queue) {
        if (queue->m_isInitialized) {
            if (size) {
                if (queue->m_count) {
                    muxLock(&queue->m_mutex, FOREVER);
                    *size = navQueue_readSize(queue, 0);
                    int isWrapped = 0;
                    if (queue->m_readOffset + SIZE_FIELD > queue->m_size || !*(int *)(queue->m_storage + queue->m_readOffset))
                        isWrapped = 1;
                    char *entry;
                    if (isWrapped == 1)
                        entry = queue->m_storage;
                    else
                        entry = queue->m_storage + queue->m_readOffset;
                    data = entry + SIZE_FIELD;
                    muxUnlock(&queue->m_mutex);
                    navQueue_notify(queue, EVENT_PEEK, RESULT_OK, data, *size);
                } else {
                    navQueue_notify(queue, EVENT_PEEK, RESULT_EMPTY, 0, 0);
                }
            } else {
                navQueue_notify(queue, EVENT_PEEK, RESULT_PARAMETER, 0, 0);
            }
        } else {
            navQueue_notify(queue, EVENT_PEEK, RESULT_UNINITIALIZED, 0, 0);
        }
    }
    return data;
}

void navQueue_copyData(SNavDataQueue *queue, void *target, unsigned size, int isConsumed)
{
    if (queue && target) {
        memcpy(target, queue->m_storage + queue->m_readOffset, size);
        if (isConsumed)
            queue->m_readOffset += alignSize(size);
    }
}

int navQueue_copy(SNavDataQueue *queue, void *target, unsigned size, unsigned *count)
{
    if (!queue)
        return RESULT_PARAMETER;
    if (!queue->m_isInitialized)
        return RESULT_UNINITIALIZED;
    if (target && size && count) {
        *count = 0;
        muxLock(&queue->m_mutex, FOREVER);
        if (queue->m_count) {
            unsigned readOffset = queue->m_readOffset;
            unsigned copied = navQueue_readSize(queue, 1);
            *count = copied;
            if (copied > size)
                copied = size;
            navQueue_copyData(queue, target, copied, 0);
            queue->m_readOffset = readOffset;
            muxUnlock(&queue->m_mutex);
            return RESULT_OK;
        }
        muxUnlock(&queue->m_mutex);
        return RESULT_EMPTY;
    }
    return RESULT_PARAMETER;
}

int navQueue_read(SNavDataQueue *queue, void *target, unsigned size, unsigned *count, int timeout, NavQueueIdle idle)
{
    if (!queue)
        return RESULT_PARAMETER;
    if (!queue->m_isInitialized)
        return navQueue_notify(queue, EVENT_READ, RESULT_UNINITIALIZED, 0, 0);
    if (!count || !target || (timeout && !idle))
        return navQueue_notify(queue, EVENT_READ, RESULT_PARAMETER, 0, 0);
    *count = 0;
    for (;;) {
        muxLock(&queue->m_mutex, FOREVER);
        if (queue->m_count) {
            *count = navQueue_readSize(queue, 0);
            if (size < *count) {
                muxUnlock(&queue->m_mutex);
                return navQueue_notify(queue, EVENT_READ, RESULT_TOO_SMALL, 0, 0);
            }
            *count = navQueue_readSize(queue, 1);
            navQueue_copyData(queue, target, *count, 1);
            --queue->m_count;
            muxUnlock(&queue->m_mutex);
            return navQueue_notify(queue, EVENT_READ, RESULT_OK, target, *count);
        }
        muxUnlock(&queue->m_mutex);
        if (timeout != FOREVER && --timeout < 0)
            return navQueue_notify(queue, EVENT_READ, RESULT_TIMEOUT, 0, 0);
        if (idle)
            idle(1);
    }
}

int navQueue_commit(SNavDataQueue *queue, unsigned size)
{
    char *data = 0;
    if (!queue)
        return RESULT_PARAMETER;
    if (!queue->m_isInitialized)
        return navQueue_notify(queue, EVENT_WRITE, RESULT_UNINITIALIZED, 0, 0);
    muxLock(&queue->m_mutex, FOREVER);
    if (size) {
        if (queue->m_flags & FLAG_RESERVED) {
            unsigned isWrapped = queue->m_flags >> 1;
            if (isWrapped & 1)
                navQueue_wrap(queue);
            navQueue_writeSize(queue, size);
            unsigned offset = queue->m_writeOffset;
            data = queue->m_storage + offset;
            queue->m_writeOffset = offset + alignSize(size);
            ++queue->m_count;
        }
    }
    queue->m_flags &= ~(FLAG_RESERVED | FLAG_WRAPPED);
    muxUnlock(&queue->m_mutex);
    if (size)
        return navQueue_notify(queue, EVENT_WRITE, RESULT_OK, data, size);
    return RESULT_OK;
}

int navQueue_write(SNavDataQueue *queue, const void *data, unsigned size, int timeout, NavQueueIdle idle)
{
    if (!queue)
        return RESULT_PARAMETER;
    if (!queue->m_isInitialized)
        return navQueue_notify(queue, EVENT_WRITE, RESULT_UNINITIALIZED, 0, 0);
    if (!size || !data || (timeout && !idle))
        return navQueue_notify(queue, EVENT_READ, RESULT_PARAMETER, 0, 0);
    for (;;) {
        muxLock(&queue->m_mutex, FOREVER);
        int isFree = !(queue->m_flags & FLAG_RESERVED);
        if (isFree) {
            unsigned length = alignSize(size);
            int space = navQueue_findSpace(queue, length + SIZE_FIELD);
            if (space) {
                if (space == SPACE_FRONT)
                    navQueue_wrap(queue);
                navQueue_writeSize(queue, size);
                if (queue && data) {
                    memcpy(queue->m_storage + queue->m_writeOffset, data, size);
                    queue->m_writeOffset += length;
                }
                ++queue->m_count;
                muxUnlock(&queue->m_mutex);
                return navQueue_notify(queue, EVENT_WRITE, RESULT_OK, data, size);
            }
        }
        muxUnlock(&queue->m_mutex);
        if (timeout != FOREVER && --timeout < 0)
            return navQueue_notify(queue, EVENT_WRITE, RESULT_TIMEOUT, data, size);
        if (idle)
            idle(1);
    }
}
