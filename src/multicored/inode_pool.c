#include <stdlib.h>
#include <string.h>
#include "inode_pool.h"
#include "mc_log.h"

inode_pool_t *inode_pool_init(inode_pool_t *pool, int first)
{
    if (pool == NULL) {
        pool = malloc(sizeof(*pool));
        if (pool == NULL) {
            mc_print(0, "out of memory\n");
            return NULL;
        }
        pool->items = malloc(0x40 * sizeof(int));
        if (pool->items == NULL) {
            mc_print(0, "out of memory\n");
            free(pool);
            return NULL;
        }
    }
    pool->count = 0;
    pool->next = first;
    pool->size = 0x40;
    memset(pool->items, 0, 0x40 * sizeof(int));
    MC_DEBUG(2, 8, "inode_pool_init(0x%08x, %d)\n", pool, first);
    return pool;
}

void inode_pool_free(inode_pool_t *pool)
{
    if (pool == NULL)
        return;
    if (pool->items != NULL)
        free(pool->items);
    free(pool);
}

void inode_pool_put(inode_pool_t *pool, int inode)
{
    if (pool == NULL)
        return;
    if (inode == pool->next) {
        pool->next = inode - 1;
        return;
    }
    if (pool->items != NULL && pool->count < pool->size) {
        pool->items[pool->count] = inode;
        pool->count++;
    }
}

int inode_pool_get(inode_pool_t *pool)
{
    if (pool == NULL)
        return 0;
    if (pool->count > 0) {
        pool->count--;
        return pool->items[pool->count];
    }
    return ++pool->next;
}
