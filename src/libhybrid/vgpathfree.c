#include "vgi.h"

typedef struct VGIPathData {
    void *list;
    void *buf;
    void *array;
} VGIPathData;

extern void vgiPathDataFlush(VGIPathData *d) __asm__("FUN_000380c4");
extern void vgiPathObjectDestroy(void *a);
extern void vgiChainListDestroy(void *l);
extern void vgiFreeQueued(void *p);

void vgiPathDataDestroy(void *p)
{
    VGIPathData *d = p;

    vgiPathDataFlush(d);
    if (d->array != 0)
        vgiPathObjectDestroy(d->array);
    if (d->list != 0)
        vgiChainListDestroy(d->list);
    if (d->buf != 0)
        vgiFreeQueued(d->buf);
    vgiFreeTagged(VGI_QUEUE_TAG, d);
}
