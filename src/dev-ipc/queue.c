#include <stdlib.h>
#include <string.h>
#include "mutex.h"
#include "queue.h"

void queueReset(queue_t *queue)
{
    unsigned i;

    if (queue != NULL) {
        queue->write = 0;
        for (i = 0; i < queue->readerCount; i++) {
            if (queue->readers[i].used == 1) {
                queue->readers[i].pos = queue->write;
                queue->readers[i].free = queue->count;
            }
        }
    }
}

queue_t *queueCreate(unsigned maxReaders, unsigned size, unsigned count)
{
    queue_t *queue = calloc(1, sizeof(*queue));
    int failed;
    unsigned i;

    if (queue != NULL) {
        failed = 0;
        queue->slots = calloc(count, sizeof(*queue->slots));
        if (queue->slots != NULL) {
            for (i = 0; i < count; i++) {
                queue->slots[i].size = size;
                queue->slots[i].data = malloc(size);
                if (queue->slots[i].data == NULL)
                    failed = 1;
            }
            queue->readers = calloc(maxReaders, sizeof(*queue->readers));
            if (queue->readers == NULL)
                failed = 1;
        } else {
            failed = 1;
        }
        if (failed) {
            if (queue->slots != NULL) {
                for (i = 0; i < count; i++) {
                    if (queue->slots[i].data != NULL)
                        free(queue->slots[i].data);
                }
                if (queue->slots != NULL)
                    free(queue->slots);
            }
            if (queue->readers != NULL)
                free(queue->readers);
            free(queue);
            queue = NULL;
        } else {
            queue->count = count;
            queue->size = size;
            queue->readerCount = 0;
            queue->maxReaders = maxReaders;
            queue->mutex = mutexCreate();
            queueReset(queue);
        }
    }
    return queue;
}

void queueDestroy(queue_t *queue)
{
    unsigned i;

    if (queue != NULL) {
        if (queue->slots != NULL) {
            for (i = 0; i < queue->count; i++) {
                if (queue->slots[i].data != NULL)
                    free(queue->slots[i].data);
            }
            if (queue->slots != NULL)
                free(queue->slots);
        }
        if (queue->readers != NULL)
            free(queue->readers);
        if (queue->mutex != NULL)
            mutexDestroy(queue->mutex);
        free(queue);
    }
}

int queueAddReader(queue_t *queue)
{
    int reader = -1;
    unsigned i;

    if (queue != NULL) {
        mutexLock(queue->mutex);
        for (i = 0; i < queue->readerCount; i++) {
            if (queue->readers[i].used == 0) {
                reader = i;
                break;
            }
        }
        if (reader == -1) {
            if (queue->maxReaders > queue->readerCount) {
                reader = queue->readerCount;
                queue->readerCount = reader + 1;
            }
        }
        if (reader != -1) {
            queue->readers[reader].used = 1;
            queue->readers[reader].pos = queue->write;
            queue->readers[reader].free = queue->count;
        }
        mutexUnlock(queue->mutex);
    }
    return reader;
}

void queueRemoveReader(queue_t *queue, int reader)
{
    if (queue != NULL) {
        mutexLock(queue->mutex);
        if (reader != -1)
            queue->readers[reader].used = 0;
        mutexUnlock(queue->mutex);
    }
}

void queueLock(queue_t *queue)
{
    if (queue != NULL)
        mutexLock(queue->mutex);
}

void queueUnlock(queue_t *queue)
{
    if (queue != NULL)
        mutexUnlock(queue->mutex);
}

int queueIsEmpty(queue_t *queue, int reader)
{
    int empty = 1;

    if (queue != NULL && reader != -1) {
        mutexLock(queue->mutex);
        empty = queue->count == queue->readers[reader].free;
        mutexUnlock(queue->mutex);
    }
    return empty;
}

void *queueReadPtr(queue_t *queue, int reader)
{
    void *data = NULL;

    if (queue != NULL && reader != -1) {
        mutexLock(queue->mutex);
        if (queue->count != queue->readers[reader].free)
            data = queue->slots[queue->readers[reader].pos].data;
        mutexUnlock(queue->mutex);
    }
    return data;
}

void queueReadDone(queue_t *queue, int reader)
{
    unsigned next;
    if (queue != NULL && reader != -1) {
        mutexLock(queue->mutex);
        if (queue->count != queue->readers[reader].free) {
            next = queue->readers[reader].pos + 1;
            if (next >= queue->count)
                next = 0;
            queue->readers[reader].pos = next;
            queue->readers[reader].free++;
        }
        mutexUnlock(queue->mutex);
    }
}

unsigned queueFree(queue_t *queue)
{
    unsigned count = 0;
    unsigned i;

    if (queue != NULL) {
        count = queue->count;
        for (i = 0; i < queue->readerCount; i++) {
            if (queue->readers[i].used == 1 && queue->readers[i].free < count)
                count = queue->readers[i].free;
        }
    }
    return count;
}

void *queueWritePtrSize(queue_t *queue, unsigned size)
{
    void *data = NULL;

    if (queue != NULL) {
        mutexLock(queue->mutex);
        if (queueFree(queue) != 0) {
            if (queue->slots[queue->write].size >= size) {
                data = queue->slots[queue->write].data;
            } else {
                data = malloc(size);
                if (data != NULL) {
                    memcpy(data, queue->slots[queue->write].data, queue->slots[queue->write].size);
                    free(queue->slots[queue->write].data);
                    queue->slots[queue->write].data = data;
                    queue->slots[queue->write].size = size;
                }
            }
        }
        mutexUnlock(queue->mutex);
    }
    return data;
}

void *queueWritePtr(queue_t *queue)
{
    if (queue == NULL)
        return NULL;
    return queueWritePtrSize(queue, queue->size);
}

void queueWriteDone(queue_t *queue)
{
    unsigned next;
    unsigned i;

    if (queue != NULL) {
        mutexLock(queue->mutex);
        next = queue->write + 1;
        if (next >= queue->count)
            next = 0;
        queue->write = next;
        for (i = 0; i < queue->readerCount; i++) {
            if (queue->readers[i].used == 1)
                queue->readers[i].free--;
        }
        mutexUnlock(queue->mutex);
    }
}

unsigned queueMaxSize(queue_t *queue)
{
    unsigned size = 0;
    unsigned i;

    if (queue != NULL) {
        mutexLock(queue->mutex);
        for (i = 0; i < queue->count; i++) {
            if (queue->slots[i].size > size)
                size = queue->slots[i].size;
        }
        mutexUnlock(queue->mutex);
    }
    return size;
}

unsigned queueWriteSize(queue_t *queue)
{
    unsigned size = 0;

    if (queue != NULL) {
        mutexLock(queue->mutex);
        size = queue->slots[queue->write].size;
        mutexUnlock(queue->mutex);
    }
    return size;
}
