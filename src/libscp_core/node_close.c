#include "scp.h"

typedef struct CloseItem {
    void *data;
    int a[2];
    struct CloseItem *next;
} CloseItem;

typedef struct CloseNode {
    void *mem;
    CloseItem *listA;
    CloseItem *listB;
} CloseNode;

int sNode_Close(CloseNode *n) __asm__("FUN_0000c7a4");

int sNode_Close(CloseNode *n)
{
    int ret = 0;
    CloseItem *b = NULL;
    CloseItem *a = NULL;

    if (n == NULL) {
        ret = 2;
    } else {
        while (n->listA != NULL) {
            a = n->listA;
            n->listA = a->next;
            MemMgr_Free__(n->mem, a);
            MemMgr_Free__(n->mem, &a);
        }
        while (n->listB != NULL) {
            b = n->listB;
            n->listB = b->next;
            MemMgr_Free__(n->mem, b);
            MemMgr_Free__(n->mem, &b);
        }
    }
    return ret;
}
