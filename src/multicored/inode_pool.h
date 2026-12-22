#ifndef INODE_POOL_H
#define INODE_POOL_H

typedef struct inode_pool {
    int count;
    int size;
    int *items;
    int next;
} inode_pool_t;

inode_pool_t *inode_pool_init(inode_pool_t *pool, int first) __asm__("FUN_08046700");
void inode_pool_free(inode_pool_t *pool) __asm__("FUN_08046800");
void inode_pool_put(inode_pool_t *pool, int inode) __asm__("FUN_08046860");
int inode_pool_get(inode_pool_t *pool) __asm__("FUN_080468c0");

#endif
