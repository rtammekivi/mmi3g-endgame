#include "vgi.h"
#include <string.h>

typedef struct VGIChainHead {
    int first;
    int count;
    void *data;
} VGIChainHead;

typedef struct VGIChainList {
    int unk00[3];
    VGIChainHead *head;
    int unk10;
    int unk14;
} VGIChainList;

extern void vgiChainListReset(VGIChainList *l) __asm__("FUN_00045d40");

void *vgiChainTake(VGIChainList *l)
{
    int *c;

    if (l->unk14 != 0) {
        vgiChainListReset(l);
        return 0;
    }
    if (l->head == 0 || l->head->count == 0)
        return l;
    c = vgiAllocTagged(VGI_QUEUE_TAG, (l->head->count << 3) + 12);
    if (c != 0) {
        c[0] = l->head->first;
        c[1] = l->head->count;
        c[2] = (int)(c + 3);
        l->head->first = 0;
        memcpy(c + 3, l->head->data, l->head->count << 3);
    }
    vgiChainListReset(l);
    return c;
}
