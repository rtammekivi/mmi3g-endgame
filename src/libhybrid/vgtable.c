#include <string.h>
#include "vgi.h"

int vgiTableFind(VGITable *t, void *h)
{
    VGITableNode *n = t->bucket[vgiTableHash((unsigned)h)];
    while (n != 0) {
        if (n == h)
            return 1;
        n = n->next;
    }
    return 0;
}

int vgiTableAdd(VGITable *t, void *h)
{
    VGITableNode *n = vgiAllocTagged(VGI_QUEUE_TAG, 12);
    int i;
    if (n == 0)
        return 0;
    memset(n, 0, sizeof *n);
    i = vgiTableHash((unsigned)n);
    n->next = t->bucket[i];
    n->obj = h;
    n->refs++;
    t->bucket[i] = n;
    ((VGITableNode *)h)->next = n;
    t->count++;
    return (int)n;
}

int vgiTableRemove(VGITable *t, void *h, int kind)
{
    VGITableNode *prev;
    VGITableNode *n;
    int i;
    i = vgiTableHash((unsigned)h);
    n = t->bucket[i];
    prev = 0;
    while (n != 0) {
        if (n == h) {
            if (prev != 0)
                prev->next = n->next;
            else
                t->bucket[i] = n->next;
            t->count--;
            vgiImageRelease(n, kind);
            break;
        }
        prev = n;
        n = n->next;
    }
}
