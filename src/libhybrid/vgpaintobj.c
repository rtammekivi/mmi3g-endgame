#include "vgi.h"

void *vgiPaintCreate(void)
{
    VGIPaint *p = vgiAllocTagged(VGI_QUEUE_TAG, sizeof *p);
    if (p == 0)
        return 0;
    vgiPaintInit(p);
    return p;
}

void vgiPaintDestroy(void *paint)
{
    VGIPaint *p = paint;
    if (p->image != 0) {
        p->image->target->refs--;
        vgiImageRelease((VGIImageRef *)p->image, 0);
    }
    if (p->unk4c != 0)
        vgiFreeTagged(VGI_QUEUE_TAG, p->unk4c);
    if (p->unk6c != 0)
        vgiFreeTagged(VGI_QUEUE_TAG, p->unk6c);
    vgiFreeTagged(VGI_QUEUE_TAG, p);
}
