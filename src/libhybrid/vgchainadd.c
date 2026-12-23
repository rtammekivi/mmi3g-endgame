#include "vgi.h"

typedef struct VGIPair {
    int x, y;
} VGIPair;

typedef struct VGISpan {
    short x0, y0, x1, y1;
} VGISpan;

typedef struct VGISpanBlock {
    struct VGISpanBlock *next;
    int count;
    VGISpan *spans;
} VGISpanBlock;

typedef struct VGISpanList {
    int unk00[3];
    VGISpanBlock *head;
    int blocks;
    int failed;
} VGISpanList;

void vgiChainAdd(VGISpanList *l, VGIPair a, VGIPair b)
{
    VGISpanBlock *k, *h;
    VGISpan *s;
    int i;

    if (a.x == b.x && a.y == b.y)
        return;
    if (l->head == 0 || l->head->count > 509) {
        k = 0;
        if (l->blocks <= 127)
            k = vgiAllocTagged(VGI_QUEUE_TAG, 4096);
        if (k == 0) {
            l->failed = 1;
            return;
        }
        k->next = l->head;
        k->count = 0;
        k->spans = (VGISpan *)(k + 1);
        l->head = k;
        l->blocks++;
    }
    h = l->head;
    i = h->count;
    s = &h->spans[i];
    h->count = i + 1;
    s->x0 = a.x;
    s->y0 = a.y;
    s->x1 = b.x;
    s->y1 = b.y;
}
