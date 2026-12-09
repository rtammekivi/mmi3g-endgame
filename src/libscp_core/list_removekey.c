#include "scp.h"

typedef struct RkItem {
    void *data;
    int a4;
    int key;
    struct RkItem *next;
} RkItem;

typedef struct RkList {
    void *mem;
    RkItem *head;
} RkList;

int sRkList_Remove(RkList *l, int key) __asm__("FUN_0000bffc");

int sRkList_Remove(RkList *l, int key)
{
    int ret = 0;
    RkItem *tmp = NULL;
    RkItem *cur;
    RkItem *prev;

    if (l == NULL) {
        ret = 2;
    } else if (key == 0) {
        ret = 2;
    } else {
        cur = prev = l->head;
        while (cur != NULL) {
            if (cur->key == key) {
                tmp = cur;
                if (cur == prev) {
                    RkItem *next = cur->next;

                    l->head = next;
                    cur = prev = next;
                } else {
                    prev->next = cur->next;
                    cur = cur->next;
                }
                MemMgr_Free__(l->mem, tmp);
                MemMgr_Free__(l->mem, &tmp);
            } else {
                prev = cur;
                cur = cur->next;
            }
        }
    }
    return ret;
}
