#include "vgi.h"

typedef struct VGIChain {
    struct VGIChain *next;
    int count;
} VGIChain;

typedef struct VGIChainHead {
    VGIChain *first;
    void *unk04;
} VGIChainHead;

typedef struct VGIChainList {
    int unk00[3];
    VGIChainHead *head;
    int unk10;
    int unk14;
} VGIChainList;

extern void vgiChainListReset(VGIChainList *l) __asm__("FUN_00045d40");

void vgiChainFree(VGIChain *p)
{
    VGIChain *n;

    if (p->count != 0) {
        if (p != 0) {
            do {
                n = p->next;
                vgiFreeTagged(VGI_QUEUE_TAG, p);
                p = n;
            } while (p != 0);
        }
    }
}

int vgiChainSize(VGIChain *p)
{
    int s = 0;

    if (p->count == 0)
        return 0;
    while (p != 0) {
        s += (p->count << 3) + 12;
        p = p->next;
    }
    return s;
}

VGIChainList *vgiChainListCreate(void)
{
    int *p = vgiAllocTagged(VGI_QUEUE_TAG, 24);
    VGIChainList *r;

    if (p == 0) {
        r = 0;
    } else {
        p[0] = 0;
        p[1] = 0;
        p[2] = 0;
        p[3] = 0;
        p[4] = 0;
        p[5] = 0;
        r = (VGIChainList *)p;
    }
    return r;
}

void vgiChainListDestroy(VGIChainList *l)
{
    vgiChainListReset(l);
    if (l->head != 0)
        vgiFreeTagged(VGI_QUEUE_TAG, l->head);
    vgiFreeTagged(VGI_QUEUE_TAG, l);
}
