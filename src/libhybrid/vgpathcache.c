#include "vgi.h"

void vgiPathCacheClear(VGIPathCache *p)
{
    p->a = 0;
    p->b = 0;
    p->c = 0;
    p->unk0c = 0;
    p->unk14 = 0;
    p->unk00 = 0;
}

void vgiPathCacheDestroy(VGIPathCache *p)
{
    if (p->a != 0)
        vgiFreeTagged(VGI_QUEUE_TAG, p->a);
    if (p->b != 0)
        vgiFreeTagged(VGI_QUEUE_TAG, p->b);
    if (p->c != 0)
        vgiFreeTagged(VGI_QUEUE_TAG, p->c);
    vgiPathCacheClear(p);
}
