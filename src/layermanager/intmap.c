#include "intmap.h"
#include <stdlib.h>
#include <string.h>

IntMap *intMapCreate(int capacity)
{
    IntMap *map;

    if (capacity == 0)
        return NULL;

    map = calloc(1, sizeof(*map));
    if (map == NULL)
        return NULL;

    map->capacity = capacity;
    map->last = -1;
    map->keys = calloc(1, capacity * sizeof(int));
    if (map->keys == NULL)
    {
        free(map);
        return NULL;
    }
    map->values = calloc(1, capacity * sizeof(int));
    if (map->values == NULL)
    {
        free(map->keys);
        free(map);
        return NULL;
    }
    memset(map->keys, -1, capacity);
    memset(map->values, -1, capacity);

    return map;
}

void intMapDestroy(IntMap *map)
{
    if (map != NULL)
    {
        if (map->keys != NULL)
            free(map->keys);
        if (map->values != NULL)
            free(map->values);
    }
}

int intMapSet(IntMap *map, int key, int value)
{
    int i = 0;
    int freeIndex = -1;

    if (map == NULL)
        return 0;
    if (key == -1)
        return 0;

    for (i = 0; i <= map->last; i++)
    {
        if (key == map->keys[i])
        {
            map->values[i] = value;
            return 1;
        }
        if (map->keys[i] == -1)
            freeIndex = i;
    }

    if (map->last + 1 == map->capacity)
        return 0;

    if (freeIndex == -1)
    {
        map->last++;
        freeIndex = map->last;
    }
    map->keys[freeIndex] = key;
    map->values[freeIndex] = value;

    return 1;
}

void intMapRemove(IntMap *map, int key)
{
    int i = 0;

    if (map == NULL)
        return;
    if (key == -1)
        return;

    for (i = 0; i <= map->last; i++)
    {
        if (key == map->keys[i])
        {
            map->keys[i] = -1;
            map->values[i] = -1;
            return;
        }
    }
}

int intMapContains(IntMap *map, int key)
{
    int i = 0;

    if (map == NULL)
        return 0;
    if (key == -1)
        return 0;

    for (i = 0; i <= map->last; i++)
    {
        if (key == map->keys[i])
            return 1;
    }

    return 0;
}

int intMapGet(IntMap *map, int key)
{
    int i = 0;

    if (map == NULL)
        return -1;
    if (key == -1)
        return -1;

    for (i = 0; i <= map->last; i++)
    {
        if (key == map->keys[i])
            return map->values[i];
    }

    return -1;
}
