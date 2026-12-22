#include <errno.h>
#include <pthread.h>
#include <stdlib.h>
#include <string.h>
#include "mc_log.h"
#include "sbuff.h"

extern pthread_mutexattr_t sbuff_mutexattr __asm__("d_0806068c");
extern pthread_once_t sbuff_once __asm__("d_0805fb34");

int sbuff_attr_init(void)
{
    return pthread_mutexattr_init(&sbuff_mutexattr);
}

buffer_t *sbuff_init(buffer_t *buffer, int size)
{
    if (size <= 0) {
        MC_DEBUG(0, 0x2000, "sbuff_init: zero size, nothing done\n");
        if (buffer != NULL) {
            if (buffer->data != NULL)
                free(buffer->data);
            free(buffer);
        }
        return NULL;
    }
    if (buffer == NULL) {
        buffer = malloc(sizeof(*buffer));
        if (buffer == NULL) {
            mc_print(0, "sbuff_init: malloc of sbuff_t failed\n");
            return NULL;
        }
    }
    buffer->data = malloc(size);
    if (buffer->data == NULL) {
        MC_DEBUG(0, 0x2000, "sbuff_init: malloc of sbuff_t.buffer failed\n");
        free(buffer);
        return NULL;
    }
    if (pthread_mutex_init(&buffer->mutex, &sbuff_mutexattr)) {
        MC_DEBUG(0, 0x2000, "sbuff_init: mutex int: %s", strerror(errno));
        free(buffer->data);
        free(buffer);
        return NULL;
    }
    buffer->number = 0;
    buffer->channel = 0;
    buffer->f10 = 0;
    buffer->size = size;
    buffer->used = 0;
    buffer->next = NULL;
    buffer->link = buffer;
    MC_DEBUG(2, 0x2000, "sbuff_init: %p size %d\n", buffer, size);
    return buffer;
}

buffer_t *sbuff_push(sbuff_list_t *list, buffer_t *prev, buffer_t *buffer)
{
    if (list == NULL) {
        MC_DEBUG(0, 0x2000, "sbuff_push: NULL list\n");
        return NULL;
    }
    if (buffer == NULL)
        return NULL;
    if (prev != NULL) {
        if (buffer->channel != prev->channel) {
            mc_print(0, "sbuff_push: not same chid\n");
            return NULL;
        }
        buffer->link = prev->link;
        prev->link = buffer;
    } else {
        buffer->link = buffer;
    }
    if (list->last->next != NULL) {
        buffer->next = list->last->next;
        mc_print(0, "sbuff_push: TAIL was not NULL\n");
    }
    list->last->next = buffer;
    list->last = buffer;
    return buffer;
}

void sbuff_free(buffer_t *buffer)
{
    int ret;

    if (buffer == NULL)
        return;
    ret = pthread_mutex_destroy(&buffer->mutex);
    if (ret != 0) {
        if (ret == EBUSY) {
            pthread_mutex_unlock(&buffer->mutex);
            pthread_mutex_destroy(&buffer->mutex);
        } else if (ret == EINVAL) {
            mc_print(0, "sbuff_free: trying to destroy an invalid mutex\n");
            exit(-1);
        } else {
            mc_print(0, "sbuff_free: unknown error ( %d )\n", ret);
        }
    }
    MC_DEBUG(2, 0x2000, "sbuff_free: %08x, chid %08x\n", buffer, buffer->channel);
    if (buffer->data != NULL)
        free(buffer->data);
    free(buffer);
}

buffer_t *sbuff_remove(multicons_t *mc, sbuff_list_t *list, buffer_t *buffer)
{
    buffer_t *p;
    int channel;

    if (list == NULL || buffer == NULL)
        return NULL;
    if (buffer->link != buffer) {
        for (p = buffer->link; p->link != buffer; p = p->link)
            ;
        p->link = buffer->link;
    }
    if (list->first == buffer) {
        list->first = buffer->next;
    } else {
        for (p = list->first; p != NULL; p = p->next) {
            if (p->next == buffer) {
                p->next = buffer->next;
                if (list->last == buffer)
                    list->last = p;
                break;
            }
        }
    }
    channel = buffer->channel >> 24;
    if (mc->channels[channel].count != 0) {
        if (mc->channels[channel].buffer == buffer) {
            if (buffer->link == buffer)
                mc->channels[channel].buffer = NULL;
            else
                mc->channels[channel].buffer = buffer->link;
        }
        mc->channels[channel].count--;
    }
    return buffer;
}

int sbuff_append(buffer_t *buffer, const void *data, int size)
{
    int n;

    if (buffer == NULL)
        return 0;
    n = buffer->size - buffer->used;
    if (n > size)
        n = size;
    memcpy(buffer->data + buffer->used, data, n);
    buffer->used += n;
    return n;
}

sbuff_list_t *sbuff_list_init(sbuff_list_t *list, int size)
{
    if (list == NULL) {
        list = malloc(sizeof(*list));
        if (list == NULL)
            return NULL;
    }
    pthread_once(&sbuff_once, (void (*)(void))sbuff_attr_init);
    list->first = sbuff_init(NULL, size);
    if (list->first == NULL) {
        free(list);
        return NULL;
    }
    list->last = list->f0c = list->f14 = list->first;
    pthread_mutex_init(&list->mutex, NULL);
    return list;
}

buffer_t *sbuff_list_find_by_channel(sbuff_list_t *list, int channel)
{
    buffer_t *p;

    if (list == NULL)
        return NULL;
    for (p = list->first; p != NULL; p = p->next) {
        if (p->channel == channel) {
            MC_DEBUG(2, 0x2000, "sbuff_list_find_by_channel: found requested buffer\n");
            break;
        }
    }
    return p;
}

int sbuff_list_count(sbuff_list_t *list)
{
    buffer_t *p;
    int n = 0;

    pthread_mutex_lock(&list->mutex);
    for (p = list->first; p != NULL; p = p->next)
        n++;
    pthread_mutex_unlock(&list->mutex);
    return n;
}

int sbuff_list_channel_size(sbuff_list_t *list, buffer_t *buffer, int *blocks)
{
    int size = 0;
    buffer_t *p = buffer;
    int n = 0;

    if (list == NULL || buffer == NULL)
        return -1;
    pthread_mutex_lock(&list->mutex);
    *blocks = 0;
    do {
        size += p->used - p->f10;
        p = p->link;
        (*blocks)++;
        if (p == NULL) {
            mc_print(0, "\nsbuff_list_channel_size: FAILED pcurr shouldn't be NULL!\n\n");
            break;
        }
    } while (buffer != p);
    pthread_mutex_unlock(&list->mutex);
    return size;
}

buffer_t *rdbufflist_push(conn_t *conn, buffer_t *prev, buffer_t *buffer)
{
    if (buffer == NULL) {
        MC_DEBUG(0, 0x2000, "rdBuffList_push: buff is NULL\n");
        return buffer;
    }
    if (sbuff_push((sbuff_list_t *)conn->buffers->in_mutex, prev, buffer) == NULL) {
        MC_DEBUG(0, 0x2000, "rdBuffList_push: sbuff_push failed\n");
        return NULL;
    }
    return buffer;
}
