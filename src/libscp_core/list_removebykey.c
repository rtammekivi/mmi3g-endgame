#include "scp.h"

typedef struct RbItem {
    void *data;
    int a4;
    int key;
    struct RbItem *next;
} RbItem;

typedef struct RbList {
    void *mem;
    int a4;
    RbItem *head;
} RbList;

int sRbList_Detach(RbList *l, RbItem *item) __asm__("FUN_0000bffc");
int sRbList_RemoveKey(RbList *l, int key) __asm__("FUN_0000c6ec");

int sRbList_RemoveKey(RbList *l, int key)
{
    int ret = 0;
    RbItem *tmp = NULL;
    RbItem *cur;
    RbItem *prev;

    if (l == NULL) {
        ret = 2;
    } else if (key == 0) {
        ret = 2;
    } else {
        cur = prev = l->head;
        while (cur != NULL && ret == 0) {
            if (cur->key == key) {
                ret = sRbList_Detach(l, cur);
                if (ret == 0) {
                    tmp = cur;
                    if (cur == prev) {
                        RbItem *next = cur->next;

                        l->head = next;
                        cur = prev = next;
                    } else {
                        prev->next = cur->next;
                        cur = cur->next;
                    }
                    MemMgr_Free__(l->mem, tmp);
                    MemMgr_Free__(l->mem, &tmp);
                }
            } else {
                prev = cur;
                cur = cur->next;
            }
        }
    }
    return ret;
}
