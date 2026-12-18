#include <string.h>
#include "vgi.h"

extern void vgiPathObjectDestroy(void *p);

void vgiImageRelease(VGITableNode *n, int how)
{
    if (--n->refs == 0) {
        switch (how) {
        case 0:
            vgiImageDestroy(n->obj);
            break;
        case 1:
            vgiPathObjectDestroy(n->obj);
            break;
        default:
            vgiPaintDestroy(n->obj);
            break;
        }
        vgiFreeTagged(VGI_QUEUE_TAG, n);
    }
}

unsigned vgiTableHash(unsigned h)
{
    return (h >> 2) % 255;
}

void *vgiTableCreate(void)
{
    VGITable *t = vgiAllocTagged(VGI_QUEUE_TAG, 0x404);
    if (t == 0)
        return 0;
    memset(t, 0, 0x404);
    return t;
}

void vgiTableDestroy(VGITable *t, int kind)
{
    int i;

    for (i = 0; i < 256; i++) {
        VGITableNode *n;

        while ((n = t->bucket[i]) != 0)
            ((void (*)(VGITable *, void *, int))vgiTableRemove)(t, n, kind);
    }
    vgiFreeTagged(VGI_QUEUE_TAG, t);
}
