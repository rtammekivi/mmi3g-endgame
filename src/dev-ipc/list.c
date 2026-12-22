#include <stdlib.h>
#include <string.h>
#include "mutex.h"
#include "list.h"

void listClear(list_t *list)
{
    if (list != NULL)
        list->count = 0;
}

list_t *listCreate(unsigned size, unsigned max)
{
    list_t *list = calloc(1, sizeof(*list));

    if (list != NULL) {
        list->data = calloc(max, size);
        if (list->data == NULL) {
            free(list);
            return NULL;
        }
        list->max = max;
        list->size = size;
        list->mutex = mutexCreate();
        listClear(list);
    }
    return list;
}

void listDestroy(list_t *list)
{
    if (list != NULL) {
        if (list->data != NULL)
            free(list->data);
        list->data = NULL;
        free(list);
    }
}

void listLock(list_t *list)
{
    if (list != NULL)
        mutexLock(list->mutex);
}

void listUnlock(list_t *list)
{
    if (list != NULL)
        mutexUnlock(list->mutex);
}

int listIsEmpty(list_t *list)
{
    if (list != NULL && list->count == 0)
        return 1;
    return 0;
}

unsigned listCount(list_t *list)
{
    if (list == NULL)
        return 0;
    return list->count;
}

void *listAdd(list_t *list)
{
    void *item = NULL;

    if (list != NULL && list->count < list->max) {
        item = list->data + list->count * list->size;
        list->count++;
    }
    return item;
}

void listRemove(list_t *list, unsigned index)
{
    unsigned i;

    if (list != NULL && index < list->count) {
        for (i = index; i < list->count - 1; i++)
            memcpy(list->data + i * list->size, list->data + (i + 1) * list->size, list->size);
        list->count--;
    }
}

void *listGet(list_t *list, unsigned index)
{
    void *item = NULL;

    if (list != NULL && index < list->count)
        item = list->data + list->size * index;
    return item;
}
